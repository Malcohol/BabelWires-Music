/**
 * A timed track event for sequence-wide time signature changes.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/timeSignatureEvent.hpp>

#include <BaseLib/Hash/hash.hpp>

std::size_t bw_music::TimeSignatureEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("TimeSignature"), m_timeSinceLastEvent, m_timeSignature.getHash());
}

bool bw_music::TimeSignatureEvent::doIsPayloadEqual(const TrackEvent& other) const {
    const auto& otherTime = static_cast<const TimeSignatureEvent&>(other);
    return m_timeSignature == otherTime.m_timeSignature;
}
