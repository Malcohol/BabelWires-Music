#include <gtest/gtest.h>

#include <MusicLib/Instruments/builtInInstruments.hpp>
#include <MusicLib/Instruments/unknownInstruments.hpp>
#include <MusicLib/libRegistration.hpp>

#include <BabelWiresLib/TypeSystem/typeSystem.hpp>
#include <BaseLib/Identifiers/identifierRegistry.hpp>

#include <Tests/BabelWiresLib/TestUtils/testEnvironment.hpp>

#include <array>
#include <string>
#include <unordered_set>

TEST(InstrumentsTest, registeredStandardCollectionsShareMasterIdentities) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);

    const auto& typeSystem = testEnvironment.m_typeSystem;
    const auto builtIn = typeSystem.getRegisteredType<bw_music::BuiltInInstruments>();
    const auto gm = typeSystem.getRegisteredType<bw_music::GmInstruments>();
    const auto gm2 = typeSystem.getRegisteredType<bw_music::Gm2Instruments>();
    const auto gs = typeSystem.getRegisteredType<bw_music::GsInstruments>();
    const auto xg = typeSystem.getRegisteredType<bw_music::XgInstruments>();

    EXPECT_EQ(gm->getValueSet().size(), 128);
    EXPECT_EQ(gm2->getValueSet().size(), 256);
    EXPECT_EQ(gs->getValueSet().size(), 1261);
    EXPECT_EQ(xg->getValueSet().size(), 1091);

    EXPECT_EQ(typeSystem.compareSubtype(*gm, *gm2), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm, *gs), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm, *xg), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm2, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gs, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*xg, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm2, *gs), babelwires::SubtypeOrder::IsIntersecting);
    EXPECT_EQ(typeSystem.compareSubtype(*gm2, *xg), babelwires::SubtypeOrder::IsIntersecting);
    EXPECT_EQ(typeSystem.compareSubtype(*gs, *xg), babelwires::SubtypeOrder::IsIntersecting);

    {
        // Test that the set of built-in instruments is the union of all standard collections.
        const std::array<const babelwires::EnumType*, 4> standards{gm.get(), gm2.get(), gs.get(), xg.get()};
        std::unordered_set<babelwires::ShortId> covered;
        for (const auto* standard : standards) {
            for (const auto id : standard->getValueSet()) {
                EXPECT_TRUE(builtIn->isAValue(id));
                covered.insert(id);
            }
        }
        EXPECT_EQ(covered.size(), builtIn->getValueSet().size());
    }

    using Instrument = bw_music::BuiltInInstruments;
    const auto piano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi);
    const auto widePiano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPW);
    const auto uprightPiano = Instrument::getIdentifierFromValue(Instrument::Value::UprPia);
    const auto mellowPiano = Instrument::getIdentifierFromValue(Instrument::Value::MeGrPi);
    EXPECT_TRUE(gm->isAValue(piano));
    EXPECT_TRUE(gm2->isAValue(widePiano));
    EXPECT_FALSE(gm->isAValue(widePiano));
    EXPECT_FALSE(gs->isAValue(widePiano));
    EXPECT_TRUE(gs->isAValue(uprightPiano));
    EXPECT_FALSE(xg->isAValue(uprightPiano));
    EXPECT_TRUE(xg->isAValue(mellowPiano));
    EXPECT_FALSE(gm2->isAValue(mellowPiano));
    EXPECT_NE(piano, widePiano);
    EXPECT_NE(piano, uprightPiano);
    EXPECT_NE(piano, mellowPiano);
}

TEST(InstrumentsTest, instrumentAndUnknownIdentifiersHaveRegisteredMetadata) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);

    const auto master = testEnvironment.m_typeSystem.getRegisteredType<bw_music::BuiltInInstruments>();
    const auto unknown = testEnvironment.m_typeSystem.getRegisteredType<bw_music::UnknownInstruments>();
    const auto unknownTypeId = bw_music::UnknownInstruments::getThisIdentifier();
    ASSERT_EQ(unknown->getValueSet().size(), 16);

    std::unordered_set<babelwires::ShortId> ids;
    std::unordered_set<babelwires::Uuid> uuids;
    std::unordered_set<std::string> abbreviations;
    const auto registry = babelwires::IdentifierRegistry::read();
    EXPECT_EQ(registry->getName(unknownTypeId), "Unknown Instruments");
    const auto checkMetadata = [&](babelwires::ShortId id) {
        EXPECT_NE(id.getDiscriminator(), 0);
        EXPECT_TRUE(ids.insert(id).second);
        const auto metadata = registry->getDeserializedIdentifierData(id);
        ASSERT_TRUE(metadata);
        EXPECT_FALSE(std::get<1>(*metadata)->empty());
        EXPECT_FALSE(std::get<2>(*metadata)->isZero());
        EXPECT_TRUE(uuids.insert(*std::get<2>(*metadata)).second);
    };

    for (const auto id : master->getValueSet()) {
        EXPECT_TRUE(abbreviations.insert(id.toString()).second) << id;
        checkMetadata(id);
    }
    for (unsigned int index = 0; index < 16; ++index) {
        const auto id = unknown->getIdentifierFromIndex(index);
        EXPECT_FALSE(master->isAValue(id));
        EXPECT_EQ(registry->getName(id), "Unknown instrument " + std::to_string(index + 1));
        checkMetadata(id);
    }
    EXPECT_EQ(unknown->getValueFromIdentifier(unknown->getIdentifierFromIndex(0)),
              bw_music::UnknownInstruments::Value::Unk01);
    EXPECT_EQ(unknown->getValueFromIdentifier(unknown->getIdentifierFromIndex(15)),
              bw_music::UnknownInstruments::Value::Unk16);
}
