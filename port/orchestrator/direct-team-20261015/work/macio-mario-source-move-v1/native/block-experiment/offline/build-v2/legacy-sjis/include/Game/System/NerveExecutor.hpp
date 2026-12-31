#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/System/NerveExecutor.hpp"
#pragma once

#include <revolution/types.h>

class Nerve;
class Spine;

class NerveExecutor {
public:
    NerveExecutor(const char* pName);

    virtual ~NerveExecutor();

    void initNerve(const Nerve* pNerve);
    void updateNerve();
    void setNerve(const Nerve* pNerve);
    bool isNerve(const Nerve* pNerve) const;
    s32 getNerveStep() const;

    /* 0x4 */ Spine* mSpine;
};
