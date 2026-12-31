#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/PurpleCoinHolder.hpp"
#pragma once

#include "Game/LiveActor/LiveActorGroup.hpp"

class Coin;
class NameObj;
class PurpleCoinStarter;

class PurpleCoinHolder : public DeriveActorGroup< Coin > {
public:
    /// @brief Creates a new `PurpleCoinHolder`.
    PurpleCoinHolder();

    virtual void initAfterPlacement();

    void start();
    void registStarter(PurpleCoinStarter*);

    /* 0x18 */ PurpleCoinStarter* mStarter;
};

namespace MR {
    void createPurpleCoinHolder();
    void addToPurpleCoinHolder(const NameObj*, Coin*);
    void registPurpleCoinStarter(PurpleCoinStarter*);
};  // namespace MR
