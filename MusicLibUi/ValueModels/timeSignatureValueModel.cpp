/**
 * Model for editable time signature values.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#include <MusicLibUi/ValueModels/timeSignatureValueModel.hpp>

#include <MusicLib/Types/timeSignatureType.hpp>

#include <BabelWiresQtUi/ValueEditors/lineEditValueEditor.hpp>

#include <QValidator>

namespace {
    class TimeSignatureValidator : public QValidator {
      public:
        using QValidator::QValidator;

        State validate(QString& input, int& pos) const override {
            if (bw_music::TimeSignature::deserializeFromString(input.toStdString())) {
                return Acceptable;
            }
            int slashes = 0;
            for (const QChar ch : input) {
                if (ch == '/') {
                    if (++slashes > 1) {
                        return Invalid;
                    }
                } else if ((ch < '0' || ch > '9') && !ch.isSpace()) {
                    return Invalid;
                }
            }
            return Intermediate;
        }
    };
} // namespace

QString bw_musicUi::TimeSignatureValueModel::getRichText() const {
    const std::string value = getValue()->as<bw_music::TimeSignatureValue>().toString();
    const std::size_t slash = value.find('/');
    return QString("<sup>%1</sup>&frasl;<sub>%2</sub>")
        .arg(QString::fromStdString(value.substr(0, slash)), QString::fromStdString(value.substr(slash + 1)));
}

bool bw_musicUi::TimeSignatureValueModel::isItemEditable() const {
    return getValue()->tryAs<bw_music::TimeSignatureValue>();
}

QWidget* bw_musicUi::TimeSignatureValueModel::createEditor(QWidget* parent) const {
    auto* editor = new babelwires::LineEditValueEditor(parent);
    editor->setValidator(new TimeSignatureValidator(editor));
    editor->setToolTip("Enter a numerator from 1 to 255 and a power-of-two denominator.");
    return editor;
}

void bw_musicUi::TimeSignatureValueModel::setEditorData(QWidget* editor) const {
    auto* lineEditor = qobject_cast<babelwires::LineEditValueEditor*>(editor);
    assert(lineEditor && "Unexpected editor");
    lineEditor->setText(QString::fromStdString(getValue()->as<bw_music::TimeSignatureValue>().toString()));
}

babelwires::ValueHolder bw_musicUi::TimeSignatureValueModel::createValueFromEditorIfDifferent(QWidget* editor) const {
    auto* lineEditor = qobject_cast<babelwires::LineEditValueEditor*>(editor);
    assert(lineEditor && "Unexpected editor");
    const auto parsed = bw_music::TimeSignature::deserializeFromString(lineEditor->text().toStdString());
    if (parsed && *parsed != getValue()->as<bw_music::TimeSignatureValue>().get()) {
        return babelwires::ValueHolder::makeValue<bw_music::TimeSignatureValue>(*parsed);
    }
    return {};
}

bool bw_musicUi::TimeSignatureValueModel::validateEditor(QWidget* editor) const {
    return qobject_cast<babelwires::LineEditValueEditor*>(editor);
}
