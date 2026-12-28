/**
 * Representation of a Standard MIDI File as a tree of Features.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <Smf/midiMetadata.hpp>

#include <Smf/smfFormat.hpp>

#include <MusicLib/Types/Tempo/tempoType.hpp>

#include <BabelWiresLib/TypeSystem/typeSystem.hpp>
#include <BabelWiresLib/Types/Text/textType.hpp>
#include <BabelWiresLib/Types/Text/textTypeConstructor.hpp>

#include <BaseLib/Identifiers/registeredIdentifier.hpp>

namespace {
    // The maximum variable length quantity
    constexpr std::size_t c_maxTextFieldLength = 0x0FFFFFFF;
}

smf::MidiMetadata::MidiMetadata(const babelwires::TypeSystem& typeSystem)
    : babelwires::RecordType(
          getThisIdentifier(), typeSystem,
          {{BW_SHORT_ID("Spec", "MIDI Spec", "15a9fa85-f2c6-4e68-8691-fefd64ca1233"), GMSpecType::getThisIdentifier()},
           {BW_SHORT_ID("ITempo", "Initial Tempo", "3ef804e9-e34a-4a25-b6bf-ce7597d9d90b"), bw_music::TempoType::getThisIdentifier(),
            babelwires::RecordType::Optionality::optionalDefaultActive},
           {BW_SHORT_ID("Name", "Name", "c2e4910f-d006-4a93-97a7-ae5973157ec8"),
            babelwires::TextTypeConstructor::makeTypeExp(c_maxTextFieldLength),
            babelwires::RecordType::Optionality::optionalDefaultInactive},
           {BW_SHORT_ID("CopyR", "Copyright", "a59dc914-d060-4f03-be83-5804fc4d6b6a"),
            babelwires::TextTypeConstructor::makeTypeExp(c_maxTextFieldLength),
            babelwires::RecordType::Optionality::optionalDefaultInactive}}) {}
