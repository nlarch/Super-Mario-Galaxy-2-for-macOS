#pragma once
class Coin;
namespace NativeCompositionCoinNerve {
// Caller validates its actual scene/actor lifetime before these read-only native identity queries.
bool isNonActive(const Coin&);
bool isSpinDrained(const Coin&);
}
