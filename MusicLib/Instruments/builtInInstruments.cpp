/**
 * Built-in melodic instruments and standard collections.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Instruments/builtInInstruments.hpp>

#include <iterator>

namespace {
    enum InstrumentStandard : unsigned char {
        Gm = 1 << 0,
        Gm2 = 1 << 1,
        Gs = 1 << 2,
        Xg = 1 << 3,
        All = Gm | Gm2 | Gs | Xg
    };

#define BW_INSTRUMENT_STANDARDS(ID, NAME, UUID, STANDARDS) STANDARDS,
    constexpr unsigned char c_standards[] = {BW_BUILT_IN_INSTRUMENTS(BW_INSTRUMENT_STANDARDS)};
#undef BW_INSTRUMENT_STANDARDS

    static_assert(std::size(c_standards) == static_cast<std::size_t>(bw_music::BuiltInInstruments::Value::NUM_VALUES));

    babelwires::EnumType::ValueSet getStandardInstruments(const bw_music::BuiltInInstruments& builtInInstruments,
                                                           InstrumentStandard standard) {
        const auto& allInstruments = builtInInstruments.getValueSet();
        babelwires::EnumType::ValueSet result;
        for (std::size_t i = 0; i < allInstruments.size(); ++i) {
            if (c_standards[i] & standard) {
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
    : EnumType(getThisIdentifier(), getStandardInstruments(builtInInstruments, Gm), 0) {}

bw_music::GsInstruments::GsInstruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getStandardInstruments(builtInInstruments, Gs), 0) {}

bw_music::XgInstruments::XgInstruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getStandardInstruments(builtInInstruments, Xg), 0) {}

    bw_music::Gm2Instruments::Gm2Instruments(const BuiltInInstruments& builtInInstruments)
    : EnumType(getThisIdentifier(), getStandardInstruments(builtInInstruments, Gm2), 0) {}

