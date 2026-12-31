#pragma once

#include "Game/Screen/LayoutActor.hpp"

class SimpleEffectLayout;

class GameStageClearSequence : public LayoutActor {
public:
    /// @brief Creates a new `GameStageClearSequence`.
    GameStageClearSequence();

    virtual void init(const JMapInfoIter& rIter);

    void startPowerStarGetDemo();
    void startGrandStarGetDemo();
    void appearGetStarLayout();
    void exePowerStarGetDemo();
    void exeGrandStarGetDemo();

#ifndef PETARI_NATIVE
    u8 _28[4];  // LayoutActor G2 : 4 octets de plus
#endif
    /* 0x2C */ SimpleEffectLayout* mEffectLayout;
    /* 0x30 */ TVec2f mEffectFollowPos;
};
