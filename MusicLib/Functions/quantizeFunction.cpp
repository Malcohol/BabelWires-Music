/**
 * Quantize track events.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Functions/quantizeFunction.hpp>

#include <MusicLib/Types/Track/trackBuilder.hpp>

namespace {
    bw_music::Duration getIdealTime(bw_music::Duration time, bw_music::Duration beat) {
        auto [div, mod] = time.divmod(beat);
        if (mod >= beat / 2) {
            ++div;
        }
        return beat * div;
    }
} // namespace

babelwires::ResultT<bw_music::Track> bw_music::quantize(const Track& trackIn, Duration beat) {
    TrackBuilder track;

    Duration currentTimeSinceLastEvent;

    // The absolute time of the current event in trackIn.
    Duration trackInAbsoluteTime;
    Duration trackOutAbsoluteTime;

    for (auto it = trackIn.begin(); it != trackIn.end(); ++it) {
        const Duration timeSinceLastEvent = it->getTimeSinceLastEvent();

        Duration newTimeSinceLastEvent;
        if (timeSinceLastEvent > 0) {
            trackInAbsoluteTime += timeSinceLastEvent;
            const Duration idealTime = getIdealTime(trackInAbsoluteTime, beat);
            const Duration newTimeSinceLastEvent = idealTime - trackOutAbsoluteTime;
            TrackEventHolder event = *it;
            event->setTimeSinceLastEvent(newTimeSinceLastEvent);
            track.addEvent(event.release());
            trackOutAbsoluteTime += newTimeSinceLastEvent;
        } else {
            track.addEvent(*it);
        }
    }
    const Duration idealDuration = getIdealTime(trackIn.getDuration(), beat);
    return track.finishAndGetTrack(idealDuration);
}
