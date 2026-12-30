#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/keySignatureEvent.hpp>
#include <MusicLib/Types/Track/TrackEvents/noteEvents.hpp>
#include <MusicLib/Types/Track/TrackEvents/tempoEvent.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>

#include <Tests/TestUtils/testLog.hpp>

TEST(KeySignatureEventTest, equalityAndHashing) {
    using Accidentals = bw_music::KeySignatureAccidentalsEnum::Value;
    using Mode = bw_music::KeySignatureModeEnum::Value;
    const bw_music::KeySignature cMajor{Accidentals::Naturl, Mode::Major};
    const bw_music::KeySignature cMinor{Accidentals::Flat3, Mode::Minor};
    const bw_music::KeySignatureEvent first(1, cMajor);

    EXPECT_TRUE(first.isPayloadEqual(bw_music::KeySignatureEvent(0, cMajor)));
    EXPECT_FALSE(first.isPayloadEqual(bw_music::KeySignatureEvent(0, cMinor)));

    EXPECT_EQ(first.getHash(), bw_music::KeySignatureEvent(1, cMajor).getHash());
    EXPECT_NE(first.getHash(), bw_music::KeySignatureEvent(0, cMinor).getHash());
}

TEST(KeySignatureEventTest, keySignatureEventsCoalesce) {
    testUtils::TestLog log;
    using Accidentals = bw_music::KeySignatureAccidentalsEnum::Value;
    using Mode = bw_music::KeySignatureModeEnum::Value;
    const bw_music::KeySignature cMajor{Accidentals::Naturl, Mode::Major};
    const bw_music::KeySignature cMinor{Accidentals::Flat3, Mode::Minor};
    const bw_music::KeySignatureEvent first(1, cMajor);

    bw_music::TrackBuilder builder;
    builder.addEvent(first);
    builder.addEvent(bw_music::TempoEvent(0, 100.0));
    builder.addEvent(bw_music::KeySignatureEvent(0, cMinor));
    const auto track = builder.finishAndGetTrack();
    ASSERT_EQ(track.getNumEvents(), 2);
    auto it = track.begin();
    ASSERT_NE(it->tryAs<bw_music::TempoEvent>(), nullptr);
    EXPECT_EQ(it->getTimeSinceLastEvent(), 1);
    ASSERT_NE(++it, track.end());
    const auto* key = it->tryAs<bw_music::KeySignatureEvent>();
    ASSERT_NE(key, nullptr);
    EXPECT_EQ(key->getKeySignature().m_accidentals, Accidentals::Flat3);
    EXPECT_EQ(key->getKeySignature().m_mode, Mode::Minor);
    EXPECT_EQ(++it, track.end());
}
