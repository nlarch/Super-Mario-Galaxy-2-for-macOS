#pragma once
class Coin;class Nerve;
namespace NativeCompositionPlacedCoinLifecycle {
// Actual source Got BLR from the whole init helper, bound once before model/init effects.
void bindGot(Coin&,const Nerve&);
// Fences scene/thread/epoch and actual self-host/core before any native kill or Nerve read.
const Nerve& actualGot(const Coin&);
}
