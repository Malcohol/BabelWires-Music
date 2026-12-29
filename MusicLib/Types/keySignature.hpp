/**
 * Representations of key signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <BabelWiresLib/Instance/instance.hpp>
#include <BabelWiresLib/TypeSystem/registeredType.hpp>
#include <BabelWiresLib/Types/Enum/enumWithCppEnum.hpp>
#include <BabelWiresLib/Types/Record/recordType.hpp>

#define KEY_SIGNATURE_ACCIDENTALS_VALUES(X)                                                                                          \
    X(Naturl, "Natural", "1ae97ae9-502a-4e6a-9d2b-1aa188034ab2")                                                       \
    X(Sharp1, "1\u266f", "9b787fe4-9d09-46d6-b39f-974b35fa2fff")                                                       \
    X(Sharp2, "2\u266f", "33ed4615-b130-4316-b65d-ce9a1dcc2515")                                                       \
    X(Sharp3, "3\u266f", "039b7b3a-068b-4b96-a515-d34d4db4d0a2")                                                       \
    X(Sharp4, "4\u266f", "b1c0dc26-3810-4bf2-bbac-7329f5886e18")                                                       \
    X(Sharp5, "5\u266f", "fa40e52c-2f4a-47e6-953e-2def54b9f5ad")                                                       \
    X(Sharp6, "6\u266f", "feafbae3-e85f-47ba-8eec-bed01a4c25ce")                                                       \
    X(Sharp7, "7\u266f", "4d602b64-6e8e-403c-9690-bd699606229d")                                                       \
    X(Flat1, "1\u266d", "7ea76189-f11f-47a1-a445-58f2563e3f41")                                                        \
    X(Flat2, "2\u266d", "aa044913-054a-48d7-9189-ff0add601c99")                                                        \
    X(Flat3, "3\u266d", "b5c3b4b4-b256-41d2-9ba8-6ebb0a65eea4")                                                        \
    X(Flat4, "4\u266d", "95263c96-22ad-4dfa-ab01-a00492e28eb6")                                                        \
    X(Flat5, "5\u266d", "f6c44522-fab8-4569-be38-53450398a1bb")                                                        \
    X(Flat6, "6\u266d", "8891afb5-c882-46bb-9c50-2416665f93f9")                                                        \
    X(Flat7, "7\u266d", "f1d4fa2f-b416-4bff-8c3f-ea5edc1b560a")

#define KEY_SIGNATURE_MODE_VALUES(X)                                                                                          \
    X(Major, "Major", "e0a428b8-c633-4e5f-9690-2c7c78017509")                                                       \
    X(Minor, "Minor", "f5e5db12-a122-4865-8773-c4bc61fab673")

namespace bw_music {

    /// Type representing the accidentals in a key signature.
    class MUSICLIB_API KeySignatureAccidentalsEnum : public babelwires::EnumType {
      public:
        DOWNCASTABLE(KeySignatureAccidentalsEnum, babelwires::EnumType);
        REGISTERED_TYPE("Accidentals", "Accidentals", "87ac9368-3469-4ae9-8bd7-791334024963", 1);
        KeySignatureAccidentalsEnum();

        ENUM_DEFINE_CPP_ENUM(KEY_SIGNATURE_ACCIDENTALS_VALUES);
    };

    /// Type representing the mode in a key signature.
    class MUSICLIB_API KeySignatureModeEnum : public babelwires::EnumType {
      public:
        DOWNCASTABLE(KeySignatureModeEnum, babelwires::EnumType);
        REGISTERED_TYPE("Mode", "Mode", "8b824665-a8ca-43fa-87fa-08f8d4d0b653", 1);
        KeySignatureModeEnum();

        ENUM_DEFINE_CPP_ENUM(KEY_SIGNATURE_MODE_VALUES);
    };

    /// Data type representing a key signature.
    class KeySignature {
      public:
        KeySignatureAccidentalsEnum::Value m_accidentals = KeySignatureAccidentalsEnum::Value::Naturl;
        KeySignatureModeEnum::Value m_mode = KeySignatureModeEnum::Value::Major;

        bool operator==(KeySignature other) const { return (m_accidentals == other.m_accidentals) && (m_mode == other.m_mode); }
        bool operator!=(KeySignature other) const { return (m_accidentals != other.m_accidentals) || (m_mode != other.m_mode); }

        std::size_t getHash() const;
    };

    /// Type representing a key signature.
    class MUSICLIB_API KeySignatureType : public babelwires::RecordType {
      public:
        DOWNCASTABLE(KeySignatureType, babelwires::RecordType);
        REGISTERED_TYPE("KeySignature", "Key Signature", "d4f5e6a7-b8c9-4d0e-9f1a-2b3c4d5e6f7a", 1);
        KeySignatureType(const babelwires::TypeSystem& typeSystem);

        DECLARE_INSTANCE_BEGIN(KeySignatureType)
        DECLARE_INSTANCE_FIELD(Accdts, KeySignatureAccidentalsEnum)
        DECLARE_INSTANCE_FIELD(Mode, KeySignatureModeEnum)
        DECLARE_INSTANCE_END()
    };

} // namespace bw_music
