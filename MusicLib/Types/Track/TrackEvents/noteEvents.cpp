/**
 * NoteEvents describe musical notes.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>

#include <BaseLib/Hash/hash.hpp>
#include <BaseLib/Identifiers/registeredIdentifier.hpp>

#include <algorithm>
#include <sstream>

bw_music::TrackEvent::GroupKey::Category bw_music::NoteEvent::getNoteEventCategory() {
    return BW_MEDIUM_ID("Notes", "Notes", "b4303406-2c1d-477d-ae0e-7db718096c4d");
}

bool bw_music::NoteEvent::transpose(int pitchOffset, TransposeOutOfRangePolicy outOfRangePolicy) {
    const auto newPitchOpt = bw_music::transposePitch(static_cast<int>(m_pitch), pitchOffset, outOfRangePolicy);
    if (newPitchOpt.has_value()) {
        m_pitch = static_cast<Pitch>(newPitchOpt.value());
        return true;
    } else {
        return false;
    }
}

bool bw_music::NoteEvent::doIsPayloadEqual(const TrackEvent& other) const {
    auto& otherNote = static_cast<const NoteEvent&>(other);
    return TrackEvent::doIsPayloadEqual(other) && (m_pitch == otherNote.m_pitch);
}

bool bw_music::NoteEventWithVelocity::doIsPayloadEqual(const TrackEvent& other) const {
    auto& otherNote = static_cast<const NoteEventWithVelocity&>(other);
    return NoteEvent::doIsPayloadEqual(other) && (m_velocity == otherNote.m_velocity);
}

void bw_music::NoteOnEvent::createEndEvent(TrackEventHolder& dest, ModelDuration timeSinceLastEvent) const {
    // Create a NoteOffEvent with the same pitch.
    // Use the default NoteOffEvent velocity unless the NoteOnEvent's velocity is lower.
    dest = NoteOffEvent(timeSinceLastEvent, m_pitch,
                        std::min(m_velocity, static_cast<VelocityStorage>(NoteOffEvent::c_defaultVelocity)));
}

std::size_t bw_music::NoteOnEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("NoteOn"), m_timeSinceLastEvent, m_pitch, m_velocity);
}

bw_music::TrackEvent::GroupingInfo bw_music::NoteOnEvent::getGroupingInfo() const {
    return {getNoteEventCategory(), m_pitch, GroupRole::StartOfGroup};
}

std::size_t bw_music::NoteOffEvent::getHash() const {
    return babelwires::hash::mixtureOf(static_cast<const char*>("NoteOff"), m_timeSinceLastEvent, m_pitch, m_velocity);
}

bw_music::TrackEvent::GroupingInfo bw_music::NoteOffEvent::getGroupingInfo() const {
    return {getNoteEventCategory(), m_pitch, GroupRole::EndOfGroup};
}

