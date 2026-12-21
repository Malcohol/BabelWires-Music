/**
 * Identifiers for unknown melodic instruments.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Instruments/unknownInstruments.hpp>

ENUM_DEFINE_ENUM_VALUE_SOURCE(bw_music::UnknownInstruments, UNKNOWN_INSTRUMENTS);

bw_music::UnknownInstruments::UnknownInstruments()
    : EnumType(getThisIdentifier(), getStaticValueSet(), 0) {}
