#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/BgmProhibitArea.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class BgmProhibitArea : public AreaObj {
public:
    BgmProhibitArea(int, const char*);

    virtual ~BgmProhibitArea();
    virtual void init(const JMapInfoIter&);
    virtual void movement();

    virtual const char* getManagerName() const {
        return "BgmProhibitArea";
    }

    /* 0x3C */ bool _3C;
    /* 0x3D */ bool _3D;
    /* 0x40 */ TVec3f _40;
};
