#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/GameAudio/AudCameraWatcher.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class AudCameraWatcher : public NameObj {
public:
    AudCameraWatcher();

    virtual void init(const JMapInfoIter& rIter);
    virtual void movement();

    void playAtmosphereSE();

    u8 _C;
};
