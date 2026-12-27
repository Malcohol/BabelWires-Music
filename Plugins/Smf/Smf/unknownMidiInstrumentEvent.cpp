/**
 * An instrument selection whose MIDI address is not mapped to a known instrument.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <Smf/unknownMidiInstrumentEvent.hpp>

#include <MusicLib/Instruments/builtInInstruments.hpp>

#include <BaseLib/Hash/hash.hpp>

smf::UnknownMidiInstrumentEvent::UnknownMidiInstrumentEvent(bw_music::ModelDuration timeSinceLastEvent,
                                                           unsigned int unknownInstrumentNumber,
                                                           GMSpecType::Value spec, babelwires::Byte program,
                                                           std::optional<babelwires::Byte> bankMSB,
                                                           std::optional<babelwires::Byte> bankLSB)
    : SelectInstrumentEvent(timeSinceLastEvent, bw_music::UnknownInstruments::getUnknownInstrument(unknownInstrumentNumber))
    , m_spec(spec)
    , m_program(program)
    , m_bankMSB(bankMSB)
    , m_bankLSB(bankLSB) {}

std::size_t smf::UnknownMidiInstrumentEvent::getHash() const {
    return babelwires::hash::mixtureOf(SelectInstrumentEvent::getHash(), m_spec, m_program, m_bankMSB, m_bankLSB);
}

bool smf::UnknownMidiInstrumentEvent::doIsPayloadEqual(const bw_music::TrackEvent& other) const {
    const auto& selection = static_cast<const UnknownMidiInstrumentEvent&>(other);
    return SelectInstrumentEvent::doIsPayloadEqual(other) && m_spec == selection.m_spec &&
        m_program == selection.m_program && m_bankMSB == selection.m_bankMSB && m_bankLSB == selection.m_bankLSB;
}
