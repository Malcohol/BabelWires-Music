#include <gtest/gtest.h>

#include <MusicLib/Types/timeSignatureType.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BabelWiresLib/Project/Modifiers/valueAssignmentData.hpp>
#include <BabelWiresLib/Types/Rational/rationalValue.hpp>

#include <BaseLib/Serialization/deserializer.hpp>
#include <BaseLib/Serialization/serializer.hpp>
#include <BaseLib/Serialization/userDocumentSerializationFactory.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

TEST(TimeSignatureTypeTest, parsesWrittenSignaturesWithoutReducing) {
    const auto sixEight = bw_music::TimeSignature::deserializeFromString(" 06 / 008 ");
    ASSERT_TRUE(sixEight);
    EXPECT_EQ(*sixEight, bw_music::TimeSignature(6, 3));
    EXPECT_EQ(sixEight->serializeToString(), "6/8");
    EXPECT_NE(*sixEight, bw_music::TimeSignature(3, 2));
    EXPECT_EQ(bw_music::TimeSignature(4, 0).serializeToString(), "4/1");

    for (unsigned int power = 0; power <= bw_music::TimeSignature::c_maxDenominatorPower; ++power) {
        const bw_music::TimeSignature original(255, static_cast<std::uint8_t>(power));
        const auto parsed = bw_music::TimeSignature::deserializeFromString(original.serializeToString());
        ASSERT_TRUE(parsed) << power;
        EXPECT_EQ(*parsed, original) << power;
    }
    EXPECT_EQ(bw_music::TimeSignature(1, 255).serializeToString(),
              "1/57896044618658097711785492504343953926634992332820282019728792003956564819968");
}

TEST(TimeSignatureTypeTest, rejectsUnrepresentableAndMalformedText) {
    for (const char* text : {"", "4", "/4", "4/", "0/4", "-1/4", "256/4", "99999999999999999999/4",
                             "4/0", "4/3", "4/-4", "4/4/2", "4.0/4", "4/4x",
                             "1/115792089237316195423570985008687907853269984665640564039457584007913129639936"}) {
        EXPECT_FALSE(bw_music::TimeSignature::deserializeFromString(text)) << text;
    }
    const auto invalidDenominator = bw_music::TimeSignature::deserializeFromString("4/3");
    ASSERT_FALSE(invalidDenominator);
    EXPECT_NE(invalidDenominator.error().toString().find(
                  std::to_string(bw_music::TimeSignature::c_maxDenominatorPower)),
              std::string::npos);
}

TEST(TimeSignatureTypeTest, createsAndValidatesCustomValues) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    const auto type = env.m_typeSystem.getRegisteredType<bw_music::TimeSignatureType>();
    const babelwires::ValueHolder value = type->createValue(env.m_typeSystem);
    ASSERT_TRUE(value);
    ASSERT_NE(value->tryAs<bw_music::TimeSignatureValue>(), nullptr);
    EXPECT_EQ(value->as<bw_music::TimeSignatureValue>().get(), bw_music::TimeSignature());
    EXPECT_EQ(type->valueToString(env.m_typeSystem, value), "4/4");
    EXPECT_TRUE(type->isValidValue(env.m_typeSystem, *value));
    EXPECT_FALSE(type->isValidValue(env.m_typeSystem, babelwires::RationalValue({3, 4})));

    const bw_music::TimeSignatureValue sixEight({6, 3});
    const bw_music::TimeSignatureValue threeFour({3, 2});
    EXPECT_NE(sixEight, threeFour);
    EXPECT_EQ(sixEight, *sixEight.clone());
    EXPECT_EQ(sixEight.getHash(), sixEight.clone()->getHash());
    EXPECT_FALSE(sixEight.canContainIdentifiers());
    EXPECT_FALSE(sixEight.canContainFilePaths());
}

TEST(TimeSignatureTypeTest, serializationRoundTripsAndRejectsInvalidValues) {
    testUtils::TestEnvironment env;
    bw_music::registerLib(env.m_projectContext);
    std::string serialized;
    {
        babelwires::ValueHolder value = babelwires::ValueHolder::makeValue<bw_music::TimeSignatureValue>(
            bw_music::TimeSignature(6, 3));
        const babelwires::ValueAssignmentData assignment(std::move(value));
        auto serializer = babelwires::UserDocumentSerializationFactory::createSerializer();
        serializer->serializeObject(assignment);
        std::ostringstream stream;
        serializer->write(stream);
        serialized = stream.str();
    }
    {
        auto deserializer = babelwires::UserDocumentSerializationFactory::createDeserializer(env.m_deserializationReg, env.m_log);
        ASSERT_TRUE(deserializer->parse(serialized));
        auto assignment = deserializer->deserializeObject<babelwires::ValueAssignmentData>();
        ASSERT_TRUE(assignment);
        const auto value = (*assignment)->getValue();
        ASSERT_TRUE(value);
        ASSERT_NE(value->tryAs<bw_music::TimeSignatureValue>(), nullptr);
        EXPECT_EQ(value->as<bw_music::TimeSignatureValue>().get(), bw_music::TimeSignature(6, 3));
        EXPECT_TRUE(deserializer->finalize());
    }
    const auto position = serialized.find("6/8");
    ASSERT_NE(position, std::string::npos);
    serialized.replace(position, 3, "6/3");
    {
        auto deserializer = babelwires::UserDocumentSerializationFactory::createDeserializer(env.m_deserializationReg, env.m_log);
        ASSERT_TRUE(deserializer->parse(serialized));
        EXPECT_FALSE(deserializer->deserializeObject<babelwires::ValueAssignmentData>());
        deserializer->finalizeOnError();
    }
}
