/**
 * Representations of time signature in BabelWires-Music.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <MusicLib/DataTypes/timeSignature.hpp>

#include <BabelWiresLib/TypeSystem/editableValue.hpp>
#include <BabelWiresLib/TypeSystem/registeredType.hpp>
#include <BabelWiresLib/TypeSystem/type.hpp>

namespace bw_music {

    /// An editable value that preserves the written time signature.
    class MUSICLIB_API TimeSignatureValue : public babelwires::AlwaysEditableValue {
      public:
        DOWNCASTABLE(TimeSignatureValue, babelwires::AlwaysEditableValue);
        CLONEABLE(TimeSignatureValue);
        SERIALIZABLE(TimeSignatureValue, "timeSignature", babelwires::EditableValue, 1);

        TimeSignatureValue() = default;
        TimeSignatureValue(TimeSignature value);

        TimeSignature get() const;
        void set(TimeSignature value);

        void serializeContents(babelwires::Serializer& serializer) const override;
        babelwires::Result deserializeContents(babelwires::Deserializer& deserializer) override;
        void visitIdentifiers(babelwires::IdentifierVisitor& visitor) override;
        void visitFilePaths(babelwires::FilePathVisitor& visitor) override;
        bool canContainIdentifiers() const override;
        bool canContainFilePaths() const override;
        std::size_t getHash() const override;
        bool operator==(const babelwires::Value& other) const override;
        std::string toString() const override;

      private:
        TimeSignature m_value;
    };

    /// The type of time signatures, defaulting to 4/4.
    class MUSICLIB_API TimeSignatureType : public babelwires::Type {
      public:
        DOWNCASTABLE(TimeSignatureType, babelwires::Type);
        REGISTERED_TYPE("TimeSignature", "Time Signature", "3250489e-88e8-446e-beb8-7c38fb7f4c82", 2);
        TimeSignatureType();

        babelwires::NewValueHolder createValue(const babelwires::TypeSystem& typeSystem) const override;
        bool visitValue(const babelwires::TypeSystem& typeSystem, const babelwires::Value& value,
                        ChildValueVisitor& visitor) const override;
        std::string getFlavour() const override;
        std::optional<babelwires::SubtypeOrder> compareSubtypeHelper(const babelwires::TypeSystem& typeSystem,
                                                                    const babelwires::Type& other) const override;
        std::string valueToString(const babelwires::TypeSystem& typeSystem,
                                  const babelwires::ValueHolder& value) const override;
    };

} // namespace bw_music
