/**
 * Base type for events that change instrument state.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>

#include <cstdint>
#include <memory>

namespace {
    struct InstrumentEventSession final : bw_music::SimultaneousEventSession {
        explicit InstrumentEventSession(std::uint64_t hierarchyId)
            : m_hierarchyId(hierarchyId) {}

        EventAndTraversalAction onEarlierEvent(const bw_music::TrackEvent& earlierEvent) override {
            return (earlierEvent.getHierarchyId() == m_hierarchyId) ? EventAndTraversalAction::RemoveAndContinue
                                                                    : EventAndTraversalAction::KeepAndContinue;
        }

        std::uint64_t m_hierarchyId;
    };
} // namespace

std::unique_ptr<bw_music::SimultaneousEventSession> bw_music::InstrumentEvent::createSimultaneousEventSession() {
    return std::make_unique<InstrumentEventSession>(getHierarchyId());
}
