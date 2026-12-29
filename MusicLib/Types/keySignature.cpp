/**
 * Representations of key signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/keySignature.hpp>

#include <BaseLib/Hash/hash.hpp>

ENUM_DEFINE_ENUM_VALUE_SOURCE(bw_music::KeySignatureAccidentalsEnum, KEY_SIGNATURE_ACCIDENTALS_VALUES);
ENUM_DEFINE_ENUM_VALUE_SOURCE(bw_music::KeySignatureModeEnum, KEY_SIGNATURE_MODE_VALUES);


bw_music::KeySignatureAccidentalsEnum::KeySignatureAccidentalsEnum()
    : babelwires::EnumType(getThisIdentifier(), getStaticValueSet(), 0) {}

bw_music::KeySignatureModeEnum::KeySignatureModeEnum()
    : babelwires::EnumType(getThisIdentifier(), getStaticValueSet(), 0) {}

bw_music::KeySignatureType::KeySignatureType(const babelwires::TypeSystem& typeSystem)
    : babelwires::RecordType(getThisIdentifier(), typeSystem, 
    { 
        { BW_SHORT_ID("Accdts", "Accidentals", "4f27633f-cde6-49ec-a0bf-4cf812ee48c3"),           
            KeySignatureAccidentalsEnum::getThisIdentifier() },
        { BW_SHORT_ID("Mode", "Mode", "8b824665-a8ca-43fa-87fa-08f8d4d0b653"),
            KeySignatureModeEnum::getThisIdentifier() }
    }){}

std::size_t bw_music::KeySignature::getHash() const {
    return babelwires::hash::mixtureOf(m_accidentals, m_mode);
}
