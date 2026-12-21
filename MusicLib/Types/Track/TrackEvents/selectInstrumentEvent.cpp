/**
 * An event selecting a melodic instrument.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>

#include <BaseLib/Hash/hash.hpp>

namespace {
    struct SelectInstrumentEventSession final : bw_music::SimultaneousEventSession {
        EventAndTraversalAction onEarlierEvent(const bw_music::TrackEvent& earlierEvent) override {
            return earlierEvent.tryAs<bw_music::SelectInstrumentEvent>() ? EventAndTraversalAction::RemoveAndContinue
                                                                        : EventAndTraversalAction::KeepAndContinue;
        }
    };
} // namespace

std::size_t bw_music::SelectInstrumentEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("SelectInstrument"), m_timeSinceLastEvent, m_instrument);
}

bool bw_music::SelectInstrumentEvent::doIsPayloadEqual(const TrackEvent& other) const {
    const auto& otherSelection = static_cast<const SelectInstrumentEvent&>(other);
    return TrackEvent::doIsPayloadEqual(other) && (m_instrument == otherSelection.m_instrument);
}

std::unique_ptr<bw_music::SimultaneousEventSession> bw_music::SelectInstrumentEvent::createSimultaneousEventSession() {
    return std::make_unique<SelectInstrumentEventSession>();
}
