/**
 * Built-in melodic instruments and standard collections.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Instruments/builtInInstruments.hpp>

#include <cassert>
#include <cstddef>

namespace {
    using Instrument = bw_music::BuiltInInstruments::Value;

    enum InstrumentCollection : unsigned char {
        Gm = 1 << 0,
        Gm2 = 1 << 1,
        Gs = 1 << 2,
        Xg = 1 << 3,
        Unknown = 1 << 4,
        All = Gm | Gm2 | Gs | Xg
    };

    struct InstrumentMembership {
        Instrument m_instrument;
        unsigned char m_collections;
    };

#define BW_INSTRUMENT_COLLECTIONS(ID, NAME, UUID, COLLECTIONS) {Instrument::ID, COLLECTIONS},
#define BW_ALIAS_COLLECTIONS(ID, NAME, COLLECTIONS) {Instrument::ID, COLLECTIONS},
    constexpr InstrumentMembership c_memberships[] = {
        BW_BUILT_IN_INSTRUMENTS(BW_INSTRUMENT_COLLECTIONS, BW_ALIAS_COLLECTIONS)};
#undef BW_ALIAS_COLLECTIONS
#undef BW_INSTRUMENT_COLLECTIONS

    babelwires::EnumType::ValueSet getInstrumentsInCollection(const babelwires::EnumType::ValueSet& allInstruments,
                                                              InstrumentCollection collection) {
        babelwires::EnumType::ValueSet result;
        for (const auto& membership : c_memberships) {
            if (membership.m_collections & collection) {
                result.emplace_back(allInstruments[static_cast<std::size_t>(membership.m_instrument)]);
            }
        }
        return result;
    }
} // namespace

#define BW_INSTRUMENT_INITIALIZER(ID, NAME, UUID, STANDARDS) {#ID, NAME, UUID},
#define BW_INSTRUMENT_NO_INITIALIZER(ID, NAME, STANDARDS)
const babelwires::IdentifiersSource bw_music::BuiltInInstruments::s_enumValueInitializers = {
    BW_BUILT_IN_INSTRUMENTS(BW_INSTRUMENT_INITIALIZER, BW_INSTRUMENT_NO_INITIALIZER)};
#undef BW_INSTRUMENT_NO_INITIALIZER
#undef BW_INSTRUMENT_INITIALIZER

bw_music::BuiltInInstruments::BuiltInInstruments()
    : EnumType(getThisIdentifier(), getStaticValueSet(), 0) {}

bw_music::GmInstruments::GmInstruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getInstrumentsInCollection(builtInInstruments.getValueSet(), Gm), 0) {}

bw_music::GsInstruments::GsInstruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getInstrumentsInCollection(builtInInstruments.getValueSet(), Gs), 0) {}

bw_music::XgInstruments::XgInstruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getInstrumentsInCollection(builtInInstruments.getValueSet(), Xg), 0) {}

    bw_music::Gm2Instruments::Gm2Instruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getInstrumentsInCollection(builtInInstruments.getValueSet(), Gm2), 0) {}

bw_music::UnknownInstruments::UnknownInstruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getInstrumentsInCollection(builtInInstruments.getValueSet(), Unknown), 0) {}

babelwires::ShortId bw_music::UnknownInstruments::getUnknownInstrument(unsigned int index) {
    constexpr auto firstIndex = static_cast<unsigned int>(BuiltInInstruments::Value::Unk01);
    constexpr auto lastIndex = static_cast<unsigned int>(BuiltInInstruments::Value::Unk16);
    static_assert(lastIndex - firstIndex == c_numUnknownInstruments - 1, "Unknown instruments must be contiguous");
    assert(index <= lastIndex - firstIndex);
    static const auto& values = BuiltInInstruments::getStaticValueSet();
    return values[firstIndex + index];
}
