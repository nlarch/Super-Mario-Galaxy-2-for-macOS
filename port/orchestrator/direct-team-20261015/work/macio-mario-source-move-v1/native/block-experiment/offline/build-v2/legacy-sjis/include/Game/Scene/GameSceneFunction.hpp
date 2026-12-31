#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Scene/GameSceneFunction.hpp"
#pragma once

namespace GameSceneFunction {
    void notifyEndScenarioStarter();
    void requestPlayMovieDemo();
    void requestStartGameOverDemo();
    void requestEndGameOverDemo();
    void requestEndMissDemo();
    void requestPowerStarGetDemo();
    void requestGrandStarGetDemo();
    void requestShowGalaxyMap();
    void requestStaffRoll();
    bool isExecScenarioOpeningCamera();
    bool isExecScenarioStarter();
    bool isExecStageClearDemo();
    void loadScenarioWaveData();
    bool isLoadDoneScenarioWaveData();
    void activateDraw3D();
    void deactivateDraw3D();
};  // namespace GameSceneFunction
