/**
 * A timed track event for changes to the metronome interval.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/metronomeIntervalEvent.hpp>

#include <BaseLib/Hash/hash.hpp>

std::size_t bw_music::MetronomeIntervalEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("MetronomeInterval"), m_timeSinceLastEvent, m_interval);
}

bool bw_music::MetronomeIntervalEvent::doIsPayloadEqual(const TrackEvent& other) const {
    return m_interval == static_cast<const MetronomeIntervalEvent&>(other).m_interval;
}
