/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include "MusicLib/Types/timeSignatureType.hpp"

#include <BabelWiresLib/Types/Int/intTypeConstructor.hpp>
#include <BabelWiresLib/Types/Rational/rationalTypeConstructor.hpp>

bw_music::TimeSignatureType::TimeSignatureType(const babelwires::TypeSystem& typeSystem)
    : babelwires::RecordType(
          getThisIdentifier(), typeSystem,
          {{BW_SHORT_ID("Num", "Numerator", "769d0f84-c8d4-476d-89f9-3efdc0113a8f"),
            babelwires::IntTypeConstructor::makeTypeExp(1, 255, 4)},
           {BW_SHORT_ID("DenomP", "Denominator Power", "af0abf86-10ae-4f82-8c27-e41624a121be"),
            babelwires::IntTypeConstructor::makeTypeExp(0, 255, 2)},
           {BW_SHORT_ID("QtrNot", "Quarter Note Duration", "f62d0053-8ae4-47bb-9ff2-79f0ed735b84"),
            babelwires::RationalTypeConstructor::makeTypeExp(babelwires::Rational(1, 1 << 16),
                                                             std::numeric_limits<babelwires::Rational>::max(), 1),
            babelwires::RecordType::Optionality::optionalDefaultInactive}}) {}