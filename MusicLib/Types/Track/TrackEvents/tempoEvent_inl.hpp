/**
 * A timed track event for sequence-wide tempo changes.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <cassert>
#include <cmath>

inline bw_music::TempoEvent::TempoEvent(Duration timeSinceLastEvent, double bpm)
    : TempoEvent(timeSinceLastEvent, bw_music::Tempo::assertFromBpm(bpm)) {
}

inline bw_music::TempoEvent::TempoEvent(Duration timeSinceLastEvent, bw_music::Tempo value)
    : TrackEvent(timeSinceLastEvent)
    , m_tempo(value) {
}

inline double bw_music::TempoEvent::getBpm() const {
    return m_tempo.getBpm();
}

inline bw_music::Tempo bw_music::TempoEvent::getTempoValue() const { return m_tempo; }
