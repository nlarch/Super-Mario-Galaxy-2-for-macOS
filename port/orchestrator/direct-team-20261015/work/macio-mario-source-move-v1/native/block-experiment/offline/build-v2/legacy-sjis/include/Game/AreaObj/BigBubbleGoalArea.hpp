#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/BigBubbleGoalArea.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class BigBubble;

class BigBubbleGoalArea : public AreaObj {
public:
    BigBubbleGoalArea(int, const char*);

    virtual ~BigBubbleGoalArea() {};
    virtual void init(const JMapInfoIter&);
    virtual void movement();
    virtual void draw() const;

    virtual const char* getManagerName() const {
        return "BigBubbleGoalArea";
    };

    void addBubble(BigBubble*);

    /* 0x3C */ TVec3f mTrans;
    /* 0x48 */ f32 mMeterCapacity;
    /* 0x4C */ f32 mMeterDisplayAmount;
    /* 0x50 */ f32 mMeterAmount;
};

namespace MR {
    bool checkBigBubbleGoal(BigBubble*);
};  // namespace MR
