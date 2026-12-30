/**
 * A timed track event for changes to the metronome interval.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/Types/Track/TrackEvents/Interfaces/sameTypeSubsumingEventMixin.hpp>
#include <MusicLib/Types/Track/TrackEvents/trackEvent.hpp>

#include <cassert>

namespace bw_music {
    /// Positive click interval in model time. The implicit initial interval is 1/4.
    struct MUSICLIB_API MetronomeIntervalEvent
        : public TrackEvent
        , public SameTypeSubsumingEventMixin<MetronomeIntervalEvent> {
        DOWNCASTABLE(MetronomeIntervalEvent, TrackEvent);
        STREAM_EVENT(MetronomeIntervalEvent);
        QUERYABLE_INTERFACE_PROVIDER(TrackEvent, SimultaneousEventSubsumptionInterface);

        MetronomeIntervalEvent(Duration timeSinceLastEvent, Duration interval)
            : TrackEvent(timeSinceLastEvent)
            , m_interval(interval) {
            assert((interval > 0) && "A metronome interval must be positive");
        }

        Duration getInterval() const { return m_interval; }
        std::size_t getHash() const override;

      protected:
        bool doIsPayloadEqual(const TrackEvent& other) const override;

      private:
        Duration m_interval;
    };
} // namespace bw_music
