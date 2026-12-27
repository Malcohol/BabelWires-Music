/**
 * Translation between built-in melodic instruments and MIDI addresses.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <Smf/midiInstrumentMapping.hpp>

#include <MusicLib/Instruments/builtInInstruments.hpp>

#include <algorithm>
#include <span>
#include <tuple>

namespace {
    using Instrument = bw_music::BuiltInInstruments::Value;

    struct Mapping {
        smf::MidiInstrumentAddress m_address;
        Instrument m_instrument;
    };

    // Entries are sorted by bank MSB, bank LSB, then program.
#include <Smf/midiInstrumentCatalog.inc>

    std::span<const Mapping> getCatalog(smf::GMSpecType::Value spec) {
        switch (spec) {
        case smf::GMSpecType::Value::GM:
            return c_gm;
        case smf::GMSpecType::Value::GM2:
            return c_gm2;
        case smf::GMSpecType::Value::GS:
            return c_gs;
        case smf::GMSpecType::Value::XG:
            return c_xg;
        default:
            return {};
        }
    }

    auto addressKey(smf::MidiInstrumentAddress address) {
        return std::tuple(address.m_bankMSB, address.m_bankLSB, address.m_program);
    }

    const babelwires::EnumType::ValueSet& instrumentIdentifiers() {
        static const auto& values = bw_music::BuiltInInstruments::getStaticValueSet();
        return values;
    }
} // namespace

std::optional<babelwires::ShortId> smf::getInstrumentFromMidiAddress(GMSpecType::Value spec,
                                                                     MidiInstrumentAddress address) {
    const auto catalog = getCatalog(spec);
    const auto it = std::lower_bound(catalog.begin(), catalog.end(), addressKey(address),
                                     [](const Mapping& mapping, const auto& key) {
                                         return addressKey(mapping.m_address) < key;
                                     });
    if (it == catalog.end() || it->m_address != address) {
        return std::nullopt;
    }
    return instrumentIdentifiers()[static_cast<std::size_t>(it->m_instrument)];
}

std::optional<smf::MidiInstrumentAddress> smf::getMidiAddressForInstrument(GMSpecType::Value spec,
                                                                           babelwires::ShortId instrument) {
    const auto catalog = getCatalog(spec);
    if (catalog.empty()) {
        return std::nullopt;
    }
    const auto& values = instrumentIdentifiers();
    for (const Mapping& mapping : catalog) {
        if (values[static_cast<std::size_t>(mapping.m_instrument)] == instrument) {
            return mapping.m_address;
        }
    }
    return std::nullopt;
}
