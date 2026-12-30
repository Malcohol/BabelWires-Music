/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <BaseLib/Result/result.hpp>

#include <cassert>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>

namespace bw_music {

    /// Represents a time signature in music.
    /// Note: The MIDI standard supports denominators up to 2^255, but high
    /// values are absurd so we limit the denominator power to a more reasonable
    /// range.
    class MUSICLIB_API TimeSignature {
      public:
        /// The largest supported power of two in a time signature denominator.
        static constexpr unsigned int c_maxDenominatorPower = 10;
        static_assert(c_maxDenominatorPower <= std::numeric_limits<std::uint8_t>::max());

        /// Defaults to 4/4.
        TimeSignature()
            : TimeSignature(4, 2) {}

        /// The numerator must be positive and the denominator power must not exceed c_maxDenominatorPower.
        TimeSignature(std::uint8_t numerator, std::uint8_t denominatorPower)
            : m_numerator(numerator)
            , m_denominatorPower(denominatorPower) {
            assert((numerator > 0) && "A time signature numerator must be positive");
            assert((denominatorPower <= c_maxDenominatorPower) && "Time signature denominator power is too large");
        }

        /// The numerator of the time signature. This is always strictly positive.
        std::uint8_t getNumerator() const { return m_numerator; }

        /// The power of two representing the denominator of the time signature.
        std::uint8_t getDenominatorPower() const { return m_denominatorPower; }

        bool operator==(TimeSignature other) const {
            return (m_numerator == other.m_numerator) && (m_denominatorPower == other.m_denominatorPower);
        }

        bool operator!=(TimeSignature other) const { return !(*this == other); }

        std::size_t getHash() const;

        /// The written numerator and denominator, without reducing the fraction.
        std::string serializeToString() const;

        /// Parse a numerator from 1 to 255 and a denominator from 1 to 2^c_maxDenominatorPower.
        static babelwires::ResultT<TimeSignature> deserializeFromString(std::string_view str);

    private:
        /// Strictly positive
        std::uint8_t m_numerator;
        std::uint8_t m_denominatorPower;
    };

} // namespace bw_music
