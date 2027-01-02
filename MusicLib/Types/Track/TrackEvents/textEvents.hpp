/**
 * Timed text and lyric events.
 *
 * (C) 2026 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/Types/Track/TrackEvents/trackEvent.hpp>

#include <BaseLib/Text/text.hpp>

#include <utility>

namespace bw_music {
    class MUSICLIB_API TextEvent : public TrackEvent {
      public:
        DOWNCASTABLE(TextEvent, TrackEvent);
        STREAM_EVENT_ABSTRACT(TextEvent);

        const babelwires::Text& getText() const { return m_text; }
        std::size_t getHash() const override;

        static GroupKey::Category getTextEventCategory();

        GroupingInfo getGroupingInfo() const override;

      protected:
        TextEvent(Duration timeSinceLastEvent, babelwires::Text text)
            : TrackEvent(timeSinceLastEvent)
            , m_text(std::move(text)) {}

        bool doIsPayloadEqual(const TrackEvent& other) const override;

      private:
        babelwires::Text m_text;
    };

    class MUSICLIB_API GenericTextEvent : public TextEvent {
      public:
        DOWNCASTABLE(GenericTextEvent, TextEvent);
        STREAM_EVENT(GenericTextEvent);

        GenericTextEvent(Duration timeSinceLastEvent, babelwires::Text text)
            : TextEvent(timeSinceLastEvent, std::move(text)) {}
    };

    class MUSICLIB_API LyricEvent : public TextEvent {
      public:
        DOWNCASTABLE(LyricEvent, TextEvent);
        STREAM_EVENT(LyricEvent);

        LyricEvent(Duration timeSinceLastEvent, babelwires::Text text)
            : TextEvent(timeSinceLastEvent, std::move(text)) {}
    };
} // namespace bw_music
