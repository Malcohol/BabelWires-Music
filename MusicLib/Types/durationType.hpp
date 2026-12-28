/**
 * Duration is a RationalType for holding a duration.
 *
 * (C) 2021 Malcolm Tyrrell
 *
 * Licensed under the GPLv3.0. See LICENSE file.
 **/
#pragma once

#include <MusicLib/musicLibExport.hpp>

#include <BabelWiresLib/Types/Rational/rationalType.hpp>

namespace bw_music {

    /// DurationType is a RationalType for holding a duration.
    class MUSICLIB_API DurationType : public babelwires::RationalType {
      public:
        DOWNCASTABLE(DurationType, babelwires::RationalType);
        REGISTERED_TYPE("duration", "Duration", "d88c867e-f395-4f3c-bbe6-81c46314f3e5", 1);
        DurationType() : babelwires::RationalType(getThisIdentifier(), {0, std::numeric_limits<babelwires::Rational::ComponentType>::max()}, 0) {}
    };

} // namespace bw_music
