/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include "MusicLib/DataTypes/timeSignature.hpp"

#include <BaseLib/Hash/hash.hpp>

std::size_t bw_music::TimeSignature::getHash() const {
    return babelwires::hash::mixtureOf(m_numerator, m_denominatorPower, m_quarterNoteDuration);
}
