#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoSimpleCastHolder.hpp"
#pragma once

#include "Game/Util/Array.hpp"

class LayoutActor;
class LiveActor;
class NameObj;

class DemoSimpleCastHolder {
public:
    DemoSimpleCastHolder(s32, s32, s32);

    void registerActor(LiveActor*);
    void registerActor(LayoutActor*);
    void registerNameObj(NameObj*);
    void movementOnAllCasts();

private:
    MR::Vector< MR::AssignableArray< LiveActor* > > mLiveActors;      // 0x0
    MR::Vector< MR::AssignableArray< LayoutActor* > > mLayoutActors;  // 0xC
    MR::Vector< MR::AssignableArray< NameObj* > > mNameObjs;          // 0x18
};
