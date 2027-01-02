/**
 *
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <Smf/instanceWithChannelOptionals.hpp>
#include <Smf/smfCommon.hpp>

#include <MusicLib/Types/Track/trackInstance.hpp>
#include <MusicLib/Types/Track/trackType.hpp>

#include <BabelWiresLib/Instance/instance.hpp>
#include <BabelWiresLib/Types/Record/recordType.hpp>

namespace smf {

    class RecordOfMidiTracks : public babelwires::RecordType {
      public:
        DOWNCASTABLE(RecordOfMidiTracks, babelwires::RecordType);
        REGISTERED_TYPE("recordOfTracks", "Tracks", "44244cf8-8a05-4071-91a3-af77514ee03b", 1);

        RecordOfMidiTracks(const babelwires::TypeSystem& typeSystem);

        static babelwires::ShortId getTrackIdFromChannel(unsigned int channel);

        /// It's easier to work with a custom instance than the one the standard DSL would produce.
        /// The parent class provides index based access to the 16 optional tracks.
        template <typename VALUE_TREE_NODE>
        class InstanceImpl : public InstanceWithChannelOptionals<VALUE_TREE_NODE, RecordOfMidiTracks> {
          public:
            InstanceImpl(VALUE_TREE_NODE& valueFeature)
                : InstanceWithChannelOptionals<VALUE_TREE_NODE, RecordOfMidiTracks>(valueFeature) {}
        };
        using Instance = InstanceImpl<babelwires::ValueTreeNode>;
        using ConstInstance = InstanceImpl<const babelwires::ValueTreeNode>;

      protected:
        RecordOfMidiTracks(babelwires::TypeExp&& typeExp, const babelwires::TypeSystem& typeSystem,
                           const std::vector<babelwires::RecordType::FieldDefinition>& additionalFields);
    };

    class RecordOfMidiTracksAndOther : public RecordOfMidiTracks {
      public:
        DOWNCASTABLE(RecordOfMidiTracksAndOther, RecordOfMidiTracks);
        REGISTERED_TYPE("tracksOther", "Tracks and other events", "2e5d7037-cea7-498a-83ff-a0a3f7f3f732", 1);

        RecordOfMidiTracksAndOther(const babelwires::TypeSystem& typeSystem);

        static babelwires::ShortId getOtherId();

        template <typename VALUE_TREE_NODE>
        class InstanceImpl : public InstanceWithChannelOptionals<VALUE_TREE_NODE, RecordOfMidiTracksAndOther> {
          public:
            InstanceImpl(VALUE_TREE_NODE& valueTreeNode)
                : InstanceWithChannelOptionals<VALUE_TREE_NODE, RecordOfMidiTracksAndOther>(valueTreeNode) {}

            std::optional<babelwires::ConstInstance<TypeOfTracks>> tryGetOther() const {
                if (const auto* node = babelwires::InstanceUtils::tryGetChild(this->m_valueTreeNode, getOtherId())) {
                    return {*node};
                }
                return {};
            }

            template <typename VALUE_TREE_NODE_M = VALUE_TREE_NODE>
            std::enable_if_t<!std::is_const_v<VALUE_TREE_NODE_M>, babelwires::Instance<TypeOfTracks>>
            activateAndGetOther() {
                return babelwires::InstanceUtils::activateAndGetChild(this->m_valueTreeNode, getOtherId());
            }
        };
        using Instance = InstanceImpl<babelwires::ValueTreeNode>;
        using ConstInstance = InstanceImpl<const babelwires::ValueTreeNode>;
    };
} // namespace smf
