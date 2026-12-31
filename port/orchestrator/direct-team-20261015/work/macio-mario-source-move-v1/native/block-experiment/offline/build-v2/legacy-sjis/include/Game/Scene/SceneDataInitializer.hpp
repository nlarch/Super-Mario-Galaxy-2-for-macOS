#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Scene/SceneDataInitializer.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class StageDataHolder;
class StageFileLoader;

class SceneDataInitializer : public NameObj {
public:
    SceneDataInitializer();

    virtual ~SceneDataInitializer();

    void startStageFileLoad();
    void startStageFileLoadAfterScenarioSelected();
    void waitDoneStageFileLoad();
    void startActorFileLoadCommon();
    void startActorFileLoadScenario();
    void startActorPlacement();
    void initAfterScenarioSelected();

    StageFileLoader* mFileLoader;  // 0xC
    StageDataHolder* mDataHolder;  // 0x10
};