/**
 * Timed text and lyric events.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/textEvents.hpp>

#include <BaseLib/Hash/hash.hpp>

std::size_t bw_music::TextEvent::getHash() const {
    return babelwires::hash::mixtureOf(getHierarchyId(), m_timeSinceLastEvent, m_text);
}

bool bw_music::TextEvent::doIsPayloadEqual(const TrackEvent& other) const {
    return m_text == static_cast<const TextEvent&>(other).m_text;
}
