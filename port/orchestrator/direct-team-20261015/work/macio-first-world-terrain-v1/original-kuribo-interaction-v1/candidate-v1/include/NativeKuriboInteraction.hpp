#pragma once
#include "NativeKuriboInteractionAPI.hpp"
#include "KuriboProfile.hpp"
class Kuribo;class HitSensor;class WalkerStateStagger;class WalkerStateParam;class WalkerStateStaggerParam;
namespace NativeKuriboInteraction {
enum class ItemAction { Stomp,Hit };
void check(Kuribo&,const char*);
void checkSensors(Kuribo&,HitSensor* own,HitSensor* other);
void preflightAward(Kuribo&,ItemAction);
void emitItem(Kuribo&,ItemAction);
void saveUpsideDown(Kuribo&,bool);
bool upsideDown(Kuribo&);
void play(Kuribo&,const char* trigger);
void startAction(Kuribo&,const char*);
void reaction(Kuribo&);
WalkerStateStagger* makeStagger(Kuribo&,TVec3f*,WalkerStateParam*,WalkerStateStaggerParam*);
void resetStagger(Kuribo&);
}
