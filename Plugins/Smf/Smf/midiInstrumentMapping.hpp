/**
 * Translation between built-in melodic instruments and MIDI addresses.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <Smf/gmSpec.hpp>

#include <BaseLib/Identifiers/identifier.hpp>

#include <cstdint>
#include <optional>

namespace smf {
    /// Raw, zero-based MIDI bank and program values.
    struct MidiInstrumentAddress {
        std::uint8_t m_bankMSB;
        std::uint8_t m_bankLSB;
        std::uint8_t m_program;

        bool operator==(const MidiInstrumentAddress&) const = default;
    };

    /// Look up an address in the selected standard. GM uses bank 0/0.
    /// NONE, invalid bytes, percussion addresses and unsupported addresses have no mapping.
    std::optional<babelwires::ShortId> getInstrumentFromMidiAddress(GMSpecType::Value spec,
                                                                    MidiInstrumentAddress address);

    /// Choose the lowest bank MSB, bank LSB, then program address if an instrument has aliases.
    /// GM's canonical address uses bank 0/0; a GM writer need only emit the program.
    std::optional<MidiInstrumentAddress> getMidiAddressForInstrument(GMSpecType::Value spec,
                                                                      babelwires::ShortId instrument);
} // namespace smf
