#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/AstroMapBoard.hpp"
#pragma once

#include "Game/MapObj/MapObjActor.hpp"

class AstroMapBoard : public MapObjActor {
public:
    AstroMapBoard(const char*);

    virtual ~AstroMapBoard();
    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void connectToScene(const MapObjActorInitInfo&);

    void exeWait();
};
