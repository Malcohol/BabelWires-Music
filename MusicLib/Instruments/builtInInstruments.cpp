/**
 * Built-in melodic instruments and standard collections.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Instruments/builtInInstruments.hpp>

#include <cassert>
#include <iterator>

namespace {
    enum InstrumentCollection : unsigned char {
        Gm = 1 << 0,
        Gm2 = 1 << 1,
        Gs = 1 << 2,
        Xg = 1 << 3,
        Unknown = 1 << 4,
        All = Gm | Gm2 | Gs | Xg
    };

#define BW_INSTRUMENT_COLLECTIONS(ID, NAME, UUID, COLLECTIONS) COLLECTIONS,
    constexpr unsigned char c_collections[] = {BW_BUILT_IN_INSTRUMENTS(BW_INSTRUMENT_COLLECTIONS)};
#undef BW_INSTRUMENT_COLLECTIONS

    static_assert(std::size(c_collections) == static_cast<std::size_t>(bw_music::BuiltInInstruments::Value::NUM_VALUES));

    babelwires::EnumType::ValueSet getInstrumentsInCollection(const babelwires::EnumType::ValueSet& allInstruments,
                                                              InstrumentCollection collection) {
        babelwires::EnumType::ValueSet result;
        for (std::size_t i = 0; i < allInstruments.size(); ++i) {
            if (c_collections[i] & collection) {
                result.emplace_back(allInstruments[i]);
            }
        }
        return result;
    }
} // namespace

#define BW_INSTRUMENT_INITIALIZER(ID, NAME, UUID, STANDARDS) {#ID, NAME, UUID},
const babelwires::IdentifiersSource bw_music::BuiltInInstruments::s_enumValueInitializers = {
    BW_BUILT_IN_INSTRUMENTS(BW_INSTRUMENT_INITIALIZER)};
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
