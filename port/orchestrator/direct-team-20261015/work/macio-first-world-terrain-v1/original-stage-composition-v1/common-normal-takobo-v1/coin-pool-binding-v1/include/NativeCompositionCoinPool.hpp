#pragma once
class Coin; class CoinHolder; class JMapInfoIter; class HitSensor;
namespace NativeCompositionCoinPool {
bool requested();
// Synchronous native CoinHolder::init transaction; no persistent readiness/awards.
void beginConstructor(CoinHolder&);
void finishConstructor(CoinHolder&);
void initCoin(Coin&,const JMapInfoIter&);
void appearCoin(Coin&);
bool getCoin(Coin&,HitSensor*,HitSensor*);
void noticeCoin(Coin&);
}
