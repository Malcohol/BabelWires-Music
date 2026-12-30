#include <gtest/gtest.h>

#include <MusicLib/Types/timeSignatureType.hpp>
#include <MusicLibUi/libRegistration.hpp>

#include <BabelWiresLib/TypeSystem/typeSystem.hpp>
#include <BabelWiresQtUi/ValueEditors/lineEditValueEditor.hpp>
#include <BabelWiresQtUi/ValueModels/valueModelDispatcher.hpp>
#include <BabelWiresQtUi/ValueModels/valueModelRegistry.hpp>
#include <BaseLib/Context/context.hpp>

#include <Tests/TestUtils/testLog.hpp>

TEST(TimeSignatureUiTest, registeredEditorPreservesAndValidatesWrittenSignatures) {
    testUtils::TestLog log;
    babelwires::TypeSystem typeSystem;
    const auto type = typeSystem.addAndGetType<bw_music::TimeSignatureType>();
    babelwires::ValueModelRegistry registry;
    babelwires::Context context;
    context.registerService<babelwires::ValueModelRegistry>(registry);
    bw_musicUi::registerLib(context);
    const babelwires::ValueHolder value = type->createValue(typeSystem);
    babelwires::ValueModelDispatcher model;
    model.init(registry, typeSystem, type, value, false, false);

    ASSERT_TRUE(model->isItemEditable());
    EXPECT_EQ(model->getDisplayData().toString(), "<sup>4</sup>&frasl;<sub>4</sub>");
    std::unique_ptr<QWidget> editor(model->createEditor(nullptr));
    auto* lineEditor = qobject_cast<babelwires::LineEditValueEditor*>(editor.get());
    ASSERT_NE(lineEditor, nullptr);
    model->setEditorData(lineEditor);
    EXPECT_EQ(lineEditor->text(), "4/4");
    EXPECT_FALSE(model->createValueFromEditorIfDifferent(lineEditor));

    lineEditor->clear();
    lineEditor->insert("6");
    lineEditor->insert("/");
    lineEditor->insert("3");
    EXPECT_FALSE(lineEditor->hasAcceptableInput());
    EXPECT_TRUE(model->validateEditor(lineEditor));
    EXPECT_FALSE(model->createValueFromEditorIfDifferent(lineEditor));
    lineEditor->insert("2");
    EXPECT_TRUE(model->validateEditor(lineEditor));
    auto changed = model->createValueFromEditorIfDifferent(lineEditor);
    ASSERT_TRUE(changed);
    EXPECT_EQ(changed->as<bw_music::TimeSignatureValue>().get(), bw_music::TimeSignature(6, 5));

    lineEditor->setText("6/8");
    changed = model->createValueFromEditorIfDifferent(lineEditor);
    ASSERT_TRUE(changed);
    EXPECT_EQ(changed->as<bw_music::TimeSignatureValue>().get(), bw_music::TimeSignature(6, 3));
    {
        babelwires::ValueModelDispatcher sixEightModel;
        sixEightModel.init(registry, typeSystem, type, changed, false, false);
        EXPECT_EQ(sixEightModel->getDisplayData().toString(), "<sup>6</sup>&frasl;<sub>8</sub>");
        lineEditor->setText("3/4");
        const auto threeFour = sixEightModel->createValueFromEditorIfDifferent(lineEditor);
        ASSERT_TRUE(threeFour);
        EXPECT_EQ(threeFour->as<bw_music::TimeSignatureValue>().get(), bw_music::TimeSignature(3, 2));
    }
    const bw_music::TimeSignature largestDenominator(255, bw_music::TimeSignature::c_maxDenominatorPower);
    lineEditor->setText(QString::fromStdString(largestDenominator.serializeToString()));
    ASSERT_TRUE(model->validateEditor(lineEditor));
    changed = model->createValueFromEditorIfDifferent(lineEditor);
    ASSERT_TRUE(changed);
    EXPECT_EQ(changed->as<bw_music::TimeSignatureValue>().get(), largestDenominator);
    for (const char* invalid : {"0/4", "256/4", "4/0", "4/3", "4/4/2", "-1/4"}) {
        lineEditor->setText(invalid);
        EXPECT_FALSE(lineEditor->hasAcceptableInput()) << invalid;
        EXPECT_FALSE(model->createValueFromEditorIfDifferent(lineEditor)) << invalid;
    }
}
