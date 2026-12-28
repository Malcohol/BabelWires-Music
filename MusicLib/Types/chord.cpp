/**
 * Defines a data type for chords.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLib/Types/chord.hpp>

#include <BaseLib/Identifiers/identifierRegistry.hpp>

ENUM_DEFINE_ENUM_VALUE_SOURCE(bw_music::ChordTypeEnum, CHORD_TYPE_VALUES);

bw_music::ChordTypeEnum::ChordTypeEnum()
    : EnumType(getThisIdentifier(), getStaticValueSet(), 0) {}

bw_music::NoChordEnum::NoChordEnum()
    : EnumType(getThisIdentifier(), {getNoChordValue()}, 0) {}

babelwires::ShortId bw_music::NoChordEnum::getNoChordValue() {
    return BW_SHORT_ID("NoChrd","No Chord", "026e8e78-bb05-4386-8a67-2034890acd6e");
}
