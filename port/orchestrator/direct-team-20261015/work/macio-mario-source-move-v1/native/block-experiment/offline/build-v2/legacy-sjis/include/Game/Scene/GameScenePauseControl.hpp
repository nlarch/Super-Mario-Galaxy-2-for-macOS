#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Scene/GameScenePauseControl.hpp"
#pragma once

#include "Game/System/NerveExecutor.hpp"

class GameScene;
class PauseButtonCheckerInGame;

class GameScenePauseControl : public NerveExecutor {
public:
    GameScenePauseControl(GameScene*);

    virtual ~GameScenePauseControl();

    void registerNervePauseMenu(const Nerve*);
    void requestPauseMenuOff();
    void exeNormal();
    bool tryStartPauseMenu();

    GameScene* mScene;                        // 0x08
    PauseButtonCheckerInGame* mPauseChecker;  // 0x0C
    bool mPauseMenuOff;                       // 0x10
    const Nerve* mPauseMenuNerve;             // 0x14
};
