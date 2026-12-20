/**
 * Base type for events that change instrument state.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <MusicLib/Types/Track/TrackEvents/Interfaces/simultaneousEventSubsumptionInterface.hpp>
#include <MusicLib/Types/Track/TrackEvents/trackEvent.hpp>

#include <memory>

namespace bw_music {
    /// Instrument state applies to the notes using that instrument.
    /// By default, later simultaneous events of the same concrete InstrumentEvent type subsume earlier ones.
    class MUSICLIB_API InstrumentEvent : public TrackEvent, public SimultaneousEventSubsumptionInterface {
      public:
        DOWNCASTABLE(InstrumentEvent, TrackEvent);
        STREAM_EVENT_ABSTRACT(InstrumentEvent);
        QUERYABLE_INTERFACE_PROVIDER(TrackEvent, SimultaneousEventSubsumptionInterface);

        static GroupKey::Category getInstrumentEventCategory();

        GroupingInfo getGroupingInfo() const override;
        std::unique_ptr<SimultaneousEventSession> createSimultaneousEventSession() override;

      protected:
        explicit InstrumentEvent(ModelDuration timeSinceLastEvent)
            : TrackEvent(timeSinceLastEvent) {}
    };
} // namespace bw_music
