#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Boss/SkeletalFishJointCalc.hpp"
#pragma once

#include <JSystem/JGeometry/TMatrix.hpp>

class SkeletalFishRailControl;
class JointControllerInfo;

class SkeletalFishJointCalc {
public:
    static void calcJoint(TPos3f*, const TPos3f*, SkeletalFishRailControl*, const JointControllerInfo&);
};
