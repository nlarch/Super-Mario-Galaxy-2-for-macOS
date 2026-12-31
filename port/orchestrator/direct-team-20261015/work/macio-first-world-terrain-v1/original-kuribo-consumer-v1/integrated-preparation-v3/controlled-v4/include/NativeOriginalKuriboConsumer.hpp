#pragma once
#include "Game/NameObj/NameObjFactory.hpp"
class StageDataHolder; class MarioActor; class Kuribo;
namespace NativeOriginalKuriboConsumer {
bool requested();
// Real scene heap/list owned. Bound profile required before virtual init.
Kuribo* initializeSelected(StageDataHolder&,MarioActor&,unsigned long long generation);
// Called once after actual Coin pool initialization and before placement-end.
// Candidate pickup backend: preparation only until independent acceptance.
void preparePickups(Kuribo&);
// Implemented in the copied CURRENT NameObjFactory TU, same anonymous template.
bool isSelectedFactory(CreatorFuncPtr);
}

#include "NativeKuriboCoinAccounting.hpp"
namespace NativeOriginalKuriboConsumer {
bool controlledRequested();
void cacheCoinAccounting(const NativeKuriboPickups::CoinAccounting&,unsigned placedAwards);
void publishAfterCalc(Kuribo&,unsigned long long generation,unsigned long long calls);
void invalidateObservation(unsigned long long generation);
}
