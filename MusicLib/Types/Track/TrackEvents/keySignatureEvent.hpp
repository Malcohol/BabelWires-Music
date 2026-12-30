/**
 * A timed track event for sequence-wide key signature changes.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/Types/Track/TrackEvents/Interfaces/sameTypeSubsumingEventMixin.hpp>
#include <MusicLib/Types/Track/TrackEvents/trackEvent.hpp>
#include <MusicLib/Types/keySignature.hpp>

namespace bw_music {
    /// A timed track event for sequence-wide key signature changes.
    struct MUSICLIB_API KeySignatureEvent : public TrackEvent, public SameTypeSubsumingEventMixin<KeySignatureEvent> {
        DOWNCASTABLE(KeySignatureEvent, TrackEvent);
        STREAM_EVENT(KeySignatureEvent);
        QUERYABLE_INTERFACE_PROVIDER(TrackEvent, SimultaneousEventSubsumptionInterface);

        KeySignatureEvent(Duration timeSinceLastEvent, KeySignature value)
            : TrackEvent(timeSinceLastEvent)
            , m_keySignature(value) {}

        KeySignature getKeySignature() const { return m_keySignature; }

        std::size_t getHash() const override;

      protected:
        bool doIsPayloadEqual(const TrackEvent& other) const override;

      private:
        KeySignature m_keySignature;
    };
} // namespace bw_music
