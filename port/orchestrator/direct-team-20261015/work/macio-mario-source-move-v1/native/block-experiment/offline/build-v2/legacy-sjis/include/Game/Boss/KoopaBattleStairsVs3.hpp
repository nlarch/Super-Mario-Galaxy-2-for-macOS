#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/KoopaBattleStairsVs3.hpp"
#pragma once

#include "Game/Boss/KoopaBattleStairsBase.hpp"

class KoopaBattleStairsVs3 : public KoopaBattleStairsBase {
public:
    KoopaBattleStairsVs3(Koopa* pKoopa);

    virtual ~KoopaBattleStairsVs3();
    virtual s32 registerStair(KoopaBattleMapStair* pStair);

    void exeWaitDemo();
    void exeDemo();
    void exeWait();
    void tryAttack();

    /* 0x10 */ TVec3f mNamePos;
};
