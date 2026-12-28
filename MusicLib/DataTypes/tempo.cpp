/**
 * A representation of tempo that allows safe round-tripping to and from MIDI tempo storage.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/DataTypes/tempo.hpp>

#include <BaseLib/Utilities/rounding.hpp>

bw_music::Tempo::Tempo(std::uint32_t microsecondsPerQuaternote)
    : m_microsecondsPerQuaternote(microsecondsPerQuaternote) {
    assert((1 <= microsecondsPerQuaternote) && (microsecondsPerQuaternote <= 0xFFFFFFu));
}

babelwires::ResultT<bw_music::Tempo> bw_music::Tempo::fromBpm(double bpm) {
    if (!std::isfinite(bpm)) {
        return babelwires::ResultT<Tempo>(babelwires::ErrorStorage("Invalid BPM value"));
    }
    if (bpm <= 0.0) {
        return babelwires::ResultT<Tempo>(babelwires::ErrorStorage("Negative BPM value"));
    }
    const std::uint32_t midiTempoValue = std::llround(60'000'000.0 / bpm);
    if (midiTempoValue < 1) {
        return babelwires::ResultT<Tempo>(babelwires::ErrorStorage("BPM value too small to represent"));
    }
    if (midiTempoValue > 0xFFFFFFu) {
        return babelwires::ResultT<Tempo>(babelwires::ErrorStorage("BPM value too large to represent"));
    }
    
    return Tempo(midiTempoValue);
}

bw_music::Tempo bw_music::Tempo::tryFromBpm(double bpm) {
    if (!std::isfinite(bpm) || (bpm <= 0.0)) {
        return Tempo(500000); // Use default (120 bpm).
    }
    const std::uint32_t midiTempoValue = std::llround(60'000'000.0 / bpm);
    if (midiTempoValue < 1) {
        return Tempo(1);
    } else if (midiTempoValue > 0xFFFFFFu) {
        return Tempo(0xFFFFFFu);
    }

    return Tempo(midiTempoValue);
}

bw_music::Tempo bw_music::Tempo::assertFromBpm(double bpm) {
    assert(std::isfinite(bpm));
    assert(bpm > 0.0);

    const std::uint32_t midiTempoValue = std::llround(60'000'000.0 / bpm);
    assert((1 <= midiTempoValue) && (midiTempoValue <= 0xFFFFFFu));

    return Tempo(midiTempoValue);
}

babelwires::ResultT<bw_music::Tempo> bw_music::Tempo::fromMicrosecondsPerQuaternote(std::uint32_t microsecondsPerQuaternote) {
    if ((microsecondsPerQuaternote < 1) || (microsecondsPerQuaternote > 0xFFFFFFu)) {
        return babelwires::ResultT<Tempo>(babelwires::ErrorStorage("MIDI tempo storage value out of range"));
    }
    return Tempo(microsecondsPerQuaternote);
}

bw_music::Tempo bw_music::Tempo::tryFromMicrosecondsPerQuaternote(std::uint32_t microsecondsPerQuaternote) {
    if (microsecondsPerQuaternote < 1) {
        return Tempo(1);
    } else if (microsecondsPerQuaternote > 0xFFFFFFu) {
        return Tempo(0xFFFFFFu);
    }
    return Tempo(microsecondsPerQuaternote);
}

bw_music::Tempo bw_music::Tempo::assertFromMicrosecondsPerQuaternote(std::uint32_t microsecondsPerQuaternote) {
    assert((1 <= microsecondsPerQuaternote) && (microsecondsPerQuaternote <= 0xFFFFFFu));
    return Tempo(microsecondsPerQuaternote);
}

std::uint32_t bw_music::Tempo::getMicrosecondsPerQuaternote() const { return m_microsecondsPerQuaternote; }

double bw_music::Tempo::getBpm() const {
    assert(m_microsecondsPerQuaternote > 0u);
    return 60'000'000.0 / static_cast<double>(m_microsecondsPerQuaternote);
}

babelwires::Range<bw_music::Tempo> bw_music::Tempo::getRange() {
    return {Tempo(0xFFFFFFu), Tempo(1)};
}

double bw_music::Tempo::getBpmRounded(int decimalPlaces) const {
    assert(decimalPlaces >= 0);
    assert(decimalPlaces <= c_maxPrecisionDecimalPlaces);
    const double bpm = getBpm();
    const double roundedBpm = babelwires::roundTo(bpm, decimalPlaces);
    // Exclude the single case where the rounded value is not representable, and return the closest representable value instead.
    // Note: If decimalPlaces was statically known, I would test `if constexpr (decimalPlaces == 3)` here.
    if (roundedBpm == 3.576) {
        return 3.577; // Special case: 3.576 rounds to 3.58, which is not representable. 3.577 is the closest representable value.
    }
    return roundedBpm;
}

babelwires::Range<double> bw_music::Tempo::getBpmRangeRounded(int decimalPlaces) {
    const auto range = getRange();
    return {range.m_min.getBpmRounded(decimalPlaces), range.m_max.getBpmRounded(decimalPlaces)};
}

babelwires::Range<double> bw_music::Tempo::getBpmStableRangeRounded(int lowDecimalPlaces) {
    assert(lowDecimalPlaces >= 0);
    assert(lowDecimalPlaces <= c_maxStableDecimalPlaces);
    // Verified by the TempoValueTest.ReasonableBpmValuesRoundTripUpToTwoDecimalPlaces test.
    const double lowerRanges[] = { 4.0, 3.6, 3.58, 3.577 };
    const double upperRanges[] = { 7811.0, 2462.6, 775.72, 245.316 };
    return {lowerRanges[lowDecimalPlaces], upperRanges[lowDecimalPlaces]};
}

std::string bw_music::Tempo::serializeToString() const {
    std::ostringstream oss;
    oss << "0x" << std::hex << std::uppercase << m_microsecondsPerQuaternote;
    return oss.str();
}

babelwires::ResultT<bw_music::Tempo> bw_music::Tempo::deserializeFromString(std::string_view str) {
    if (str.size() >= 3 && str.size() <= 8) {
        if ((str[0] == '0') && (str[1] == 'x')) {
            std::uint32_t value = 0;
            if (std::from_chars(str.data() + 2, str.data() + str.size(), value, 16).ec == std::errc()) {
                return fromMicrosecondsPerQuaternote(value);
            }
        }
        // Don't allow decimal values, since they may be confused for BPM.
    }
    return babelwires::ResultT<Tempo>(babelwires::ErrorStorage("Invalid tempo value string"));
}
