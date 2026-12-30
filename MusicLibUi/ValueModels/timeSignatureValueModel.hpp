/**
 * Model for editable time signature values.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLibUi/musicLibUiExport.hpp>

#include <BabelWiresQtUi/ValueModels/valueModelWithRichText.hpp>

namespace bw_musicUi {
    class MUSICLIBUI_API TimeSignatureValueModel : public babelwires::ValueModelWithRichText {
      public:
        QString getRichText() const override;
        bool isItemEditable() const override;
        QWidget* createEditor(QWidget* parent) const override;
        void setEditorData(QWidget* editor) const override;
        babelwires::ValueHolder createValueFromEditorIfDifferent(QWidget* editor) const override;
        bool validateEditor(QWidget* editor) const override;
    };
} // namespace bw_musicUi
