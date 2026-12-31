#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Map/CollisionDirector.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class CollisionCategorizedKeeper;
class CollisionCode;

class CollisionDirector : public NameObj {
public:
    /// @brief Creates a new `CollisionDirector`.
    CollisionDirector();

    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void movement();

    CollisionCategorizedKeeper* getCategoryKeeper(s32 index) {
        return mCategoryKeeper[index];
    }

    /* 0x0C */ CollisionCategorizedKeeper** mCategoryKeeper;
    /* 0x10 */ CollisionCode* mCode;
};

namespace MR {
    CollisionDirector* getCollisionDirector();
};  // namespace MR
