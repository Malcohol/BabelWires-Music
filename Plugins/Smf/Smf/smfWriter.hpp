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
#include <MusicLib/duration.hpp>

#include <cstdint>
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
        /// Write the delta between two absolute times, rounding them to MIDI ticks.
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

        /// Determine from the events in the tracks what percussion kit (allowed for the channelNumber) includes the
        /// largest number of the events.
        void setUpPercussionKit(const std::unordered_set<babelwires::ShortId>& instrumentsInUse, int channelNumber);

        void setUpChannels(const OutputTracks& tracks);

        template <std::size_t N> void writeMessage(const std::array<std::uint8_t, N>& message);

        /// Write a GS rhythm-part mode message after its delta time.
        void writeGsPartMode(int channelNumber, babelwires::Byte mode);

        /// Assumes timeSinceLastEvent has already been written
        void write14bitControllerEventContents(int channelNumber, babelwires::Byte controllerMsb, babelwires::Byte controllerLsb, std::uint32_t value);

      private:
        const babelwires::Context& m_projectContext;
        babelwires::UserLogger& m_userLogger;
        const babelwires::ValueTreeRoot& m_smfFeature;
        std::ostream& m_ostream;
        std::ostream* m_os;
        /// Always use metrical time. Quater-note division.
        int m_division;
        bool m_warnedAboutRounding = false;
        bool m_warnedAboutTruncation = false;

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
    };

    /// Check the output stream for write errors.
    void writeToSmf(const babelwires::Context& context, babelwires::UserLogger& userLogger,
                    const babelwires::ValueTreeRoot& sequence, std::ostream& output);

} // namespace smf
