#include <gtest/gtest.h>

#include <BaseLib/Identifiers/identifierRegistry.hpp>

#include <QApplication>

int main(int argc, char** argv) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    babelwires::IdentifierRegistryScope identifierRegistry;
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
