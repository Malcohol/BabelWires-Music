/**
 * Some definitions for use across the plugin.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/Types/Track/trackType.hpp>
#include <MusicLib/Types/keySignature.hpp>

#include <array>

namespace smf {
    using TypeOfTracks = bw_music::DefaultTrackType;

    /// MIDI accidental counts from -7 (flats) through +7 (sharps).
    inline constexpr std::array c_keySignatureAccidentals = {
        bw_music::KeySignatureAccidentalsEnum::Value::Flat7, bw_music::KeySignatureAccidentalsEnum::Value::Flat6,
        bw_music::KeySignatureAccidentalsEnum::Value::Flat5, bw_music::KeySignatureAccidentalsEnum::Value::Flat4,
        bw_music::KeySignatureAccidentalsEnum::Value::Flat3, bw_music::KeySignatureAccidentalsEnum::Value::Flat2,
        bw_music::KeySignatureAccidentalsEnum::Value::Flat1, bw_music::KeySignatureAccidentalsEnum::Value::Naturl,
        bw_music::KeySignatureAccidentalsEnum::Value::Sharp1, bw_music::KeySignatureAccidentalsEnum::Value::Sharp2,
        bw_music::KeySignatureAccidentalsEnum::Value::Sharp3, bw_music::KeySignatureAccidentalsEnum::Value::Sharp4,
        bw_music::KeySignatureAccidentalsEnum::Value::Sharp5, bw_music::KeySignatureAccidentalsEnum::Value::Sharp6,
        bw_music::KeySignatureAccidentalsEnum::Value::Sharp7};

    /// Keep these in sync with the KeySignatureAccidentalsEnum values.
    static_assert(c_keySignatureAccidentals.size() == static_cast<std::size_t>(bw_music::KeySignatureAccidentalsEnum::Value::NUM_VALUES));

    constexpr babelwires::Byte c_bankSelectMsbController = 0x00;
    constexpr babelwires::Byte c_bankSelectLsbController = 0x20;
    constexpr babelwires::Byte c_volumeMsbController = 0x07;
    constexpr babelwires::Byte c_volumeLsbController = 0x27;
    constexpr babelwires::Byte c_panMsbController = 0x0A;
    constexpr babelwires::Byte c_panLsbController = 0x2A;
    constexpr babelwires::Byte c_expressionMsbController = 0x0B;
    constexpr babelwires::Byte c_expressionLsbController = 0x2B;
    constexpr babelwires::Byte c_sustainController = 0x40;
}
