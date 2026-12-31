#pragma once
class Coin;
namespace NativeTakoboRewards {
enum class CoinOperation : unsigned { Appearance,Get,Notice };
// Validates the actual SceneResult-owned typed Takobo Context/epoch BEFORE
// borrowed Profile/host/member reads. This grants no new Get or award authority.
// Unsupported/placed/foreign producers refuse before dispatch/effects.
void requireCoin(const Coin&,CoinOperation);
}
