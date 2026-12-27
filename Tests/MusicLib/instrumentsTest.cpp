#include <gtest/gtest.h>

#include <MusicLib/Instruments/builtInInstruments.hpp>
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
    const auto unknown = typeSystem.getRegisteredType<bw_music::UnknownInstruments>();

    EXPECT_EQ(gm->getValueSet().size(), 128);
    EXPECT_EQ(gm2->getValueSet().size(), 256);
    EXPECT_EQ(gs->getValueSet().size(), 1261);
    EXPECT_EQ(xg->getValueSet().size(), 1091);
    EXPECT_EQ(builtIn->getValueSet().size(), 2126);

    EXPECT_EQ(typeSystem.compareSubtype(*gm, *gm2), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm, *gs), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm, *xg), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm2, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gs, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*xg, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*unknown, *builtIn), babelwires::SubtypeOrder::IsSubtype);
    EXPECT_EQ(typeSystem.compareSubtype(*gm2, *gs), babelwires::SubtypeOrder::IsIntersecting);
    EXPECT_EQ(typeSystem.compareSubtype(*gm2, *xg), babelwires::SubtypeOrder::IsIntersecting);
    EXPECT_EQ(typeSystem.compareSubtype(*gs, *xg), babelwires::SubtypeOrder::IsIntersecting);
    EXPECT_EQ(typeSystem.compareSubtype(*unknown, *gm), babelwires::SubtypeOrder::IsDisjoint);
    EXPECT_EQ(typeSystem.compareSubtype(*unknown, *gm2), babelwires::SubtypeOrder::IsDisjoint);
    EXPECT_EQ(typeSystem.compareSubtype(*unknown, *gs), babelwires::SubtypeOrder::IsDisjoint);
    EXPECT_EQ(typeSystem.compareSubtype(*unknown, *xg), babelwires::SubtypeOrder::IsDisjoint);

    {
        // The builtIn contains exactly the standard instruments and unknown placeholders.
        const std::array<const babelwires::EnumType*, 4> standards{gm.get(), gm2.get(), gs.get(), xg.get()};
        std::unordered_set<babelwires::ShortId> covered;
        for (const auto* standard : standards) {
            EXPECT_EQ(typeSystem.compareSubtype(*unknown, *standard), babelwires::SubtypeOrder::IsDisjoint);
            for (const auto id : standard->getValueSet()) {
                EXPECT_TRUE(builtIn->isAValue(id));
                covered.insert(id);
            }
        }
        for (const auto id : unknown->getValueSet()) {
            EXPECT_TRUE(builtIn->isAValue(id));
            EXPECT_TRUE(covered.insert(id).second);
        }
        EXPECT_EQ(covered.size(), builtIn->getValueSet().size());
    }

    using Instrument = bw_music::BuiltInInstruments;
    const auto piano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPi);
    const auto widePiano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPW);
    const auto darkPiano = Instrument::getIdentifierFromValue(Instrument::Value::AcGrPD);
    const auto brightPiano = Instrument::getIdentifierFromValue(Instrument::Value::BrAcPW);
    const auto uprightPiano = Instrument::getIdentifierFromValue(Instrument::Value::UprPia);
    const auto mellowPiano = Instrument::getIdentifierFromValue(Instrument::Value::EurPia);
    EXPECT_TRUE(gm->isAValue(piano));
    EXPECT_TRUE(gm2->isAValue(widePiano));
    EXPECT_TRUE(gm2->isAValue(darkPiano));
    EXPECT_TRUE(gm2->isAValue(brightPiano));
    EXPECT_FALSE(gm->isAValue(widePiano));
    EXPECT_FALSE(gs->isAValue(widePiano));
    EXPECT_TRUE(xg->isAValue(widePiano));
    EXPECT_TRUE(xg->isAValue(darkPiano));
    EXPECT_TRUE(xg->isAValue(brightPiano));
    EXPECT_TRUE(gs->isAValue(uprightPiano));
    EXPECT_FALSE(xg->isAValue(uprightPiano));
    EXPECT_TRUE(gs->isAValue(mellowPiano));
    EXPECT_TRUE(xg->isAValue(mellowPiano));
    EXPECT_FALSE(gm2->isAValue(mellowPiano));
    EXPECT_EQ(xg->getIndexFromIdentifier(widePiano) + 1, xg->getIndexFromIdentifier(darkPiano));
    EXPECT_EQ(xg->getIndexFromIdentifier(darkPiano) + 1, xg->getIndexFromIdentifier(mellowPiano));
    EXPECT_NE(piano, widePiano);
    EXPECT_NE(widePiano, darkPiano);
    EXPECT_NE(widePiano, brightPiano);
    EXPECT_NE(darkPiano, mellowPiano);
    EXPECT_NE(piano, uprightPiano);
    EXPECT_NE(piano, mellowPiano);
}

TEST(InstrumentsTest, matchingInstrumentsAreSharedAcrossStandards) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);
    const auto& typeSystem = testEnvironment.m_typeSystem;
    const auto gm2 = typeSystem.getRegisteredType<bw_music::Gm2Instruments>();
    const auto gs = typeSystem.getRegisteredType<bw_music::GsInstruments>();
    const auto xg = typeSystem.getRegisteredType<bw_music::XgInstruments>();

    unsigned int gm2Gs = 0;
    unsigned int gm2Xg = 0;
    unsigned int gsXg = 0;
    unsigned int allThree = 0;
    for (const auto id : gm2->getValueSet()) {
        const bool inGs = gs->isAValue(id);
        const bool inXg = xg->isAValue(id);
        gm2Gs += inGs;
        gm2Xg += inXg;
        allThree += inGs && inXg;
    }
    for (const auto id : gs->getValueSet()) {
        gsXg += xg->isAValue(id);
    }
    EXPECT_EQ(gm2Gs, 179);
    EXPECT_EQ(gm2Xg, 181);
    EXPECT_EQ(gsXg, 300);
    EXPECT_EQ(allThree, 162);

    using Instrument = bw_music::BuiltInInstruments;
    const auto sixthHit = Instrument::getIdentifierFromValue(Instrument::Value::Hit6th);
    const auto sixthHitPlus = Instrument::getIdentifierFromValue(Instrument::Value::HiPl6t);
    const auto pulseClavinet = Instrument::getIdentifierFromValue(Instrument::Value::PulClv);
    const auto pungi = Instrument::getIdentifierFromValue(Instrument::Value::Pungi);
    ASSERT_TRUE(gm2->isAValue(sixthHit));
    ASSERT_TRUE(gs->isAValue(sixthHit));
    ASSERT_TRUE(xg->isAValue(sixthHit));
    ASSERT_TRUE(xg->isAValue(sixthHitPlus));
    EXPECT_EQ(xg->getIndexFromIdentifier(sixthHit) + 1, xg->getIndexFromIdentifier(sixthHitPlus));
    EXPECT_NE(sixthHit, sixthHitPlus);
    const auto horseGallop = Instrument::getIdentifierFromValue(Instrument::Value::HorseG);
    const auto dog = Instrument::getIdentifierFromValue(Instrument::Value::Dog);
    EXPECT_TRUE(gm2->isAValue(horseGallop));
    EXPECT_TRUE(gs->isAValue(horseGallop));
    EXPECT_TRUE(xg->isAValue(horseGallop));
    EXPECT_EQ(gm2->getIndexFromIdentifier(dog) + 1, gm2->getIndexFromIdentifier(horseGallop));
    EXPECT_EQ(gs->getIndexFromIdentifier(dog) + 1, gs->getIndexFromIdentifier(horseGallop));
    EXPECT_EQ(xg->getIndexFromIdentifier(dog) + 1, xg->getIndexFromIdentifier(horseGallop));
    EXPECT_TRUE(gm2->isAValue(pulseClavinet));
    EXPECT_TRUE(gs->isAValue(pulseClavinet));
    EXPECT_FALSE(gm2->isAValue(pungi));
    EXPECT_TRUE(gs->isAValue(pungi));
    EXPECT_TRUE(xg->isAValue(pungi));

    const auto logDrum = Instrument::getIdentifierFromValue(Instrument::Value::LogDru);
    const auto balimba = Instrument::getIdentifierFromValue(Instrument::Value::Balimb);
    EXPECT_FALSE(gm2->isAValue(logDrum));
    EXPECT_TRUE(gs->isAValue(logDrum));
    EXPECT_TRUE(xg->isAValue(logDrum));
    EXPECT_EQ(xg->getIndexFromIdentifier(balimba) + 1, xg->getIndexFromIdentifier(logDrum));

    const auto suona = Instrument::getIdentifierFromValue(Instrument::Value::Suona);
    const auto suona2 = Instrument::getIdentifierFromValue(Instrument::Value::Suona2);
    const auto hichiriki = Instrument::getIdentifierFromValue(Instrument::Value::Hichir);
    EXPECT_TRUE(gs->isAValue(suona));
    EXPECT_TRUE(xg->isAValue(suona));
    EXPECT_TRUE(gs->isAValue(suona2));
    EXPECT_FALSE(xg->isAValue(suona2));
    EXPECT_NE(suona, suona2);
    EXPECT_EQ(xg->getIndexFromIdentifier(hichiriki) + 1, xg->getIndexFromIdentifier(suona));

    const auto choirAahs2 = Instrument::getIdentifierFromValue(Instrument::Value::ChAah2);
    EXPECT_TRUE(gm2->isAValue(choirAahs2));
    EXPECT_TRUE(xg->isAValue(choirAahs2));

    const auto dulcimer = Instrument::getIdentifierFromValue(Instrument::Value::Dulcim);
    const auto gsDulcimer = Instrument::getIdentifierFromValue(Instrument::Value::Dulcme);
    const auto organ = Instrument::getIdentifierFromValue(Instrument::Value::PerOrg);
    const auto gsOrgan = Instrument::getIdentifierFromValue(Instrument::Value::PercOr);
    const auto lightPad1 = Instrument::getIdentifierFromValue(Instrument::Value::LiPad1);
    const auto lightPad2 = Instrument::getIdentifierFromValue(Instrument::Value::LiPad2);
    EXPECT_TRUE(gs->isAValue(dulcimer));
    EXPECT_TRUE(gs->isAValue(gsDulcimer));
    EXPECT_TRUE(gs->isAValue(organ));
    EXPECT_TRUE(gs->isAValue(gsOrgan));
    EXPECT_TRUE(xg->isAValue(lightPad1));
    EXPECT_TRUE(xg->isAValue(lightPad2));
    EXPECT_NE(dulcimer, gsDulcimer);
    EXPECT_NE(organ, gsOrgan);
    EXPECT_NE(lightPad1, lightPad2);

    const auto stStrings = Instrument::getIdentifierFromValue(Instrument::Value::StStr);
    const auto stStrings2 = Instrument::getIdentifierFromValue(Instrument::Value::StStr2);
    const auto stStrings3 = Instrument::getIdentifierFromValue(Instrument::Value::StStr3);
    const auto registry = babelwires::IdentifierRegistry::read();
    EXPECT_EQ(registry->getName(logDrum), "Log drum");
    EXPECT_EQ(registry->getName(choirAahs2), "Choir Aahs 2");
    EXPECT_EQ(registry->getName(stStrings), "St. Strings");
    EXPECT_EQ(registry->getName(stStrings2), "St. Strings 2");
    EXPECT_EQ(registry->getName(stStrings3), "St. Strings 3");
    EXPECT_EQ(registry->getName(dulcimer), registry->getName(gsDulcimer));
    EXPECT_EQ(registry->getName(organ), registry->getName(gsOrgan));
    EXPECT_EQ(registry->getName(lightPad1), registry->getName(lightPad2));
}

TEST(InstrumentsTest, unknownInstrumentLookupMatchesCollection) {
    testUtils::TestEnvironment testEnvironment;
    const auto firstUnknown = bw_music::UnknownInstruments::getUnknownInstrument(0);
    bw_music::registerLib(testEnvironment.m_projectContext);

    const auto unknown = testEnvironment.m_typeSystem.getRegisteredType<bw_music::UnknownInstruments>();
    ASSERT_EQ(unknown->getValueSet().size(), 16);
    EXPECT_EQ(firstUnknown, unknown->getIdentifierFromIndex(0));
    for (unsigned int index = 0; index < unknown->getValueSet().size(); ++index) {
        EXPECT_EQ(bw_music::UnknownInstruments::getUnknownInstrument(index), unknown->getIdentifierFromIndex(index))
            << index;
    }
}

TEST(InstrumentsTest, instrumentAndUnknownIdentifiersHaveRegisteredMetadata) {
    testUtils::TestEnvironment testEnvironment;
    bw_music::registerLib(testEnvironment.m_projectContext);

    const auto builtIn = testEnvironment.m_typeSystem.getRegisteredType<bw_music::BuiltInInstruments>();
    const auto unknownTypeId = bw_music::UnknownInstruments::getThisIdentifier();
    std::unordered_set<babelwires::Uuid> uuids;
    std::unordered_set<std::string> abbreviations;

    // Release the registry read lock before the static lookup accesses it.
    {
        const auto registry = babelwires::IdentifierRegistry::read();
        EXPECT_EQ(registry->getName(unknownTypeId), "Unknown Instruments");
        for (const auto id : builtIn->getValueSet()) {
            EXPECT_TRUE(abbreviations.insert(id.toString()).second) << id;
            EXPECT_NE(id.getDiscriminator(), 0);
            const auto metadata = registry->getDeserializedIdentifierData(id);
            ASSERT_TRUE(metadata);
            EXPECT_FALSE(std::get<1>(*metadata)->empty());
            EXPECT_FALSE(std::get<2>(*metadata)->isZero());
            EXPECT_TRUE(uuids.insert(*std::get<2>(*metadata)).second);
        }
    }

    for (unsigned int index = 0; index < 16; ++index) {
        const auto id = bw_music::UnknownInstruments::getUnknownInstrument(index);
        const auto number = std::to_string(index + 1);
        EXPECT_EQ(id.toString(), std::string("Unk") + (index < 9 ? "0" : "") + number);
        EXPECT_EQ(babelwires::IdentifierRegistry::read()->getName(id), "Unknown instrument " + number);
    }
}
