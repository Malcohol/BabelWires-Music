/**
 * A timed track event for sequence-wide time signature changes.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/DataTypes/timeSignature.hpp>
#include <MusicLib/Types/Track/TrackEvents/Interfaces/sameTypeSubsumingEventMixin.hpp>
#include <MusicLib/Types/Track/TrackEvents/trackEvent.hpp>

namespace bw_music {
    /// A timed track event for sequence-wide time signature changes.
    struct MUSICLIB_API TimeSignatureEvent : public TrackEvent, public SameTypeSubsumingEventMixin<TimeSignatureEvent> {
        DOWNCASTABLE(TimeSignatureEvent, TrackEvent);
        STREAM_EVENT(TimeSignatureEvent);
        QUERYABLE_INTERFACE_PROVIDER(TrackEvent, SimultaneousEventSubsumptionInterface);

        TimeSignatureEvent(Duration timeSinceLastEvent, TimeSignature value)
            : TrackEvent(timeSinceLastEvent)
            , m_timeSignature(value) {}

        TimeSignature getTimeSignature() const { return m_timeSignature; }

        std::size_t getHash() const override;

      protected:
        bool doIsPayloadEqual(const TrackEvent& other) const override;

      private:
        TimeSignature m_timeSignature;
    };
} // namespace bw_music
