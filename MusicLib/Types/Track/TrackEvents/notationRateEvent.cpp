/**
 * A timed track event for changes to the notation rate.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/notationRateEvent.hpp>

#include <BaseLib/Hash/hash.hpp>

std::size_t bw_music::NotationRateEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("NotationRate"), m_timeSinceLastEvent, m_rate);
}

bool bw_music::NotationRateEvent::doIsPayloadEqual(const TrackEvent& other) const {
    return m_rate == static_cast<const NotationRateEvent&>(other).m_rate;
}
