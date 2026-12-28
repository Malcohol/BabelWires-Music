/**
 * A timed track event for sequence-wide key signature changes.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>

#include <BaseLib/Hash/hash.hpp>

std::size_t bw_music::KeySignatureEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("KeySignature"), m_timeSinceLastEvent,
                                       m_keySignature.m_accidentals, m_keySignature.m_mode);
}

bool bw_music::KeySignatureEvent::doIsPayloadEqual(const TrackEvent& other) const {
    const auto& otherKey = static_cast<const KeySignatureEvent&>(other);
    return m_keySignature == otherKey.m_keySignature;
}
