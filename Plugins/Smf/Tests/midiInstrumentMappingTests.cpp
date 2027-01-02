#include <gtest/gtest.h>

#include <Smf/Parsing/smfByteParser.hpp>
#include <Smf/Parsing/smfEventConsumer.hpp>
#include <Smf/libRegistration.hpp>
#include <Smf/midiInstrumentMapping.hpp>
#include <Smf/smfParser.hpp>
#include <Smf/unknownMidiInstrumentEvent.hpp>

#include <MusicLib/Instruments/builtInInstruments.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BaseLib/Identifiers/identifierRegistry.hpp>
#include <BaseLib/IO/fileDataSource.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_set>
#include <vector>

namespace {
    using Spec = smf::GMSpecType::Value;
    using Instrument = bw_music::BuiltInInstruments;
    using Address = smf::MidiInstrumentAddress;

    enum InstrumentCollection : unsigned char {
        Gm = 1 << 0,
        Gm2 = 1 << 1,
        Gs = 1 << 2,
        Xg = 1 << 3,
        Unknown = 1 << 4,
        All = Gm | Gm2 | Gs | Xg
    };

    struct InstrumentName {
        Instrument::Value m_instrument;
        std::string_view m_name;
        unsigned char m_collections;
    };

#define BW_INSTRUMENT_NAME(ID, NAME, UUID, COLLECTIONS) {Instrument::Value::ID, NAME, COLLECTIONS},
#define BW_ALIAS_NAME(ID, NAME, COLLECTIONS) {Instrument::Value::ID, NAME, COLLECTIONS},
    constexpr InstrumentName c_instrumentNames[] = {BW_BUILT_IN_INSTRUMENTS(BW_INSTRUMENT_NAME, BW_ALIAS_NAME)};
#undef BW_ALIAS_NAME
#undef BW_INSTRUMENT_NAME

    struct FixtureNameOverride {
        Spec m_spec;
        Instrument::Value m_instrument;
        std::string_view m_name;
    };

    // The fixtures use jzz names that differ from the GM2 and SC-8850 specifications.
    constexpr FixtureNameOverride c_fixtureNameOverrides[] = {
        {Spec::GM2, Instrument::Value::ChAah2, "Choir Aahs"},
        {Spec::GS, Instrument::Value::StStr, "Synth Strings"},
        {Spec::GS, Instrument::Value::StStr2, "Synth Strings 2"},
        {Spec::GS, Instrument::Value::StStr3, "Synth Strings 3"},
    };

    std::optional<std::string_view> originalInstrumentName(Spec spec, babelwires::ShortId id) {
        unsigned char collection;
        switch (spec) {
        case Spec::GM:
            collection = Gm;
            break;
        case Spec::GM2:
            collection = Gm2;
            break;
        case Spec::GS:
            collection = Gs;
            break;
        case Spec::XG:
            collection = Xg;
            break;
        default:
            ADD_FAILURE() << "Unsupported MIDI specification";
            return std::nullopt;
        }
        const auto& identifiers = Instrument::getStaticValueSet();
        for (const auto& entry : c_fixtureNameOverrides) {
            if (entry.m_spec == spec && identifiers[static_cast<std::size_t>(entry.m_instrument)] == id) {
                return entry.m_name;
            }
        }
        for (const auto& entry : c_instrumentNames) {
            if ((entry.m_collections & collection) && identifiers[static_cast<std::size_t>(entry.m_instrument)] == id) {
                return entry.m_name;
            }
        }
        return std::nullopt;
    }

    struct CatalogConsumer : smf::SmfEventConsumer {
        explicit CatalogConsumer(Spec spec) : m_spec(spec) {}

        struct Selection {
            babelwires::ShortId m_instrument;
            std::uint64_t m_ticks;
        };

        struct Note {
            std::uint8_t m_pitch;
            std::uint64_t m_ticks;
        };

        struct TrackConsumer : smf::SmfTrackEventConsumer {
            explicit TrackConsumer(CatalogConsumer& owner) : m_owner(owner) {}

            babelwires::ResultT<EventHandlingResult>
            onTextEvent(TimeInfo, std::optional<std::uint8_t>, std::span<const std::uint8_t> text) override {
                m_text.assign(text.begin(), text.end());
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult>
            onControlChange(TimeInfo, std::uint8_t, std::uint8_t controller, std::uint8_t value) override {
                if (controller == 0) {
                    m_address.m_bankMSB = value;
                } else if (controller == 32) {
                    m_address.m_bankLSB = value;
                }
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult>
            onProgramChange(TimeInfo time, std::uint8_t channel, std::uint8_t program) override {
                EXPECT_EQ(channel, 0);
                m_address.m_program = program;
                if ((m_owner.m_spec == Spec::GM2 && m_address.m_bankMSB == 120) ||
                    (m_owner.m_spec == Spec::XG && m_address.m_bankMSB >= 126)) {
                    m_isMelodic = false;
                    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(m_owner.m_spec, m_address));
                    return EventHandlingResult::AccumulateTime;
                }

                SCOPED_TRACE(m_text);
                const auto id = smf::getInstrumentFromMidiAddress(m_owner.m_spec, m_address);
                EXPECT_TRUE(id);
                m_isMelodic = id.has_value();
                if (!id) {
                    return EventHandlingResult::AccumulateTime;
                }
                ++m_owner.m_numMapped;
                m_owner.m_ids.insert(*id);
                m_owner.m_selections.push_back({*id, time.m_ticksSinceTrackStart});

                const auto canonical = smf::getMidiAddressForInstrument(m_owner.m_spec, *id);
                EXPECT_TRUE(canonical);
                if (canonical) {
                    EXPECT_EQ(smf::getInstrumentFromMidiAddress(m_owner.m_spec, *canonical), id);
                    EXPECT_LE(std::tie(canonical->m_bankMSB, canonical->m_bankLSB, canonical->m_program),
                              std::tie(m_address.m_bankMSB, m_address.m_bankLSB, m_address.m_program));
                }

                const bool standardBase = (m_owner.m_spec == Spec::GM2 && m_address.m_bankLSB == 0) ||
                    (m_owner.m_spec == Spec::GS && m_address.m_bankMSB == 0) ||
                    (m_owner.m_spec == Spec::XG && m_address.m_bankMSB == 0 && m_address.m_bankLSB == 0);
                if (standardBase) {
                    EXPECT_EQ(id, smf::getInstrumentFromMidiAddress(Spec::GM, {0, 0, program}));
                } else {
                    const auto separator = m_text.find(": ");
                    EXPECT_NE(separator, std::string::npos);
                    if (separator != std::string::npos) {
                        const auto name = originalInstrumentName(m_owner.m_spec, *id);
                        const std::string fixtureName = m_text.substr(separator + 2);
                        EXPECT_TRUE(name) << "No name for " << fixtureName;
                        if (name) {
                            EXPECT_EQ(*name, fixtureName);
                        }
                    }
                }
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult>
            onNoteOn(TimeInfo time, std::uint8_t channel, std::uint8_t pitch, std::uint8_t) override {
                EXPECT_EQ(channel, 0);
                if (m_isMelodic) {
                    m_owner.m_notes.push_back({pitch, time.m_ticksSinceTrackStart});
                }
                return EventHandlingResult::AccumulateTime;
            }

            babelwires::ResultT<EventHandlingResult> onEndOfTrack(TimeInfo time, std::optional<std::uint8_t>) override {
                m_owner.m_endTicks = time.m_ticksSinceTrackStart;
                return EventHandlingResult::AccumulateTime;
            }

            CatalogConsumer& m_owner;
            Address m_address{0, 0, 0};
            std::string m_text;
            bool m_isMelodic = false;
        };

        babelwires::Result onSequenceStart(std::uint16_t numTracks, std::uint16_t format,
                                          std::uint16_t division) override {
            EXPECT_EQ(numTracks, 1);
            EXPECT_EQ(format, 0);
            m_division = division;
            return {};
        }

        std::unique_ptr<smf::SmfTrackEventConsumer> onTrack(std::uint16_t) override {
            return std::make_unique<TrackConsumer>(*this);
        }

        Spec m_spec;
        std::uint16_t m_division = 0;
        std::uint64_t m_endTicks = 0;
        unsigned int m_numMapped = 0;
        std::unordered_set<babelwires::ShortId> m_ids;
        std::vector<Selection> m_selections;
        std::vector<Note> m_notes;
    };
} // namespace

TEST(MidiInstrumentMappingTest, completeFixtureCatalogs) {
    testUtils::TestEnvironment environment;
    bw_music::registerLib(environment.m_projectContext);
    const auto& types = environment.m_typeSystem;
    struct Fixture {
        Spec m_spec;
        const char* m_file;
        const babelwires::EnumType* m_collection;
    };
    const Fixture fixtures[] = {
        {Spec::GM, "test-all-gm-sounds.mid", types.getRegisteredType<bw_music::GmInstruments>().get()},
        {Spec::GM2, "test-all-gm2-sounds.mid", types.getRegisteredType<bw_music::Gm2Instruments>().get()},
        {Spec::GS, "test-all-gs-sounds.mid", types.getRegisteredType<bw_music::GsInstruments>().get()},
        {Spec::XG, "test-all-xg-sounds.mid", types.getRegisteredType<bw_music::XgInstruments>().get()},
    };

    for (const auto& fixture : fixtures) {
        SCOPED_TRACE(fixture.m_file);
        auto file = babelwires::FileDataSource::open(fixture.m_file);
        ASSERT_TRUE(file);
        CatalogConsumer consumer(fixture.m_spec);
        smf::SmfByteParser parser(*file, consumer, environment.m_log);
        EXPECT_TRUE(parser.parse().has_value());
        EXPECT_TRUE(file->close().has_value());
        EXPECT_EQ(consumer.m_numMapped, fixture.m_collection->getValueSet().size());
        EXPECT_EQ(consumer.m_ids.size(), fixture.m_collection->getValueSet().size());
        for (const auto id : fixture.m_collection->getValueSet()) {
            EXPECT_TRUE(consumer.m_ids.contains(id)) << id;
        }
    }
}

TEST(MidiInstrumentMappingTest, importsCompleteFixtureCatalogs) {
    testUtils::TestEnvironment environment;
    bw_music::registerLib(environment.m_projectContext);
    ASSERT_TRUE(smf::registerLib(environment.m_projectContext, environment.m_log));
    const auto& types = environment.m_typeSystem;
    struct Fixture {
        Spec m_spec;
        const char* m_file;
        const babelwires::EnumType* m_collection;
    };
    const Fixture fixtures[]{
        {Spec::GM, "test-all-gm-sounds.mid", types.getRegisteredType<bw_music::GmInstruments>().get()},
        {Spec::GM2, "test-all-gm2-sounds.mid", types.getRegisteredType<bw_music::Gm2Instruments>().get()},
        {Spec::GS, "test-all-gs-sounds.mid", types.getRegisteredType<bw_music::GsInstruments>().get()},
        {Spec::XG, "test-all-xg-sounds.mid", types.getRegisteredType<bw_music::XgInstruments>().get()},
    };
    for (const auto& fixture : fixtures) {
        SCOPED_TRACE(fixture.m_file);
        CatalogConsumer raw(fixture.m_spec);
        {
            auto source = babelwires::FileDataSource::open(fixture.m_file);
            ASSERT_TRUE(source);
            smf::SmfByteParser parser(*source, raw, environment.m_log);
            ASSERT_TRUE(parser.parse());
            ASSERT_TRUE(source->close());
        }
        ASSERT_GT(raw.m_division, 0);
        ASSERT_EQ(raw.m_selections.size(), fixture.m_collection->getValueSet().size());
        ASSERT_EQ(raw.m_ids.size(), fixture.m_collection->getValueSet().size());
        ASSERT_EQ(raw.m_notes.size(), 4 * raw.m_selections.size());

        auto source = babelwires::FileDataSource::open(fixture.m_file);
        ASSERT_TRUE(source);
        auto parsed = smf::parseSmfSequence(*source, environment.m_projectContext, environment.m_log);
        ASSERT_TRUE(parsed);
        ASSERT_TRUE(source->close());
        smf::SmfSequence::ConstInstance sequence{(*parsed)->getChild(0)->as<babelwires::ValueTreeNode>()};
        ASSERT_EQ(sequence.getMeta().getSpec().get(), fixture.m_spec);
        ASSERT_EQ(sequence.getInstanceType().getIndexOfTag(sequence.getSelectedTag()), 0);
        const auto timeOf = [&raw](std::uint64_t ticks) {
            return bw_music::Duration(ticks, raw.m_division * 4);
        };

        const auto state = sequence.getInstSt().tryGetTrack(0);
        ASSERT_TRUE(state);
        EXPECT_EQ(state->get().getDuration(), timeOf(raw.m_endTicks));
        bw_music::Duration selectionTime = 0;
        std::size_t selectionIndex = 0;
        for (const auto& event : state->get()) {
            selectionTime += event.getTimeSinceLastEvent();
            const auto* selection = event.tryAs<bw_music::SelectInstrumentEvent>();
            ASSERT_NE(selection, nullptr);
            ASSERT_LT(selectionIndex, raw.m_selections.size());
            SCOPED_TRACE(selectionIndex);
            EXPECT_EQ(selection->tryAs<smf::UnknownMidiInstrumentEvent>(), nullptr);
            EXPECT_EQ(selection->getInstrument(), raw.m_selections[selectionIndex].m_instrument);
            EXPECT_EQ(selectionTime, timeOf(raw.m_selections[selectionIndex].m_ticks));
            ++selectionIndex;
        }
        EXPECT_EQ(selectionIndex, raw.m_selections.size());

        const auto channel = sequence.getTrcks0().tryGetTrack(0);
        ASSERT_TRUE(channel);
        EXPECT_EQ(channel->get().getDuration(), timeOf(raw.m_endTicks));
        bw_music::Duration noteTime = 0;
        std::size_t noteIndex = 0;
        for (const auto& event : channel->get()) {
            noteTime += event.getTimeSinceLastEvent();
            if (const auto* note = event.tryAs<bw_music::NoteOnEvent>()) {
                ASSERT_LT(noteIndex, raw.m_notes.size());
                SCOPED_TRACE(noteIndex);
                EXPECT_EQ(note->getPitch(), raw.m_notes[noteIndex].m_pitch);
                EXPECT_EQ(noteTime, timeOf(raw.m_notes[noteIndex].m_ticks));
                ++noteIndex;
            }
        }
        EXPECT_EQ(noteIndex, raw.m_notes.size());
    }
}

TEST(MidiInstrumentMappingTest, sharedAndDistinctInstrumentsUseRawAddresses) {
    testUtils::TestEnvironment environment;
    const auto piano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi);
    const auto widePiano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPW);
    const auto darkPiano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPD);
    const auto brightPiano = Instrument::getIdentifierFromValue(Instrument::Value::BrAcPW);
    const auto uprightPiano = Instrument::getIdentifierFromValue(Instrument::Value::UprPia);
    const auto mellowPiano = Instrument::getIdentifierFromValue(Instrument::Value::EurPia);
    const auto xgDog = Instrument::getIdentifierFromValue(Instrument::Value::Dog);
    const auto horseGallop = Instrument::getIdentifierFromValue(Instrument::Value::HorseG);
    const auto sixthHit = Instrument::getIdentifierFromValue(Instrument::Value::Hit6th);
    const auto pulseClavinet = Instrument::getIdentifierFromValue(Instrument::Value::PulClv);
    const auto pungi = Instrument::getIdentifierFromValue(Instrument::Value::Pungi);
    const auto logDrum = Instrument::getIdentifierFromValue(Instrument::Value::LogDru);
    const auto suona = Instrument::getIdentifierFromValue(Instrument::Value::Suona);
    const auto suona2 = Instrument::getIdentifierFromValue(Instrument::Value::Suona2);
    const auto twelveStringGuitar = Instrument::getIdentifierFromValue(Instrument::Value::StrG12);
    const auto choirAahs2 = Instrument::getIdentifierFromValue(Instrument::Value::ChAah2);

    // Based on:
    // - [GM2 specification transcription](https://github.com/wyskoj/midis2jam2/blob/dc6006a9b6737f4e124a973500f02196c1e9df68/sharedAssets/voices/gm2.yaml)
    // - [Roland SC-D70 patch list](https://github.com/ccherrett/oom/blob/b42cc8c98546181cb3a9def4dd65861e2d9b1444/share/instruments/Roland-SCD70.idf)
    // - [Yamaha S-YXG2006LE patch list](https://github.com/ValdemarOrn/SharpSoundPlugins/blob/a791098f68f95c6f3548c9d9853f54ed33043d90/PresetSelector/Banks/Yamaha%20SYXG2006LE%20XG%20Bank.txt)
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM, {0, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {0, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 1, 0}), widePiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 1, 0}), widePiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 2, 0}), darkPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 2, 0}), darkPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 1, 1}), brightPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 1, 1}), brightPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {1, 0, 0}), uprightPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {16, 0, 0}), mellowPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 18, 0}), mellowPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {64, 0, 48}), xgDog);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 2, 123}), horseGallop);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {2, 0, 123}), horseGallop);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {64, 0, 49}), horseGallop);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 2, 55}), sixthHit);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {2, 0, 55}), sixthHit);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 70, 55}), sixthHit);
    EXPECT_NE(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 71, 55}), sixthHit);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 1, 7}), pulseClavinet);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {39, 0, 7}), pulseClavinet);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {8, 0, 111}), pungi);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 96, 111}), pungi);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {24, 0, 12}), logDrum);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 98, 12}), logDrum);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {32, 0, 111}), suona);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 98, 111}), suona);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {33, 0, 111}), suona2);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {8, 0, 25}), twelveStringGuitar);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 35, 25}), twelveStringGuitar);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 1, 52}), choirAahs2);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 16, 52}), choirAahs2);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM, {0, 0, 127}),
              Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
    EXPECT_NE(smf::getInstrumentFromMidiAddress(Spec::GS, {18, 0, 48}),
              smf::getInstrumentFromMidiAddress(Spec::GS, {8, 0, 50}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, widePiano), (Address{121, 1, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, widePiano), (Address{0, 1, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, darkPiano), (Address{121, 2, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, darkPiano), (Address{0, 2, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, brightPiano), (Address{121, 1, 1}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, brightPiano), (Address{0, 1, 1}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, uprightPiano), (Address{1, 0, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, mellowPiano), (Address{16, 0, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, mellowPiano), (Address{0, 18, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, xgDog), (Address{64, 0, 48}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, horseGallop), (Address{121, 2, 123}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, horseGallop), (Address{2, 0, 123}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, horseGallop), (Address{64, 0, 49}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, sixthHit), (Address{121, 2, 55}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, sixthHit), (Address{2, 0, 55}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, sixthHit), (Address{0, 70, 55}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, pulseClavinet), (Address{121, 1, 7}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, pulseClavinet), (Address{39, 0, 7}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, logDrum), (Address{24, 0, 12}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, logDrum), (Address{0, 98, 12}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, suona), (Address{32, 0, 111}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, suona), (Address{0, 98, 111}));
    EXPECT_FALSE(smf::getMidiAddressForInstrument(Spec::XG, suona2));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, choirAahs2), (Address{121, 1, 52}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, choirAahs2), (Address{0, 16, 52}));
    EXPECT_FALSE(smf::getMidiAddressForInstrument(Spec::GM2, pungi));
    EXPECT_FALSE(smf::getMidiAddressForInstrument(Spec::GM, widePiano));
    EXPECT_FALSE(smf::getMidiAddressForInstrument(Spec::GS, widePiano));
    EXPECT_FALSE(smf::getMidiAddressForInstrument(Spec::NONE, piano));
    EXPECT_FALSE(smf::getMidiAddressForInstrument(Spec::GM, bw_music::UnknownInstruments::getUnknownInstrument(0)));
    const auto custom = BW_SHORT_ID("Custom", "Custom Instrument", "45e4a449-dfb4-40d3-9972-4ee1586a508b");
    EXPECT_FALSE(smf::getMidiAddressForInstrument(Spec::XG, custom));
    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(Spec::NONE, {0, 0, 0}));
    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(Spec::GM, {0, 0, 128}));
    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(Spec::GM, {128, 0, 0}));
    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(Spec::GM2, {120, 0, 0}));
    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(Spec::GS, {1, 1, 0}));
    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(Spec::XG, {127, 0, 0}));
}
