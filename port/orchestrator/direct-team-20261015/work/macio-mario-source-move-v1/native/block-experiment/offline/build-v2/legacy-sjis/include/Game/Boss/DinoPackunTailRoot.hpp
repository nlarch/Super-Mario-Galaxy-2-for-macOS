#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/DinoPackunTailRoot.hpp"
#pragma once

#include "Game/Boss/DinoPackunTailNode.hpp"
#include "Game/Util/JointController.hpp"

class DinoPackunTailRoot : public DinoPackunTailNode {
public:
    DinoPackunTailRoot(const char*, DinoPackun*);

    virtual void init(const JMapInfoIter&);
    virtual void addNodeVelocity(const TVec3f&);
    virtual JointController* createJointControllerOwn(LiveActor*, const char*);

    bool calcJointDirection(TPos3f*, const JointControllerInfo&);
};
