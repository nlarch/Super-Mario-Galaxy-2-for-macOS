#pragma once
class Coin;class Nerve;
namespace NativeCompositionGeneratedCoinLifecycle {
// Backend proves actual registered generated host/member/runtime phase before SDK/Nerve borrows.
void requireActor(const Coin&);
// Whole CoinPool helper proves its constructor capability OR calls requireActor, then returns its true Got BLR.
const Nerve& actualGot(const Coin&);
}
