/**
 * Built-in melodic instruments and standard collections.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <MusicLib/Instruments/builtInInstrumentList.hpp>

#include <BabelWiresLib/TypeSystem/registeredType.hpp>
#include <BabelWiresLib/Types/Enum/enumType.hpp>

namespace bw_music {
    /// Built-in melodic instruments and unknown placeholders; externally defined instruments are also supported.
    class MUSICLIB_API BuiltInInstruments : public babelwires::EnumType {
      public:
        DOWNCASTABLE(BuiltInInstruments, babelwires::EnumType);
        REGISTERED_TYPE("BuiltInInstr", "Built-in Instruments", "697871c7-e61d-41b0-8f5f-c3d410c269dd", 1);

        BuiltInInstruments();

#define BW_INSTRUMENT_CPP_VALUE(ID, NAME, UUID, STANDARDS) ID,
#define BW_INSTRUMENT_CPP_ALIAS(ID, NAME, STANDARDS)
        enum class Value {
            BW_BUILT_IN_INSTRUMENTS(BW_INSTRUMENT_CPP_VALUE, BW_INSTRUMENT_CPP_ALIAS) NUM_VALUES,
            NotAValue = NUM_VALUES
        };
#undef BW_INSTRUMENT_CPP_ALIAS
#undef BW_INSTRUMENT_CPP_VALUE

        static const babelwires::IdentifiersSource s_enumValueInitializers;
        static const ValueSet& getStaticValueSet() { return REGISTERED_ID_VECTOR(s_enumValueInitializers); }
        static babelwires::ShortId getIdentifierFromValue(Value value) {
            return getStaticValueSet()[static_cast<unsigned int>(value)];
        }
        Value getValueFromIdentifier(babelwires::ShortId id) const {
            return static_cast<Value>(getIndexFromIdentifier(id));
        }
        static constexpr bool s_hasCppEnum = true;
    };

    /// An EnumType representing the set of GM (General MIDI 1.0) instruments
    class MUSICLIB_API GmInstruments : public babelwires::EnumType {
      public:
        DOWNCASTABLE(GmInstruments, babelwires::EnumType);
        REGISTERED_TYPE("GmInstr", "GM Instruments", "2800f704-2c70-466a-a0d2-68098cf701b1", 1);

        explicit GmInstruments(const BuiltInInstruments& builtInInstruments);
    };

    /// An EnumType representing the set of GM2 (General MIDI 2.0) instruments
    class MUSICLIB_API Gm2Instruments : public babelwires::EnumType {
      public:
        DOWNCASTABLE(Gm2Instruments, babelwires::EnumType);
        REGISTERED_TYPE("Gm2Instr", "GM2 Instruments", "8e76aad5-1b5d-4abc-9b60-97fb6567436a", 1);

        explicit Gm2Instruments(const BuiltInInstruments& builtInInstruments);
    };

    /// An EnumType representing the set of GS instruments
    class MUSICLIB_API GsInstruments : public babelwires::EnumType {
      public:
        DOWNCASTABLE(GsInstruments, babelwires::EnumType);
        REGISTERED_TYPE("GsInstr", "GS Instruments", "6903ecc4-1387-41d1-99c1-dadb05463413", 1);

        explicit GsInstruments(const BuiltInInstruments& builtInInstruments);
    };

    /// An EnumType representing the set of XG instruments
    class MUSICLIB_API XgInstruments : public babelwires::EnumType {
      public:
        DOWNCASTABLE(XgInstruments, babelwires::EnumType);
        REGISTERED_TYPE("XgInstr", "XG Instruments", "0c4c2fba-e5f5-4848-ae8c-f83f71147a52", 1);

        explicit XgInstruments(const BuiltInInstruments& builtInInstruments);
    };

    /// An EnumType holding a collection of Unknown-instrument placeholders
    /// Note: Plugins providing Source and Target formats can define their own enums of instruments,
    /// so it is not intended that these placeholders get used when source instruments can be
    /// explicitly identified. Instead, they are provided as a standardized way that a plugin can
    /// represent instruments when the format or source file does not have explicit instrument
    /// information. The unknown but distinct instruments are therefore available to be mapped to
    /// known instruments by the user.
    class MUSICLIB_API UnknownInstruments : public babelwires::EnumType {
      public:
        DOWNCASTABLE(UnknownInstruments, babelwires::EnumType);
        REGISTERED_TYPE("UnknownInstr", "Unknown Instruments", "23ffbaf8-32af-485d-a5e1-4f0e78f97fdf", 1);

        explicit UnknownInstruments(const BuiltInInstruments& builtInInstruments);

        /// The number of unknown-instrument placeholders available.
        static constexpr unsigned int c_numUnknownInstruments = 16;

        /// Get the placeholder at a zero-based index from 0 to 15.
        static babelwires::ShortId getUnknownInstrument(unsigned int index);
    };

} // namespace bw_music
