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

    /// Represents a time signature in music.
    class MUSICLIB_API TimeSignature {
      public:
        /// Defaults to 4/4 with a standard quarter-note duration.
        TimeSignature()
            : TimeSignature(4, 2, Duration(1, 4)) {}

        /// The numerator and quarter-note duration must be positive.
        TimeSignature(std::uint8_t numerator, std::uint8_t denominatorPower, Duration quarterNoteDuration)
            : m_numerator(numerator)
            , m_denominatorPower(denominatorPower)
            , m_quarterNoteDuration(quarterNoteDuration) {
            assert((numerator > 0) && "A time signature numerator must be positive");
            assert((quarterNoteDuration > 0) && "A quarter-note duration must be positive");
        }

        /// The numerator of the time signature. This is always strictly positive.
        std::uint8_t getNumerator() const { return m_numerator; }

        /// The power of two representing the denominator of the time signature.
        std::uint8_t getDenominatorPower() const { return m_denominatorPower; }

        /// Duration of a notated quarter note in model time, which is not necessarily 1/4.
        /// The numerator and denominator are interpreted in terms of this duration.
        /// This duration is always strictly positive.
        Duration getQuarterNoteDuration() const { return m_quarterNoteDuration; }

        bool operator==(TimeSignature other) const {
            return (m_numerator == other.m_numerator) && (m_denominatorPower == other.m_denominatorPower) &&
                   (m_quarterNoteDuration == other.m_quarterNoteDuration);
        }

        bool operator!=(TimeSignature other) const { return !(*this == other); }

        std::size_t getHash() const;

    private:
        /// Strictly positive
        std::uint8_t m_numerator;
        std::uint8_t m_denominatorPower;
        /// Strictly positive
        Duration m_quarterNoteDuration;
    };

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
