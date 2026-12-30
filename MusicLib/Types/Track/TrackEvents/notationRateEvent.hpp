/**
 * A timed track event for changes to the notation rate.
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
    /// Notated time per unit of model time. The implicit initial rate is 1.
    struct MUSICLIB_API NotationRateEvent : public TrackEvent, public SameTypeSubsumingEventMixin<NotationRateEvent> {
        DOWNCASTABLE(NotationRateEvent, TrackEvent);
        STREAM_EVENT(NotationRateEvent);
        QUERYABLE_INTERFACE_PROVIDER(TrackEvent, SimultaneousEventSubsumptionInterface);

        NotationRateEvent(Duration timeSinceLastEvent, babelwires::Rational rate)
            : TrackEvent(timeSinceLastEvent)
            , m_rate(rate) {
            assert((rate > 0) && "A notation rate must be positive");
        }

        babelwires::Rational getRate() const { return m_rate; }
        std::size_t getHash() const override;

      protected:
        bool doIsPayloadEqual(const TrackEvent& other) const override;

      private:
        babelwires::Rational m_rate;
    };
} // namespace bw_music
