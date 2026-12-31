#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DodoryuStateWait.hpp"
#pragma once

#include "Game/Boss/DodoryuStateBase.hpp"

class DodoryuStateWait : public DodoryuStateBase {
public:
    DodoryuStateWait(Dodoryu* pHost, const char* pName);

    virtual void init(const JMapInfoIter& rIter);

    void exeWait();

private:
    /* 0x90 */ s32 mNextStateCounter;
};
