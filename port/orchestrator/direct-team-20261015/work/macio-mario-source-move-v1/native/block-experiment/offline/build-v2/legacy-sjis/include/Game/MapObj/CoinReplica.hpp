#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/CoinReplica.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class Coin;

class CoinReplica : public NameObj {
public:
    CoinReplica(const char*);

    virtual void init(const JMapInfoIter&);

    void activeCoin();
    void activeCoinWithGravity();
    void deactiveCoin();
    void removeCoin();

    /* 0xC */ Coin* mCoin;
};
