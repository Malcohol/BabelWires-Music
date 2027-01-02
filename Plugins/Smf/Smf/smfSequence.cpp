/**
 * Representation of a Standard MIDI File as a tree of Features.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <Smf/smfSequence.hpp>

#include <BabelWiresLib/Types/Array/arrayTypeConstructor.hpp>

#include <BaseLib/Identifiers/registeredIdentifier.hpp>

namespace {
    const babelwires::IdentifiersSource formatIdentifiersSource = {
        {"SMF0", "0", "82835685-a66e-417e-b076-5d706d03a989"}, {"SMF1", "1", "ce16e042-445b-423d-a493-874ed4c238b3"}};
}

smf::SmfSequence::SmfSequence(const babelwires::TypeSystem& typeSystem)
    : babelwires::RecordWithVariantsType(getThisIdentifier(), typeSystem, 
          REGISTERED_ID_VECTOR(formatIdentifiersSource),
          {{BW_SHORT_ID("Meta", "Metadata", "72bbbcee-2b53-4fb2-bfb8-4f5e495f9166"), MidiMetadata::getThisIdentifier(), {}},
           {BW_SHORT_ID("Global", "Global Events", "733a36eb-c6f4-4a1e-95aa-45190f3f3e0f"),
            bw_music::DefaultTrackType::getThisIdentifier(),
            {}},
           {BW_SHORT_ID("InstSt", "Instruments", "f0a816c0-4592-46af-bdc4-5138a20758ea"),
            RecordOfMidiTracks::getThisIdentifier(),
            {}},
           {BW_SHORT_ID("Trcks0", "Tracks", "9ec1a1af-82dc-4085-9f97-f5dbbfb9f837"),
            RecordOfMidiTracksAndOther::getThisIdentifier(),
            {"SMF0"}},
           {BW_SHORT_ID("Trcks1", "Tracks", "38ae4e20-1468-4dce-890b-981454e6dbe0"),
            babelwires::ArrayTypeConstructor::makeTypeExp(RecordOfMidiTracksAndOther::getThisIdentifier(), 1, 64),
            {"SMF1"}}}) {}