/**
 * An instrument selection whose MIDI address is not mapped to a known instrument.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <Smf/gmSpec.hpp>

#include <MusicLib/Types/Track/TrackEvents/selectInstrumentEvent.hpp>

#include <optional>

namespace smf {
    /// An enriched version of the SelectInstrumentEvent for cases where a MIDI instrument
    /// doesn't map to a known instrument. Most processors and target formats will ignore the
    /// extra data.
    class UnknownMidiInstrumentEvent : public bw_music::SelectInstrumentEvent {
      public:
        DOWNCASTABLE(UnknownMidiInstrumentEvent, bw_music::SelectInstrumentEvent);
        STREAM_EVENT(UnknownMidiInstrumentEvent);

        /// unknownInstrumentNumber is the zero-based index of an UnknownInstruments placeholder.
        UnknownMidiInstrumentEvent(bw_music::ModelDuration timeSinceLastEvent, unsigned int unknownInstrumentNumber,
                                   GMSpecType::Value spec, babelwires::Byte program,
                                   std::optional<babelwires::Byte> bankMSB,
                                   std::optional<babelwires::Byte> bankLSB);

        GMSpecType::Value getSpec() const { return m_spec; }
        babelwires::Byte getProgram() const { return m_program; }
        std::optional<babelwires::Byte> getBankMSB() const { return m_bankMSB; }
        std::optional<babelwires::Byte> getBankLSB() const { return m_bankLSB; }

        std::size_t getHash() const override;

      protected:
        bool doIsPayloadEqual(const bw_music::TrackEvent& other) const override;

      private:
        GMSpecType::Value m_spec;
        babelwires::Byte m_program;
        std::optional<babelwires::Byte> m_bankMSB;
        std::optional<babelwires::Byte> m_bankLSB;
    };
} // namespace smf
