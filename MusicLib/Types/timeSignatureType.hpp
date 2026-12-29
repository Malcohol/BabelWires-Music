/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <MusicLib/duration.hpp>

#include <BabelWiresLib/Instance/instance.hpp>
#include <BabelWiresLib/Types/Record/recordType.hpp>

#include <cassert>
#include <cstdint>

namespace bw_music {

    class MUSICLIB_API TimeSignatureType : public babelwires::RecordType {
      public:
        DOWNCASTABLE(TimeSignatureType, babelwires::RecordType);
        REGISTERED_TYPE("TimeSignature", "Time Signature", "3250489e-88e8-446e-beb8-7c38fb7f4c82", 1);
        TimeSignatureType(const babelwires::TypeSystem& typeSystem);

        DECLARE_INSTANCE_BEGIN(TimeSignatureType)
        DECLARE_INSTANCE_FIELD(Numerator, babelwires::IntType)
        DECLARE_INSTANCE_FIELD(DenominatorPower, babelwires::IntType)
        DECLARE_INSTANCE_FIELD_OPTIONAL(QuarterNoteDuration, babelwires::RationalType)
        DECLARE_INSTANCE_END()
    };

} // namespace bw_music
