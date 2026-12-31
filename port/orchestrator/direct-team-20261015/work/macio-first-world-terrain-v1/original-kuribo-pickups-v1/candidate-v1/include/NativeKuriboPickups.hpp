#pragma once
#include "NativeKuriboPickupState.hpp"
class Coin; class StarPiece; class NameObj; class Nerve; class HitSensor; class ScenePlayingResult;
namespace NativeHudData { class SceneResult; }
namespace NativeOriginalKuribo { class Profile; }
namespace NativeKuriboPickups {
enum class Status { Prepared=0, WrongOwner, WrongEpoch, WrongProfile, WrongDeclaration, WrongPool, MissingResource, AlreadyPrepared };
enum class Route { NotGenerated, Accepted, Rejected };
Status prepare(NativeOriginalKuribo::Profile&,NativeHudData::SceneResult&);
bool inProfile();
bool isGeneratedHost(const NameObj*);
void preflightCoinAppearance(const NameObj*);
void preflightCoinEmission(const NameObj*,int count);
void afterCoinAppearance(Coin&);
void preflightStarAppearance(const NameObj*);
void preflightStarEmission(const NameObj*,int count,bool,bool);
void afterStarLaunch(StarPiece&);
void playStarBurst(StarPiece&,bool inWater);
void preflightStarInit(StarPiece&);
void refuseStarShooting();
void preflightStarPointer(StarPiece&,const int* actualPort);
void preflightStarMessage(StarPiece&,HitSensor*,HitSensor*);
bool getStarAtSource(StarPiece&);
void beginStarTouch(StarPiece&);
void endStarTouch(StarPiece&);
Route requestGeneratedCoin(Coin&,HitSensor*,HitSensor*,const Nerve& got);
Route noticeGeneratedCoin(Coin&);
int getStarCount(const ScenePlayingResult&);
void addStarCount(ScenePlayingResult&,int);
}
