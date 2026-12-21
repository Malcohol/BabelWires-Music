#include <gtest/gtest.h>

#include <Smf/Parsing/smfByteParser.hpp>
#include <Smf/Parsing/smfEventConsumer.hpp>
#include <Smf/midiInstrumentMapping.hpp>

#include <MusicLib/Instruments/builtInInstruments.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BaseLib/Identifiers/identifierRegistry.hpp>
#include <BaseLib/IO/fileDataSource.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <memory>
#include <string>
#include <tuple>
#include <unordered_set>

namespace {
    using Spec = smf::GMSpecType::Value;
    using Instrument = bw_music::BuiltInInstruments;
    using Address = smf::MidiInstrumentAddress;

    struct CatalogConsumer : smf::SmfEventConsumer {
        explicit CatalogConsumer(Spec spec) : m_spec(spec) {}

        struct TrackConsumer : smf::SmfTrackEventConsumer {
            explicit TrackConsumer(CatalogConsumer& owner) : m_owner(owner) {}

            babelwires::ResultT<EventHandlingResult>
            onTextEvent(TimeInfo, std::span<const std::uint8_t> text) override {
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
            onProgramChange(TimeInfo, std::uint8_t, std::uint8_t program) override {
                m_address.m_program = program;
                if ((m_owner.m_spec == Spec::GM2 && m_address.m_bankMSB == 120) ||
                    (m_owner.m_spec == Spec::XG && m_address.m_bankMSB >= 126)) {
                    EXPECT_FALSE(smf::getInstrumentFromMidiAddress(m_owner.m_spec, m_address));
                    return EventHandlingResult::AccumulateTime;
                }

                SCOPED_TRACE(m_text);
                const auto id = smf::getInstrumentFromMidiAddress(m_owner.m_spec, m_address);
                EXPECT_TRUE(id);
                if (!id) {
                    return EventHandlingResult::AccumulateTime;
                }
                ++m_owner.m_numMapped;
                m_owner.m_ids.insert(*id);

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
                    // Confirm the name matches the one stored in the midi file.
                    // Assumes the BabelWires names use match those in the jzz-midi library.
                    const auto separator = m_text.find(": ");
                    EXPECT_NE(separator, std::string::npos);
                    if (separator != std::string::npos) {
                        const std::string name = babelwires::IdentifierRegistry::read()->getName(*id);
                        const std::string fixtureName = m_text.substr(separator + 2);
                        EXPECT_TRUE(name == fixtureName || name.starts_with(fixtureName + " ["))
                            << name << " != " << fixtureName;
                    }
                }
                return EventHandlingResult::AccumulateTime;
            }

            CatalogConsumer& m_owner;
            Address m_address{0, 0, 0};
            std::string m_text;
        };

        std::unique_ptr<smf::SmfTrackEventConsumer> onTrack(std::uint16_t) override {
            return std::make_unique<TrackConsumer>(*this);
        }

        Spec m_spec;
        unsigned int m_numMapped = 0;
        std::unordered_set<babelwires::ShortId> m_ids;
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

TEST(MidiInstrumentMappingTest, sharedAndDistinctInstrumentsUseRawAddresses) {
    testUtils::TestEnvironment environment;
    const auto piano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi);
    const auto widePiano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPW);
    const auto uprightPiano = Instrument::getIdentifierFromValue(Instrument::Value::UprPia);
    const auto mellowPiano = Instrument::getIdentifierFromValue(Instrument::Value::MeGrPi);
    const auto xgDog = Instrument::getIdentifierFromValue(Instrument::Value::DogXg);

    // Based on:
    // - [GM2 specification transcription](https://github.com/wyskoj/midis2jam2/blob/dc6006a9b6737f4e124a973500f02196c1e9df68/sharedAssets/voices/gm2.yaml)
    // - [Roland SC-D70 patch list](https://github.com/ccherrett/oom/blob/b42cc8c98546181cb3a9def4dd65861e2d9b1444/share/instruments/Roland-SCD70.idf)
    // - [Yamaha S-YXG2006LE patch list](https://github.com/ValdemarOrn/SharpSoundPlugins/blob/a791098f68f95c6f3548c9d9853f54ed33043d90/PresetSelector/Banks/Yamaha%20SYXG2006LE%20XG%20Bank.txt)
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM, {0, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {0, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 0, 0}), piano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM2, {121, 1, 0}), widePiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GS, {1, 0, 0}), uprightPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {0, 18, 0}), mellowPiano);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::XG, {64, 0, 48}), xgDog);
    EXPECT_EQ(smf::getInstrumentFromMidiAddress(Spec::GM, {0, 0, 127}),
              Instrument::getIdentifierFromValue(Instrument::Value::Gunsho));
    EXPECT_NE(smf::getInstrumentFromMidiAddress(Spec::GS, {18, 0, 48}),
              smf::getInstrumentFromMidiAddress(Spec::GS, {8, 0, 50}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GM2, widePiano), (Address{121, 1, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::GS, uprightPiano), (Address{1, 0, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, mellowPiano), (Address{0, 18, 0}));
    EXPECT_EQ(smf::getMidiAddressForInstrument(Spec::XG, xgDog), (Address{64, 0, 48}));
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
