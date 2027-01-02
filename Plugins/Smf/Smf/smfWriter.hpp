/**
 * Write a Standard MIDI File based on the contents of a tree of Features.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <Smf/Percussion/standardPercussionSets.hpp>
#include <Smf/smfSequence.hpp>

#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/pitch.hpp>
#include <MusicLib/duration.hpp>

#include <array>
#include <bitset>
#include <cstdint>
#include <optional>
#include <ostream>
#include <tuple>
#include <vector>

namespace babelwires {
    struct UserLogger;
}

namespace bw_music {
    class SelectInstrumentEvent;
    class Track;
    class TrackEvent;
    class TimeSignature;
} // namespace bw_music

namespace smf {

    class SmfWriter {
      public:
        SmfWriter(const babelwires::Context& context, babelwires::UserLogger& userLogger,
                  const babelwires::ValueTreeRoot& sequence, std::ostream& output);

        void write();

      protected:
        SmfSequence::ConstInstance getSmfSequenceConst() const;

        void writeUint16(std::uint16_t i);
        void writeUint24(std::uint32_t i);
        void writeUint32(std::uint32_t i);
        void writeVariableLengthQuantity(std::uint32_t i);

        /// Write the delta of the given absolute time, rounding it to MIDI ticks.
        // TODO previousTime is not used.
        void writeModelDuration(const bw_music::Duration& time, const bw_music::Duration& previousTime);

        /// Classify whether an event can be written on its channel.
        enum class WriteTrackEventResult { Written, WrongCategory, NotInPercussionSet, Warned };
        WriteTrackEventResult writeTrackEvent(int channelNumber, bw_music::Duration eventTime,
                                              bw_music::Duration previousEventTime, const bw_music::TrackEvent& e);

        WriteTrackEventResult writeInstrumentSelection(int channelNumber, bw_music::Duration eventTime,
                                                       bw_music::Duration previousEventTime,
                                                       const bw_music::SelectInstrumentEvent& selection);

        bool writeGlobalTrackEvent(bw_music::Duration timeSinceLastEvent, const bw_music::TrackEvent& e);

        void writeTempoEvent(bw_music::Tempo tempo);
        void writeTimeSignature(bw_music::Duration eventTime, bw_music::Duration previousEventTime,
                                const bw_music::TimeSignature& signature, babelwires::Rational notationRate,
                                bw_music::Duration metronomeInterval);

        /// type is the integer 0..15 which defines which type of text meta-event should be issued.
        void writeTextMetaEvent(int type, const babelwires::Text& text);

        using ChannelAndTrack = std::tuple<int, const bw_music::Track*>;
        using OutputTracks = std::vector<std::vector<ChannelAndTrack>>;

        void writeTrackEvents(const std::vector<ChannelAndTrack>& tracks);

        void writeHeaderChunk(const OutputTracks& tracks);

        /// Write the events for the given track.
        void writeTrack(const std::vector<ChannelAndTrack>& tracks, bool includeGlobalSetup);

        /// Write non-channel-specific setup information.
        void writeGlobalSetup(const bw_music::Track* globalTrack);

        template <std::size_t N> void writeMessage(const std::array<std::uint8_t, N>& message);

        /// Write a GS rhythm-part mode message after its delta time.
        void writeGsPartMode(int channelNumber, babelwires::Byte mode);

        /// Assumes timeSinceLastEvent has already been written
        void write14bitControllerEventContents(int channelNumber, babelwires::Byte controllerMsb,
                                               babelwires::Byte controllerLsb, std::uint32_t value);

        /// Insert a NoteOff on some channel for a pitch that isn't currently playing.
        /// If that cannot be done (i.e., all pitches are currently playing), pitch 0 will be used.
        void addNoOpEvent(std::int64_t tick);

        /// Insert no-op events if the gap to the target tick is too long to represent in a MIDI delta-time.
        void padWithNoOpsIfGapTooLong(std::int64_t targetTick);

        /// Clear any pending channel prefix with a no-op event to ensure the prefix does not apply to a
        /// subsequent non-channel meta-event.
        void prepareNonChannelMetaEvent(bw_music::Duration eventTime);

        /// Determine from the events in the tracks what percussion kit (allowed for the channelNumber) includes the
        /// largest number of the events.
        void setUpPercussionKit(const std::unordered_set<babelwires::ShortId>& instrumentsInUse, int channelNumber);

        void setUpChannels(const OutputTracks& tracks);

      private:
        const babelwires::Context& m_projectContext;
        babelwires::UserLogger& m_userLogger;
        const babelwires::ValueTreeRoot& m_smfFeature;
        std::ostream& m_ostream;
        std::ostream* m_os;
        /// Always use metrical time. Quater-note division.
        int m_division;
        bool m_warnedAboutRounding = false;

        /// The absolute tick of the last output event written to the current MIDI track.
        std::int64_t m_lastOutputTick = 0;

        /// When a channel prefix event is written, the channel number is recorded here.
        /// The channel prefix stays active until a channel event or another channel prefix event is written.
        std::optional<std::uint8_t> m_currentChannelPrefix;

        /// When writing a MIDI track, these are the channels will contribute events to the track. This is used
        /// when adding NoOp events, so they preferentially target channels that are already in use.
        std::bitset<16> m_currentTrackChannels;

        StandardPercussionSets m_standardPercussionSets;

        struct ChannelSetup {
            /// This is non-null when the pitches in the data should be interpreted as percussion events from the given
            /// kit.
            const bw_music::PercussionSetWithPitchMap* m_kitIfPercussion = nullptr;
            /// This channel has some events which use banks, so always send GM bank select messages to avoid re-using
            /// banks from earlier events.
            bool m_requiresGmBankSelects = false;
            /// Has channel set-up information been written for this channel yet?
            /// (Since more than one track can correspond to a channel, we only want to write this for the first track
            /// for each channel.)
            bool m_setupWritten = false;
        };

        std::array<ChannelSetup, 16> m_channelSetup;

        /// Stores note occupancy for one channel so harmless note-offs can be written.
        struct NoOpInfo {
            NoOpInfo() = default;
            NoOpInfo(int channel, const ChannelSetup& channelSetup, const OutputTracks& tracks, int division);

            struct NoteState {
                std::int64_t m_tick;
                std::bitset<128> m_activePitches;
            };

            using NoteStates = std::vector<NoteState>;

            std::bitset<128> m_neverActivePitches;
            NoteStates m_noteStates;

            /// Prefer the lowest never-active pitch, then the lowest inactive pitch.
            std::optional<bw_music::Pitch> chooseInactivePitch(std::int64_t tick) const;
        };

        std::array<NoOpInfo, 16> m_noOpInfo;
    };
    /// Callers should check the output stream for write errors.
    void writeToSmf(const babelwires::Context& context, babelwires::UserLogger& userLogger,
                    const babelwires::ValueTreeRoot& sequence, std::ostream& output);

} // namespace smf
