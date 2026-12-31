#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/DemoParamCommonDataTable.hpp"
#pragma once

#include <revolution.h>

namespace MR {
    namespace Demo {
        f32 getCameraShakeIntensity(const char*);
        f32 getCameraShakeSpeed(const char*);
        const char* getPadRumble(const char*);
        bool isExistCameraShaking(const char*);
        bool isExistPadRumble(const char*);
        const char* getStartEffect(const char*);
    };  // namespace Demo
};  // namespace MR
