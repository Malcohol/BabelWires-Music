#include <gtest/gtest.h>

#include <BabelWiresLib/Types/Enum/enumValue.hpp>

#include <MusicLib/Types/chordTypeSet.hpp>
#include <MusicLib/libRegistration.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

TEST(ChordTypeSetTest, getChordTypesFromValue) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);

    const auto& typeSystem = testEnvironment.m_typeSystem;
    const auto& chordTypeSet = typeSystem.getRegisteredType<bw_music::ChordTypeSet>();

    babelwires::ValueHolder chordSetValue = chordTypeSet->createValue(typeSystem);
    ASSERT_TRUE(chordSetValue);

    chordTypeSet->assertSetSize(typeSystem, chordSetValue, 2);

    // Add C Major and A Minor to the set.
    const auto& chordType = typeSystem.getRegisteredType<bw_music::ChordTypeEnum>();
    {
        auto [childValue, _, childType] = chordTypeSet->getChildNonConst(chordSetValue, 0);
        ASSERT_EQ(childType->getTypeExp(), bw_music::ChordTypeEnum::getThisIdentifier());
        *childValue = babelwires::ValueHolder::makeValue<babelwires::EnumValue>(chordType->getIdentifierFromValue(bw_music::ChordTypeEnum::Value::m));
    }
    {
        auto [childValue, _, childType] = chordTypeSet->getChildNonConst(chordSetValue, 1);
        ASSERT_EQ(childType->getTypeExp(), bw_music::ChordTypeEnum::getThisIdentifier());
        *childValue = babelwires::ValueHolder::makeValue<babelwires::EnumValue>(chordType->getIdentifierFromValue(bw_music::ChordTypeEnum::Value::m7b5));
    }
    
    std::set<bw_music::ChordTypeEnum::Value> chordTypes =
        chordTypeSet->getChordTypesFromValue(typeSystem, chordSetValue);

    ASSERT_EQ(chordTypes.size(), 2);
    EXPECT_NE(chordTypes.find(bw_music::ChordTypeEnum::Value::m), chordTypes.end());
    EXPECT_NE(chordTypes.find(bw_music::ChordTypeEnum::Value::m7b5), chordTypes.end());
}

TEST(ChordTypeSetTest, createValueFromChordTypes) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);

    const auto& typeSystem = testEnvironment.m_typeSystem;
    const auto& chordTypeSet = typeSystem.getRegisteredType<bw_music::ChordTypeSet>();

    std::set<bw_music::ChordTypeEnum::Value> inputChordTypes = {
        bw_music::ChordTypeEnum::Value::M,
        bw_music::ChordTypeEnum::Value::dim,
        bw_music::ChordTypeEnum::Value::aug
    };

    babelwires::ValueHolder chordSetValue =
        chordTypeSet->createValueFromChordTypes(typeSystem, inputChordTypes);

    std::set<bw_music::ChordTypeEnum::Value> chordTypes =
        chordTypeSet->getChordTypesFromValue(typeSystem, chordSetValue);

    ASSERT_EQ(chordTypes.size(), inputChordTypes.size());
    for (auto chordType : inputChordTypes) {
        EXPECT_NE(chordTypes.find(chordType), chordTypes.end());
    }
}