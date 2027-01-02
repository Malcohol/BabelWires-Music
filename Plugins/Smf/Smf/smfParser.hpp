/**
 * Parse a Standard MIDI File into a tree of Features.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <Smf/Parsing/smfEventConsumer.hpp>
#include <Smf/Parsing/smfTrackEventConsumer.hpp>
#include <Smf/Percussion/standardPercussionSets.hpp>
#include <Smf/gmSpec.hpp>
#include <Smf/smfSequence.hpp>

#include <MusicLib/Types/Track/TrackEvents/trackEventCommon.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>
#include <MusicLib/DataTypes/tempo.hpp>
#include <MusicLib/duration.hpp>

#include <BaseLib/IO/dataSource.hpp>
#include <BaseLib/Log/userLogger.hpp>
#include <BaseLib/Result/result.hpp>
#include <BaseLib/Text/text.hpp>

#include <array>
#include <bitset>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace bw_music {
    class PercussionSetWithPitchMap;
}

namespace smf {

    /// The Music-domain consumer which builds an SmfSequence feature tree from the events
    /// fired by an SmfByteParser. The SmfByteParser decomposes the bytes into MIDI messages;
    /// this class interprets them (percussion kits, 14-bit controllers, global events,
    /// GM/GS/XG detection, metadata) and assembles the result.
    ///
    /// Shared mutable state (the global track, per-channel state, the percussion sets,
    /// and the result tree) lives here. Each track is handled by a TrackConsumer (see
    /// onTrack) which holds a reference back to this object.
    class SmfConsumer : public SmfEventConsumer {
      public:
        SmfConsumer(const babelwires::Context& context, babelwires::UserLogger& log);

        babelwires::Result onSequenceStart(std::uint16_t numTracks, std::uint16_t format,
                                           std::uint16_t division) override;

        std::unique_ptr<SmfTrackEventConsumer> onTrack(std::uint16_t trackIndex) override;

        /// Called after all tracks have been parsed to assemble the output feature tree
        /// (including the global track).
        babelwires::Result finalize();

        std::unique_ptr<babelwires::ValueTreeRoot> getResult() { return std::move(m_result); }

      private:
        SmfSequence::ConstInstance getSmfSequenceConst() const;
        SmfSequence::Instance getSmfSequence();
        MidiMetadata::Instance getMidiMetadata();

        void setGMSpec(GMSpecType::Value spec, bw_music::Duration absoluteTime);
        void setBankMSB(unsigned int channelNumber, babelwires::Byte msbValue);
        void setBankLSB(unsigned int channelNumber, babelwires::Byte lsbValue);
        void setProgram(unsigned int channelNumber, babelwires::Byte value);
        // Note: blockNumber is not the same as channel number.
        void setGsPartMode(unsigned int blockNumber, babelwires::Byte value);
        void onChangeProgram(unsigned int channelNumber);
        void addInstrumentEvent(unsigned int channelNumber, bw_music::Duration absoluteTime,
                                bw_music::TrackEvent&& event);

        /// This can fail if the tempo is 0.
        babelwires::Result readTempoEvent(int trackIndex, bw_music::Duration absoluteTime,
                                          std::uint32_t tempoValue);
        void addGlobalEvent(bw_music::Duration absoluteTime, bw_music::TrackEvent&& event);

        /// Interpret a SysEx message for GM/GS/XG detection.
        void interpretSysExForGMSpec(std::span<const std::uint8_t> data, bw_music::Duration absoluteTime);

        /// Convert raw MIDI ticks to a Duration using this file's division.
        bw_music::Duration ticksToDuration(std::uint64_t ticks) const;

        /// Assemble the output tracks from the per-track normalized data, according to format.
        babelwires::Result buildOutputTracks();

      private:
        /// Per-track event consumer. Splits a MIDI track's channel events into per-channel
        /// tracks and reports interpretation-relevant events back to the owning SmfConsumer.
        class TrackConsumer : public SmfTrackEventConsumer {
          public:
            TrackConsumer(SmfConsumer& owner, std::uint16_t trackIndex, bool hasMainMetadata);

            /// The byte parser destroys this once the track is fully parsed (or the consumer
            /// signalled Done). The destructor finalizes the track if that has not already
            /// happened (see finalizeTrack).
            ~TrackConsumer();

            babelwires::ResultT<EventHandlingResult> onNoteOn(TimeInfo timeInfo, std::uint8_t channel4,
                                                              std::uint8_t pitch7, std::uint8_t velocity7) override;
            babelwires::ResultT<EventHandlingResult> onNoteOff(TimeInfo timeInfo, std::uint8_t channel4,
                                                               std::uint8_t pitch7, std::uint8_t velocity7) override;
            babelwires::ResultT<EventHandlingResult> onPolyphonicAftertouch(TimeInfo timeInfo, std::uint8_t channel4,
                                                                            std::uint8_t pitch7,
                                                                            std::uint8_t pressure7) override;
            babelwires::ResultT<EventHandlingResult> onChannelPressure(TimeInfo timeInfo, std::uint8_t channel4,
                                                                       std::uint8_t pressure7) override;
            babelwires::ResultT<EventHandlingResult> onPitchBend(TimeInfo timeInfo, std::uint8_t channel4,
                                                                 std::uint16_t value14) override;
            babelwires::ResultT<EventHandlingResult> onControlChange(TimeInfo timeInfo, std::uint8_t channel4,
                                                                     std::uint8_t controller7,
                                                                     std::uint8_t value7) override;
            babelwires::ResultT<EventHandlingResult> onProgramChange(TimeInfo timeInfo, std::uint8_t channel4,
                                                                     std::uint8_t program7) override;
            babelwires::ResultT<EventHandlingResult> onTempoEvent(TimeInfo timeInfo,
                                                                  std::optional<std::uint8_t> channelPrefix,
                                                                  std::uint32_t tempoValue24) override;
            babelwires::ResultT<EventHandlingResult> onTimeSignature(TimeInfo timeInfo,
                                                                     std::optional<std::uint8_t> channelPrefix,
                                                                     std::uint8_t numerator,
                                                                     std::uint8_t denominatorPower,
                                                                     std::uint8_t midiClocksPerMetronomeClick,
                                                                     std::uint8_t num32ndNotesPerMidiQuarterNote) override;
            babelwires::ResultT<EventHandlingResult> onKeySignature(TimeInfo timeInfo,
                                                                    std::optional<std::uint8_t> channelPrefix,
                                                                    std::uint8_t numSharpsOrFlats,
                                                                    KeySignatureMode mode) override;
            babelwires::ResultT<EventHandlingResult> onTextEvent(TimeInfo timeInfo,
                                                                std::optional<std::uint8_t> channelPrefix,
                                                                std::span<const std::uint8_t> text) override;
            babelwires::ResultT<EventHandlingResult> onLyric(TimeInfo timeInfo,
                                                             std::optional<std::uint8_t> channelPrefix,
                                                             std::span<const std::uint8_t> lyric) override;
            babelwires::ResultT<EventHandlingResult> onCopyright(TimeInfo timeInfo,
                                                                 std::optional<std::uint8_t> channelPrefix,
                                                                 std::span<const std::uint8_t> copyright) override;
            babelwires::ResultT<EventHandlingResult> onSequenceOrTrackName(TimeInfo timeInfo,
                                                                           std::optional<std::uint8_t> channelPrefix,
                                                                           std::span<const std::uint8_t> name) override;
            babelwires::ResultT<EventHandlingResult> onSysExEvent(TimeInfo timeInfo,
                                                                  std::optional<std::uint8_t> channelPrefix,
                                                                  std::span<const std::uint8_t> data) override;
            babelwires::ResultT<EventHandlingResult> onEndOfTrack(TimeInfo timeInfo,
                                                                  std::optional<std::uint8_t> channelPrefix) override;

          private:
            /// The state of a single channel within a track, including its event track and timing information.
            /// InstrumentEvents are handled separately and not stored in this structure.
            struct ChannelContentsState {
                bw_music::TrackBuilder m_track;
                bw_music::Duration m_timeOfLastEvent = 0;
                bw_music::Duration m_trackDuration = 0;
            };

            ChannelContentsState* getChannelContentsState(unsigned int channelNumber);

            bool addNoteOn(unsigned int channelNumber, bw_music::Duration absoluteTime, bw_music::Pitch pitch,
                           bw_music::VelocityStorage velocity);
            bool addNoteOff(unsigned int channelNumber, bw_music::Duration absoluteTime, bw_music::Pitch pitch,
                            bw_music::VelocityStorage velocity);

            template <typename EVENT_TYPE, typename... ARGS>
            bool addEvent(unsigned int channelNumber, bw_music::Duration absoluteTime, ARGS&&... args) {
                return addEvent(channelNumber, absoluteTime, EVENT_TYPE{0, std::forward<ARGS>(args)...});
            }
            bool addEvent(unsigned int channelNumber, bw_music::Duration absoluteTime,
                          bw_music::TrackEvent&& event);
            void addTextEvent(std::optional<std::uint8_t> channelPrefix, bw_music::Duration absoluteTime,
                              bw_music::TrackEvent&& event);
            void recordChannelEvent(unsigned int channelNumber, bw_music::Duration absoluteTime);

            /// Record the source-track duration for every represented channel.
            void setDurationsForAllChannels(bw_music::Duration duration);

            /// Finish the per-channel tracks and report them to the owner. Called from
            /// onEndOfTrack, and from the destructor as clean-up when the track ended without
            /// an end-of-track event. Does nothing if the track has already been finalized.
            void finalizeTrack();

            /// Convert the interface's tick-based TimeInfo into an absolute Duration.
            bw_music::Duration absoluteTime(TimeInfo timeInfo) const;

          private:
            SmfConsumer& m_owner;
            std::uint16_t m_trackIndex;
            bool m_hasMainMetadata;

            bool m_finalized = false;
            bw_music::Duration m_timeOfLastEvent = 0;
            std::array<std::unique_ptr<ChannelContentsState>, 16> m_channelContentsState;
            std::unique_ptr<ChannelContentsState> m_otherContentsState;
        };

      private:
        const babelwires::Context& m_projectContext;
        babelwires::UserLogger& m_userLogger;
        std::unique_ptr<babelwires::ValueTreeRoot> m_result;

        int m_numTracks = -1;
        int m_division = -1;
        std::uint16_t m_format = 0;

        /// Global events are delivered in global time order.
        bw_music::TrackBuilder m_globalTrack;
        bool m_hasGlobalEvents = false;
        bw_music::Duration m_timeOfLastGlobalEvent = 0;
        babelwires::Rational m_notationRate = 1;
        bw_music::Duration m_metronomeInterval{1, 4};

        /// Knowledge of how pitches map to percussion instruments.
        StandardPercussionSets m_standardPercussionSets;

        /// Information about the state of each MIDI channel.
        struct ChannelState {
            std::optional<babelwires::Byte> m_pendingBankMSB;
            std::optional<babelwires::Byte> m_pendingBankLSB;
            std::optional<babelwires::Byte> m_activeBankMSB;
            std::optional<babelwires::Byte> m_activeBankLSB;
            babelwires::Byte m_program = 0;
            babelwires::Byte m_gsPartMode = 0;
            // This is non-null when the pitches in the data should be interpreted as percussion events
            // from the given kit.
            const bw_music::PercussionSetWithPitchMap* m_kitIfPercussion = nullptr;

            bw_music::TrackBuilder m_instrumentTrack;
            bw_music::Duration m_timeOfLastInstrumentEvent = 0;
            bw_music::Duration m_instrumentTrackDuration = 0;
            bool m_hasInstrumentEvents = false;
            std::optional<babelwires::ShortId> m_lastMelodicSelection;

            // Cached MSB/LSB values for the 14-bit controllers.
            struct ControllerState {
                std::optional<babelwires::Byte> m_msb;
                std::optional<babelwires::Byte> m_lsb;

                template <typename STORAGE>
                babelwires::ResultT<std::optional<STORAGE>> updateWithNewValue(babelwires::Byte value, bool isLsb);
            };

            ControllerState m_volume;
            ControllerState m_pan;
            ControllerState m_expression;
        };
        std::array<ChannelState, 16> m_channelState;

        /// An array of MIDI channel number and track.
        using ChannelTracks = std::vector<std::pair<unsigned int, bw_music::Track>>;

        struct TracksForMidiTrack {
            ChannelTracks m_channels;
            std::optional<bw_music::Track> m_other;
        };

        /// For each MIDI track, the associated channels and unscoped events.
        /// Includes empty tracks so their original positions are preserved.
        std::map<std::uint16_t, TracksForMidiTrack> m_tracksForMidiTrack;
    };

    babelwires::ResultT<std::unique_ptr<babelwires::ValueTreeRoot>>
    parseSmfSequence(babelwires::DataSource& dataSource, const babelwires::Context& context,
                     babelwires::UserLogger& userLogger);

} // namespace smf
