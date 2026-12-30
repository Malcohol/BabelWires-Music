/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/timeSignatureType.hpp>

#include <BaseLib/Serialization/deserializer.hpp>
#include <BaseLib/Serialization/serializer.hpp>

bw_music::TimeSignatureValue::TimeSignatureValue(TimeSignature value)
    : m_value(value) {}

bw_music::TimeSignature bw_music::TimeSignatureValue::get() const {
    return m_value;
}

void bw_music::TimeSignatureValue::set(TimeSignature value) {
    m_value = value;
}

void bw_music::TimeSignatureValue::serializeContents(babelwires::Serializer& serializer) const {
    serializer.serializeValue("value", m_value);
}

babelwires::Result bw_music::TimeSignatureValue::deserializeContents(babelwires::Deserializer& deserializer) {
    return deserializer.deserializeValue("value", m_value);
}

void bw_music::TimeSignatureValue::visitIdentifiers(babelwires::IdentifierVisitor& visitor) {
    assert(false && "canContainIdentifiers should have returned false");
}

void bw_music::TimeSignatureValue::visitFilePaths(babelwires::FilePathVisitor& visitor) {
    assert(false && "canContainFilePaths should have returned false");
}

bool bw_music::TimeSignatureValue::canContainIdentifiers() const {
    return false;
}

bool bw_music::TimeSignatureValue::canContainFilePaths() const {
    return false;
}

std::size_t bw_music::TimeSignatureValue::getHash() const {
    return babelwires::hash::mixtureOf(0x7315, m_value.getHash());
}

bool bw_music::TimeSignatureValue::operator==(const babelwires::Value& other) const {
    const auto* otherValue = other.tryAs<TimeSignatureValue>();
    return otherValue && m_value == otherValue->m_value;
}

std::string bw_music::TimeSignatureValue::toString() const {
    return m_value.serializeToString();
}

bw_music::TimeSignatureType::TimeSignatureType()
    : babelwires::Type(getThisIdentifier()) {}

babelwires::NewValueHolder bw_music::TimeSignatureType::createValue(const babelwires::TypeSystem& typeSystem) const {
    return babelwires::ValueHolder::makeValue<TimeSignatureValue>();
}

bool bw_music::TimeSignatureType::visitValue(const babelwires::TypeSystem& typeSystem, const babelwires::Value& value,
                                             ChildValueVisitor& visitor) const {
    return value.tryAs<TimeSignatureValue>();
}

std::string bw_music::TimeSignatureType::getFlavour() const {
    return TimeSignatureValue::s_serializationTypeName;
}

std::optional<babelwires::SubtypeOrder>
bw_music::TimeSignatureType::compareSubtypeHelper(const babelwires::TypeSystem& typeSystem,
                                                  const babelwires::Type& other) const {
    if (!other.tryAs<TimeSignatureType>()) {
        return {};
    }
    return babelwires::SubtypeOrder::IsEquivalent;
}

std::string bw_music::TimeSignatureType::valueToString(const babelwires::TypeSystem& typeSystem,
                                                       const babelwires::ValueHolder& value) const {
    return value->as<TimeSignatureValue>().toString();
}
