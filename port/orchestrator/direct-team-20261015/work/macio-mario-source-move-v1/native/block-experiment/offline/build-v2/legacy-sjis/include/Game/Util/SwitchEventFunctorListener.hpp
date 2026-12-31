#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/SwitchEventFunctorListener.hpp"
#pragma once

#include "Game/Map/ActorAppearSwitchListener.hpp"

namespace MR {
    class FunctorBase;
};  // namespace MR

class SwitchEventFunctorListener : public SwitchEventListener {
public:
    SwitchEventFunctorListener();

    virtual void listenSwitchOnEvent();
    virtual void listenSwitchOffEvent();

    void setOnFunctor(const MR::FunctorBase&);
    void setOffFunctor(const MR::FunctorBase&);

    MR::FunctorBase* mOnFunctor;   // 0x4
    MR::FunctorBase* mOffFunctor;  // 0x8
};
