#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/JMapIdInfo.hpp"
#pragma once

#include "Game/Util/JMapInfo.hpp"
#include <revolution.h>

class JMapIdInfo {
public:
    inline JMapIdInfo() {
    }

    JMapIdInfo(s32, s32);
    JMapIdInfo(s32, const JMapInfoIter&);

    void initialize(s32, const JMapInfoIter&);

    void operator=(const JMapIdInfo& rhs) NO_INLINE {
        _0 = rhs._0;
        mZoneID = rhs.mZoneID;
    }

    inline bool operator==(const JMapIdInfo& rOther) const {
        bool ret = false;

        if (_0 == rOther._0 && mZoneID == rOther.mZoneID) {
            ret = true;
        }

        return ret;
    }

    s32 _0;
    s32 mZoneID;
};

namespace MR {
    JMapIdInfo createJMapIdInfoFromGroupId(const JMapInfoIter&);
    JMapIdInfo createJMapIdInfoFromClippingGroupId(const JMapInfoIter&);
};  // namespace MR
