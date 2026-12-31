#pragma once
#include "NativeSceneMessages.hpp"
#include "NativeTakoboTables.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include <JSystem/JGeometry.hpp>
class Nerve; class Takobo; class LiveActor; class HitSensor; class ResourceHolder;
class StageDataHolder; class MarioActor; class WalkerStateBindStarPointer;
namespace NativeOriginalStageComposition { class SupportPlayOwner; }
namespace NativeOriginalTakobo {
class InkHolder;
enum class State : unsigned { Wait0,Wait1,Move,AttackSign,Shoot,AttackEnd,HitReaction,HitPunch,Press,Stun,StunEnd,Yoshi,SupportFreeze,Dead };
struct Target { LiveActor* host=nullptr; MtxPtr joint=nullptr; TVec3f offset; bool requested=false; };
struct Cue { const char* object=nullptr; const char* trigger=nullptr; const char* label=nullptr; int row=0,type=0,triggerType=-1; float start=0; JAISoundID id; };
class Profile {
public:
 explicit Profile(Takobo&);
 ~Profile();
 void requireCurrent(const char*) const;
 Takobo& actor;
 unsigned long long generation=0;
 StageDataHolder* root=nullptr;
 MarioActor* mario=nullptr;
 NativeOriginalStageComposition::SupportPlayOwner* support=nullptr;
 NativeSceneMessages::SceneToken scene;
 ResourceHolder* mainResource=nullptr;
 ResourceHolder* inkResource=nullptr;
 Tables mainTables,inkTables;
 ItemRecord items[3];
 Target target;
 InkHolder* ink=nullptr;
 WalkerStateBindStarPointer* bindState=nullptr;
 LiveActor* inkActors[2]={nullptr,nullptr};
 unsigned inkCount=0;
 bool axisFront=false,direction=false,emitted=false,initialized=false;
 TVec3f home,axis,destination;
 float speed=5.0f,range=500.0f;
 int moveDuration=0;
 struct SpinState {int lifetime=22,stopFrames=0;float gravity=1.5f,horizontal=20.0f,vertical=35.0f;bool stop=false,started=false;} spin;
 JMapInfo soundTable;
 AudSoundNameConverter* converter=nullptr;
 Cue cues[11];
 bool cueFired[11]={};
};
void require(bool,const char*);
void init(Takobo&,const JMapInfoIter&);
void afterPlacement(Takobo&);
void appeared(Takobo&);
void kill(Takobo&);
void control(Takobo&);
void execute(Takobo&,State);
void attack(Takobo&,HitSensor*,HitSensor*);
bool playerAttack(Takobo&,unsigned,HitSensor*,HitSensor*);
bool enemyAttack(Takobo&,unsigned,HitSensor*,HitSensor*);
bool otherMessage(Takobo&,unsigned,HitSensor*,HitSensor*);
void play(Profile&,LiveActor&,const char*);
void reaction(Profile&,LiveActor&,const char*,bool ink);
void startAction(Profile&,const char*);
void updateActionSounds(Profile&);
void initializeNerves(Profile&);
const Nerve* nerve(State);
void prepareSounds(Profile&);
void change(Takobo&,State);
bool is(const Takobo&,State);
void declareItems(Profile&);
void preflightItem(Profile&,bool coin);
void beginSpin(Profile&,HitSensor*,HitSensor*);
bool updateSpin(Profile&);
void emitItem(Profile&,bool coin);
}
