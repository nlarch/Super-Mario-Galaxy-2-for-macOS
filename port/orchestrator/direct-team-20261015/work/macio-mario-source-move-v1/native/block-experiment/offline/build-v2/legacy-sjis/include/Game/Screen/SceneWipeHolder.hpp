#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/SceneWipeHolder.hpp"
#pragma once

#include "Game/Screen/WipeHolderBase.hpp"

class SceneWipeHolder : public WipeHolderBase {
public:
    /// @brief Creates a new `SceneWipeHolder`.
    SceneWipeHolder();
};

namespace SceneWipeHolderFunction {
    SceneWipeHolder* getSceneWipeHolder();
    void openWipe(const char*, s32);
    void closeWipe(const char*, s32);
    void forceOpenWipe(const char*);
    void forceCloseWipe(const char*);
};  // namespace SceneWipeHolderFunction
