/**
 * Base type for events that change instrument state.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/instrumentEvent.hpp>

#include <BaseLib/Identifiers/registeredIdentifier.hpp>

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

bw_music::TrackEvent::GroupKey::Category bw_music::InstrumentEvent::getInstrumentEventCategory() {
    return BW_MEDIUM_ID("Instrument", "Instrument", "ffdfd08b-cfe0-43c3-b0dc-7c174646e9f2");
}

bw_music::TrackEvent::GroupingInfo bw_music::InstrumentEvent::getGroupingInfo() const {
    return {{getInstrumentEventCategory()}, GroupRole::NotInGroup};
}

std::unique_ptr<bw_music::SimultaneousEventSession> bw_music::InstrumentEvent::createSimultaneousEventSession() {
    return std::make_unique<InstrumentEventSession>(getHierarchyId());
}
