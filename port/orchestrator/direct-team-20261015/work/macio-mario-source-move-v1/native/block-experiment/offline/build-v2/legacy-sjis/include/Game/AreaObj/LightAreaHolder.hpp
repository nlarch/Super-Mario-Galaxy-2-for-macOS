#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/LightAreaHolder.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class ZoneLightID;

class LightAreaHolder : public AreaObjMgr {
public:
    LightAreaHolder(s32 maxNum, const char* pName);

    virtual void initAfterPlacement();

    bool tryFindLightID(const TVec3f& rArea, ZoneLightID* pLightID) const;
    void sort();
};
