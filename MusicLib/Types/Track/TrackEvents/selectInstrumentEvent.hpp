/**
 * An event selecting a melodic instrument.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>

namespace bw_music {
    /// Event selecting a melodic instrument.
    /// The selected instrument may be one of the BuiltInInstruments or an instrument
    /// defined externally.
    class MUSICLIB_API SelectInstrumentEvent : public InstrumentEvent {
      public:
        DOWNCASTABLE(SelectInstrumentEvent, InstrumentEvent);
        STREAM_EVENT(SelectInstrumentEvent);

        SelectInstrumentEvent(ModelDuration timeSinceLastEvent, babelwires::ShortId instrument)
            : InstrumentEvent(timeSinceLastEvent)
            , m_instrument(instrument) {}

        babelwires::ShortId getInstrument() const { return m_instrument; }

        std::size_t getHash() const override;
         
        /// Overridden because subclasses are expected, but known to be handled by the coalescing mechanism.
        std::unique_ptr<SimultaneousEventSession> createSimultaneousEventSession() override;

      protected:
        bool doIsPayloadEqual(const TrackEvent& other) const override;

      private:
        const babelwires::ShortId m_instrument;
    };
} // namespace bw_music
