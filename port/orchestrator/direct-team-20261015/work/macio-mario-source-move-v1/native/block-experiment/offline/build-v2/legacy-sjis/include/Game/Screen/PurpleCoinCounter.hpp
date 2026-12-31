#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/PurpleCoinCounter.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class CountUpPaneRumbler;
class CounterLayoutAppearer;

class PurpleCoinCounter : public LayoutActor {
public:
    PurpleCoinCounter(const char* pName);

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();
    virtual void control();

    void validate();
    void updateCounter();
    void exeAppear();
    void exeWait();

private:
    /* 0x20 */ s32 mPurpleCoinNum;
    /* 0x24 */ s32 mPurpleCoinDisplayNum;
    /* 0x28 */ s32 mInvalidCountUpFrame;
    /* 0x2C */ CounterLayoutAppearer* mLayoutAppearer;
    /* 0x30 */ CountUpPaneRumbler* mPaneRumbler;
    /* 0x34 */ bool mIsValid;
};
