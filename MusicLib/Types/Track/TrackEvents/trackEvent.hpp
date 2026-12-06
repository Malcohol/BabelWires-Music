/**
 * A TrackEvent is the base class of the events that occur in tracks.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <BaseLib/BlockStream/blockStream.hpp>
#include <BaseLib/Cloning/cloneable.hpp>
#include <BaseLib/Identifiers/identifier.hpp>
#include <BaseLib/Utilities/enumFlags.hpp>
#include <BaseLib/Utilities/queryableInterfaceProvider.hpp>

#include <MusicLib/Utilities/musicUtilities.hpp>
#include <MusicLib/musicTypes.hpp>

#include <BaseLib/BlockStream/streamEventHolder.hpp>

namespace bw_music {

    class Track;
    class TrackEvent;
    using TrackEventHolder = babelwires::StreamEventHolder<TrackEvent>;

    /// TrackEvents are usually stored in a BlockStream, which is why they are StreamEvents.
    /// A track can carry arbitrary events. However, tracks often contain events which are
    /// related, For example: a noteOn event, a series of polyphonic aftertouch events,
    /// and a noteOff event, all sharing the same pitch.
    class MUSICLIB_API TrackEvent : public babelwires::StreamEvent {
      public:
        DOWNCASTABLE(TrackEvent, babelwires::StreamEvent);
        STREAM_EVENT_ABSTRACT(TrackEvent);
        /// Events can support difference interfaces, queryable with tryInterface.
        QUERYABLE_INTERFACE_PROVIDER_BASE();

        TrackEvent() = default;
        TrackEvent(ModelDuration timeSinceLastEvent)
            : m_timeSinceLastEvent(timeSinceLastEvent) {}

        /// The amount of time passed since the last event occurred.
        /// This can be 0 if the events are intended to occur at the same time.
        ModelDuration getTimeSinceLastEvent() const { return m_timeSinceLastEvent; }
        void setTimeSinceLastEvent(ModelDuration timeSinceLastEvent) { m_timeSinceLastEvent = timeSinceLastEvent; }

        /// Subclasses should ensure their hashes are distinct from other events
        /// which carry the same data. Mixing in a type-specific string or value should work.
        virtual std::size_t getHash() const;

        bool operator==(const TrackEvent& other) const;
        bool operator!=(const TrackEvent& other) const;

        /// Describes the role an event plays in a group.
        enum class GroupRole : std::uint8_t {
            /// This is a stand-alone event.
            NotInGroup = 0,
            /// This event represents the start of a group.
            /// Important: An event of this type is required to provide the StartEventInterface.
            StartOfGroup,
            /// This event represents the end of a group.
            EndOfGroup,
            /// This event is (expected to be) inside a group.
            EnclosedInGroup
        };

        /// Identifies a group of related events.
        /// For example, a noteOn event, a sequence of after-touch events, and a noteOff event,
        /// all of the same pitch.
        struct MUSICLIB_API GroupKey {
            /// A resolved identifier gives a stable category identity and lookupable display name.
            /// For Grouped events, the category acts as a "Group Type Id". For events that are not
            /// in groups, the category can be used to indicate a general type or classification.
            using Category = babelwires::MediumId;

            /// A category that can be used for events of no particular category.
            static Category getGenericCategory();

            /// Categories are used to identify events which have the same grouping logic.
            /// E.g. notes or chords.
            Category m_category;

            /// A type that is (hopefully) big enough to distinguish all possible event groups of the same category.
            using GroupValue = std::uint64_t;

            /// The default value.
            constexpr static GroupValue c_notAValue = -1;

            /// A value which is expected to agree for all events in the same group.
            GroupValue m_groupValue = c_notAValue;

            bool operator==(const GroupKey&) const = default;

            bool operator<(const GroupKey& other) const {
                return std::tie(m_category, m_groupValue) < std::tie(other.m_category, other.m_groupValue);
            }
        };

        /// The GroupKey and GroupRole information for an event.
        struct MUSICLIB_API GroupingInfo {
            GroupKey m_groupKey;
            GroupRole m_groupRole = GroupRole::NotInGroup;

            bool hasGroup() const { return m_groupRole != GroupRole::NotInGroup; }
        };

        /// The default implementation returns values suitable for generic, ungrouped events.
        virtual GroupingInfo getGroupingInfo() const;

        /// Comparison, ignoring the time since the last event.
        bool isPayloadEqual(const TrackEvent& other) const;

      protected:
        /// Subclasses should override this. They can assume that other is of their type.
        virtual bool doIsPayloadEqual(const TrackEvent& other) const { return true; };

      protected:
        /// The amount of time passed since the last event occurred.
        /// This can be 0 if the events are intended to occur at the same time.
        ModelDuration m_timeSinceLastEvent;
    };

} // namespace bw_music
