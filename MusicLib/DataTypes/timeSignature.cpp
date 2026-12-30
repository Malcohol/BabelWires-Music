/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include "MusicLib/DataTypes/timeSignature.hpp"

#include <BaseLib/Hash/hash.hpp>
#include <BaseLib/Result/error.hpp>

#include <algorithm>
#include <array>
#include <charconv>
#include <cctype>

namespace {
    using DenominatorStrings = std::array<std::string, bw_music::TimeSignature::c_maxDenominatorPower + 1>;

    const DenominatorStrings& denominatorStrings() {
        static const auto denominators = [] {
            DenominatorStrings result;
            result[0] = "1";
            for (std::size_t i = 1; i < result.size(); ++i) {
                result[i] = result[i - 1];
                int carry = 0;
                for (auto it = result[i].rbegin(); it != result[i].rend(); ++it) {
                    const int digit = (*it - '0') * 2 + carry;
                    *it = static_cast<char>('0' + digit % 10);
                    carry = digit / 10;
                }
                if (carry) {
                    result[i].insert(result[i].begin(), '1');
                }
            }
            return result;
        }();
        return denominators;
    }

    std::string_view trim(std::string_view str) {
        while (!str.empty() && std::isspace(static_cast<unsigned char>(str.front()))) {
            str.remove_prefix(1);
        }
        while (!str.empty() && std::isspace(static_cast<unsigned char>(str.back()))) {
            str.remove_suffix(1);
        }
        return str;
    }
} // namespace

std::size_t bw_music::TimeSignature::getHash() const {
    return babelwires::hash::mixtureOf(m_numerator, m_denominatorPower);
}

std::string bw_music::TimeSignature::serializeToString() const {
    return std::to_string(m_numerator) + "/" + denominatorStrings()[m_denominatorPower];
}

babelwires::ResultT<bw_music::TimeSignature> bw_music::TimeSignature::deserializeFromString(std::string_view str) {
    const std::size_t slash = str.find('/');
    if (slash == std::string_view::npos || str.find('/', slash + 1) != std::string_view::npos) {
        return babelwires::Error() << "A time signature must have a numerator and denominator separated by '/'";
    }

    const std::string_view numeratorString = trim(str.substr(0, slash));
    std::string_view denominatorString = trim(str.substr(slash + 1));
    unsigned int numerator = 0;
    const auto [end, error] = std::from_chars(numeratorString.data(),
                                              numeratorString.data() + numeratorString.size(), numerator);
    if (error != std::errc() || end != numeratorString.data() + numeratorString.size() || numerator == 0 ||
        numerator > 255) {
        return babelwires::Error() << "A time signature numerator must be an integer from 1 to 255";
    }
    while (denominatorString.size() > 1 && denominatorString.front() == '0') {
        denominatorString.remove_prefix(1);
    }
    const auto& denominators = denominatorStrings();
    const auto it = std::find(denominators.begin(), denominators.end(), denominatorString);
    if (it == denominators.end()) {
        return babelwires::Error() << "A time signature denominator must be a power of two from 1 to 2^"
                                   << c_maxDenominatorPower;
    }
    return TimeSignature(static_cast<std::uint8_t>(numerator),
                         static_cast<std::uint8_t>(std::distance(denominators.begin(), it)));
}
