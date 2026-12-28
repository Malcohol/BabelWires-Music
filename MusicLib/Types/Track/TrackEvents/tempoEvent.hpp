/**
 * A timed track event for sequence-wide tempo changes.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <MusicLib/Types/Track/TrackEvents/Interfaces/sameTypeSubsumingEventMixin.hpp>
#include <MusicLib/Types/Track/TrackEvents/trackEvent.hpp>
#include <MusicLib/DataTypes/tempo.hpp>

namespace bw_music {
    /// A timed track event for sequence-wide tempo changes.
    struct MUSICLIB_API TempoEvent : public TrackEvent, public SameTypeSubsumingEventMixin<TempoEvent> {
        DOWNCASTABLE(TempoEvent, TrackEvent);
        STREAM_EVENT(TempoEvent);
        QUERYABLE_INTERFACE_PROVIDER(TrackEvent, SimultaneousEventSubsumptionInterface);

        /// Construct from a tempo value in beats per minute.
        /// Asserts that the value is positive and representable in MIDI tempo storage.
        TempoEvent(Duration timeSinceLastEvent, double bpm);

        /// Construct from a TempoStorage value.
        TempoEvent(Duration timeSinceLastEvent, Tempo value);

        /// Get the tempo in beats per minute.
        double getBpm() const;

        /// Get the contents as a Tempo.
        /// This is the preferred way to obtain the value during serialization.
        Tempo getTempoValue() const;

        std::size_t getHash() const override;

      public:
        template <std::integral Integral> TempoEvent(Duration, Integral) = delete;

      protected:
        bool doIsPayloadEqual(const TrackEvent& other) const override;

      private:
        static Tempo assertTempoStorageFromBpm(double bpm);

        Tempo m_tempo;
    };
} // namespace bw_music

#include <MusicLib/Types/Track/TrackEvents/tempoEvent_inl.hpp>