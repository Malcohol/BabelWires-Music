/**
 * Channel-voice event controlling the sustain pedal state of a channel.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/sustainEvent.hpp>

#include <BaseLib/Hash/hash.hpp>

#include <cstdint>
#include <memory>

namespace {
    struct SustainEventSession final : bw_music::SimultaneousEventSession {
        SustainEventSession(std::uint64_t hierarchyId, bool isOn)
            : m_hierarchyId(hierarchyId)
            , m_preserveOff(isOn) {}

        EventAndTraversalAction onEarlierEvent(const bw_music::TrackEvent& earlierEvent) override {
            const auto* earlierSustain = earlierEvent.tryAs<bw_music::SustainEvent>();
            if (!earlierSustain || (earlierSustain->getHierarchyId() != m_hierarchyId)) {
                return EventAndTraversalAction::KeepAndContinue;
            }
            if (m_preserveOff && !earlierSustain->isSustainOn()) {
                m_preserveOff = false;
                return EventAndTraversalAction::KeepAndContinue;
            }
            return EventAndTraversalAction::RemoveAndContinue;
        }

        std::uint64_t m_hierarchyId;
        bool m_preserveOff;
    };
} // namespace

std::unique_ptr<bw_music::SimultaneousEventSession> bw_music::SustainEvent::createSimultaneousEventSession() {
    return std::make_unique<SustainEventSession>(getHierarchyId(), isSustainOn());
}

std::size_t bw_music::SustainEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("Sustain"), m_timeSinceLastEvent, m_sustain);
}

bool bw_music::SustainEvent::doIsPayloadEqual(const TrackEvent& other) const {
    const auto& otherSustain = static_cast<const SustainEvent&>(other);
    return TrackEvent::doIsPayloadEqual(other) && (m_sustain == otherSustain.m_sustain);
}