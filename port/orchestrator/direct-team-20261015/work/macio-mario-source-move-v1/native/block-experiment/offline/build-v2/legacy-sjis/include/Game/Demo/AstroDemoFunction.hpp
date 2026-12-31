#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Demo/AstroDemoFunction.hpp"
#pragma once

class JMapInfoIter;
class LiveActor;

namespace MR {
    class FunctorBase;
};  // namespace MR

namespace AstroDemoFunction {
    int getOpenedAstroDomeNum();
    const char* getGrandStarReturnDemoName(int);
    int getActiveGrandStarReturnDemoIndex();
    void tryRegisterDemo(LiveActor*, const char*, const JMapInfoIter&);
    void tryRegisterAstroDemoAll(LiveActor*, const JMapInfoIter&);
    void tryRegisterGrandStarReturn(LiveActor*, const JMapInfoIter&);
    void tryRegisterGrandStarReturnWithFunction(LiveActor*, const JMapInfoIter&, const MR::FunctorBase&);
    void tryRegisterGrandStarReturnAndSimpleCast(LiveActor*, const JMapInfoIter&);
    void tryRegisterGrandStarReturnWithFunctionAndSimpleCast(LiveActor*, const JMapInfoIter&, const MR::FunctorBase&);
    bool tryRegisterSimpleCastIfAstroGalaxy(LiveActor*);
    void tryRegisterDemoForTico(LiveActor*, const JMapInfoIter&);
    void tryRegisterDemoForLuigiAndKinopio(LiveActor*, const JMapInfoIter&);
};  // namespace AstroDemoFunction
