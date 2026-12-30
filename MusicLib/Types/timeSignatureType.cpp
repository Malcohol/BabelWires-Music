/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include "MusicLib/Types/timeSignatureType.hpp"

#include <BabelWiresLib/Types/Int/intTypeConstructor.hpp>

bw_music::TimeSignatureType::TimeSignatureType(const babelwires::TypeSystem& typeSystem)
    : babelwires::RecordType(
          getThisIdentifier(), typeSystem,
          {{BW_SHORT_ID("Num", "Numerator", "769d0f84-c8d4-476d-89f9-3efdc0113a8f"),
            babelwires::IntTypeConstructor::makeTypeExp(1, 255, 4)},
           {BW_SHORT_ID("DenomP", "Denominator Power", "af0abf86-10ae-4f82-8c27-e41624a121be"),
            babelwires::IntTypeConstructor::makeTypeExp(0, 255, 2)}}) {}