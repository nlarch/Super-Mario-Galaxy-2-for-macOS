#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Scene/ScenePlayingResult.hpp"
#pragma once

#include "Game/NameObj/NameObj.hpp"

class ScenePlayingResult : public NameObj {
public:
    /// @brief Creates a new `ScenePlayingResult`.
    ScenePlayingResult();

    /// @brief Destroys the `ScenePlayingResult`.
    virtual ~ScenePlayingResult();

    /// @brief Adds to the number of coins by the given term.
    /// @param num The number of coins to add.
    void incCoin(int num);

    /// @brief Returns the number of coins.
    /// @return The number of coins.
    s32 getCoinNum() const;

    /// @brief Adds to the number of Purple Coins by one.
    void incPurpleCoin();

    /// @brief Adds to the number of Star Bits by the given term.
    /// @param num The number of Star Bits to add.
    void incStarPiece(int num);

    /// @brief Returns the number of Star Bits.
    /// @return The number of Star Bits.
    s32 getStarPieceNum() const;

    /// @brief The number of coins.
    /* 0x0C */ s32 mCoinNum;

    /// @brief The number of Purple Coins.
    /* 0x10 */ s32 mPurpleCoinNum;

    /* 0x14 */ u32 _14;
};
