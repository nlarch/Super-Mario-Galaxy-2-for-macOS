#pragma once
#include <cstdint>
class Coin;
class StageDataHolder;
class JMapInfoIter;
class HitSensor;
namespace NativeCoinConsumer {
class Services;
bool requested();
Services* createServices(StageDataHolder&, std::uint64_t generation);
void placeSelectedCoin(Services&);
void invalidate(Services&);
void reportAfterMovement(const Services&, std::uint64_t generation, std::uint64_t actorCalls);
void reportAfterCalc(const Services&, std::uint64_t generation, std::uint64_t actorCalls);
void initCoinProfile(Coin&, const JMapInfoIter&);
void appearCoinProfile(Coin&);
void refuseCollection(const Coin&);
bool requestGetCoinProfile(Coin&, HitSensor* sender, HitSensor* receiver);
void noticeGetCoinProfile(Coin&);
}
namespace NativeMarioFixture {
NativeCoinConsumer::Services& requireCoinServices();
}
