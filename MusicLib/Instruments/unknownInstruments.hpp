/**
 * Identifiers for unknown melodic instruments.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <BabelWiresLib/Types/Enum/enumWithCppEnum.hpp>
#include <BabelWiresLib/TypeSystem/registeredType.hpp>

#define UNKNOWN_INSTRUMENTS(X)                                                                                         \
    X(Unk01, "Unknown instrument 1", "f51dc0e6-f5d2-4768-8086-b72a6b6a7e73")                                        \
    X(Unk02, "Unknown instrument 2", "dd813f47-35fe-47ef-945b-af2af6aee841")                                        \
    X(Unk03, "Unknown instrument 3", "cc011bbe-2547-4068-839d-6df8bf2581f8")                                        \
    X(Unk04, "Unknown instrument 4", "26dce063-0741-4227-b7b7-e5ea5a0e4c2d")                                        \
    X(Unk05, "Unknown instrument 5", "9c60ce8d-b8ba-46fd-95e3-5f8b99689b5b")                                        \
    X(Unk06, "Unknown instrument 6", "929ca0b6-6ff5-45a5-aa13-742987995684")                                        \
    X(Unk07, "Unknown instrument 7", "733ce79d-b1b9-4629-a031-980695709959")                                        \
    X(Unk08, "Unknown instrument 8", "a391ebad-52b4-4576-9211-9cac5881a833")                                        \
    X(Unk09, "Unknown instrument 9", "afd0dce6-0323-49ad-b70c-672694b9eef0")                                        \
    X(Unk10, "Unknown instrument 10", "c40af92d-e021-4bea-a2f6-38b6b47ab5ab")                                       \
    X(Unk11, "Unknown instrument 11", "a1b6391d-e140-4e8b-9823-7a36b27736d5")                                       \
    X(Unk12, "Unknown instrument 12", "6dbe3855-9d8f-452d-ae71-3aab24d055a9")                                       \
    X(Unk13, "Unknown instrument 13", "e91e28a6-4864-4783-8090-2e2f5570a3f6")                                       \
    X(Unk14, "Unknown instrument 14", "eecd1e34-1202-46ea-83ea-bcd22f542d9d")                                       \
    X(Unk15, "Unknown instrument 15", "0c7560cd-ae84-405b-b3eb-112a3b05c353")                                       \
    X(Unk16, "Unknown instrument 16", "cf9aea5c-a392-4d60-9a2c-222e14c68a30")

namespace bw_music {
    /// A collection of unknown instruments.
    class MUSICLIB_API UnknownInstruments : public babelwires::EnumType {
      public:
        DOWNCASTABLE(UnknownInstruments, babelwires::EnumType);
        REGISTERED_TYPE("UnknownInstr", "Unknown Instruments", "23ffbaf8-32af-485d-a5e1-4f0e78f97fdf", 1);

        UnknownInstruments();

        ENUM_DEFINE_CPP_ENUM(UNKNOWN_INSTRUMENTS);
    };
} // namespace bw_music
