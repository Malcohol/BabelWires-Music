/**
 * Representations of key signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/keySignature.hpp>

bw_music::KeySignatureType::KeySignatureType(const babelwires::TypeSystem& typeSystem)
    : babelwires::RecordType(getThisIdentifier(), typeSystem, 
    { 
        { BW_SHORT_ID("Accdts", "Accidentals", "4f27633f-cde6-49ec-a0bf-4cf812ee48c3"),           
            KeySignatureAccidentalsEnum::getThisIdentifier() },
        { BW_SHORT_ID("Mode", "Mode", "8b824665-a8ca-43fa-87fa-08f8d4d0b653"),
            KeySignatureModeEnum::getThisIdentifier() }
    }){}
