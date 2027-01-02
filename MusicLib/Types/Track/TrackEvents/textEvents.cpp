/**
 * Timed text and lyric events.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/textEvents.hpp>

#include <BaseLib/Hash/hash.hpp>
#include <BaseLib/Identifiers/registeredIdentifier.hpp>

std::size_t bw_music::TextEvent::getHash() const {
    return babelwires::hash::mixtureOf(getHierarchyId(), m_timeSinceLastEvent, m_text);
}

bool bw_music::TextEvent::doIsPayloadEqual(const TrackEvent& other) const {
    return m_text == static_cast<const TextEvent&>(other).m_text;
}

bw_music::TrackEvent::GroupKey::Category bw_music::TextEvent::getTextEventCategory() {
    return BW_MEDIUM_ID("Text", "Text", "39897816-d7a8-4c8b-b8fc-049afa41a3ad");
}

bw_music::TrackEvent::GroupingInfo bw_music::TextEvent::getGroupingInfo() const {
    return {{getTextEventCategory()}, GroupRole::NotInGroup};
}
