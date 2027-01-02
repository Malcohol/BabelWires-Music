#include <gtest/gtest.h>

#include <MusicLib/Types/Track/TrackEvents/textEvents.hpp>
#include <MusicLib/Types/Track/trackBuilder.hpp>

#include <Tests/TestUtils/testLog.hpp>

TEST(TextEventTest, equalityAndHashing) {
    bw_music::GenericTextEvent first(0, u8"same");
    bw_music::GenericTextEvent second(0, u8"same");
    bw_music::LyricEvent lyric(0, u8"same");
    bw_music::GenericTextEvent different(0, u8"different");

    EXPECT_EQ(first, second);
    EXPECT_NE(first, lyric);
    EXPECT_NE(first, different);
    EXPECT_NE(lyric.tryAs<bw_music::LyricEvent>(), nullptr);
    EXPECT_EQ(different.as<bw_music::GenericTextEvent>().getText(), u8"different");

    EXPECT_EQ(first.getHash(), second.getHash());
    EXPECT_NE(first.getHash(), different.getHash());
    EXPECT_NE(first.getHash(), lyric.getHash());
}

TEST(TextEventTest, groupCategories) {
    testUtils::TestLog log;
    
    bw_music::GenericTextEvent text(0, u8"foo");
    bw_music::LyricEvent lyric(0, u8"bar");
    
    const auto textCategory = bw_music::TextEvent::getTextEventCategory();
    EXPECT_NE(textCategory, bw_music::TrackEvent::GroupKey::getGenericCategory());
    EXPECT_EQ(text.getGroupingInfo().m_groupKey.m_category, textCategory);
    EXPECT_EQ(lyric.getGroupingInfo().m_groupKey.m_category, textCategory);
}

TEST(TextEventTest, simultaneousTextEventsRemainDistinct) {
    testUtils::TestLog log;
    bw_music::TrackBuilder builder;
    builder.addEvent(bw_music::GenericTextEvent(0, u8"same"));
    builder.addEvent(bw_music::GenericTextEvent(0, u8"same"));
    builder.addEvent(bw_music::LyricEvent(0, u8"same"));
    builder.addEvent(bw_music::GenericTextEvent(0, u8"different"));
    const bw_music::Track track = builder.finishAndGetTrack(1);

    ASSERT_EQ(track.getNumEvents(), 4);
    auto it = track.begin();
    const auto& first = *it++;
    const auto& second = *it++;
    const auto& lyric = *it++;
    const auto& different = *it++;
    EXPECT_EQ(first, second);
    EXPECT_EQ(first.getHash(), second.getHash());
    EXPECT_NE(first, lyric);
    EXPECT_NE(first, different);
    EXPECT_NE(lyric.tryAs<bw_music::LyricEvent>(), nullptr);
    EXPECT_EQ(different.as<bw_music::GenericTextEvent>().getText(), u8"different");
}
