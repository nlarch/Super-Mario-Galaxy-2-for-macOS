#include <cstdlib>
#include <cstdio>
#include "NativeScenarioTakoboProviderLedger.hpp"
#include "NativeScenarioTakoboPosition.hpp"
#include "NativeTakoboRuntime.hpp"
#include "NativeTakoboInk.hpp"
#include "Game/Enemy/Takobo.hpp"
#include "Game/Enemy/AnimScaleController.hpp"
#include "Game/Enemy/WalkerStateBindStarPointer.hpp"
#include "Game/LiveActor/ActorStateKeeper.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MapUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include <cmath>
namespace NativeOriginalTakobo {
namespace {
Profile& current(Takobo& a){require(a.mNativeG2Profile,"missing actor Profile");auto& p=*a.mNativeG2Profile;p.requireCurrent("actor callback lifetime");return p;}
class SourceNerve final:public Nerve {
public: explicit SourceNerve(State s):state(s){} void execute(Spine* s)const override{executeSource(*static_cast<Takobo*>(s->mExecutor));}
private: void executeSource(Takobo& a)const{NativeOriginalTakobo::execute(a,state);} State state;
};
const SourceNerve states[]={SourceNerve(State::Wait0),SourceNerve(State::Wait1),SourceNerve(State::Move),SourceNerve(State::AttackSign),SourceNerve(State::Shoot),SourceNerve(State::AttackEnd),SourceNerve(State::HitReaction),SourceNerve(State::HitPunch),SourceNerve(State::Press),SourceNerve(State::Stun),SourceNerve(State::StunEnd),SourceNerve(State::Yoshi),SourceNerve(State::SupportFreeze),SourceNerve(State::Dead)};
bool dying(const Takobo& a){return is(a,State::Press)||is(a,State::HitPunch)||is(a,State::Yoshi);}
bool movable(const Profile& p){return p.range>0.0f;}
void updateGravity(Profile& p){if(movable(p)){if(MR::isBindedGround(&p.actor))MR::zeroVelocity(&p.actor);else MR::addVelocityToGravity(&p.actor,1.0f);}}
void requireScenarioPosition(Profile& p){if(NativeOriginalStageComposition::sourceScenarioTakoboProfileCurrent(&p))NativeOriginalStageComposition::requireSourceScenarioTakoboPlayerPosition(&p);}
void turn(Profile& p){requireScenarioPosition(p);TVec3f v=*MR::getPlayerPos()-p.actor.mPosition;if(v.length()<800.0f){MR::vecKillElement(v,p.actor.mGravity,&v);MR::normalizeOrZero(&v);MR::turnVecToVecDegree(&p.actor._90,p.actor._90,v,2.865000009536743f,p.actor.mGravity);}}
void restoreColor(Profile& p){if(is(p.actor,State::AttackSign)||is(p.actor,State::Shoot)||is(p.actor,State::AttackEnd))MR::startBrk(&p.actor,"RedToBlueShort");}
bool playerNearAttackOrigin(Profile& p){requireScenarioPosition(p);return (*MR::getPlayerPos()-(p.actor.mPosition-p.actor.mGravity*75.0f)).length()<700.0f;}
void actualSensors(Profile& p,HitSensor* sender,HitSensor* receiver){
 require(sender&&sender->mHost==&p.actor&&(sender==p.actor.getSensor("Body")||sender==p.actor.getSensor("Attack")),"source Takobo Body/Attack sender required");
 require(receiver&&receiver->mHost,"actual contact receiver required");
 // Source Yoshi/Ride ownership is not admitted by this normal-player corridor.
 require(std::getenv("PETARI_DIAG_PLACEMENT")||!MR::isSensorRide(receiver),"Unsupported ride/Yoshi contact before effects");
}
bool hit(Profile& p,unsigned,HitSensor* sender,HitSensor* receiver){
 if(dying(p.actor))return false;
 preflightItem(p,false);restoreColor(p);MR::zeroVelocity(&p.actor);reaction(p,p.actor,"\x90\x81\x82\xab\x94\xf2\x82\xd1\x83\x71\x83\x62\x83\x67",false);
 change(p.actor,State::HitPunch);beginSpin(p,sender,receiver);return true;
}
bool press(Profile& p,unsigned){if(dying(p.actor))return false;preflightItem(p,true);restoreColor(p);MR::zeroVelocity(&p.actor);reaction(p,p.actor,"\x93\xa5\x82\xdd",false);change(p.actor,State::Press);return true;}
void stun(Profile& p){if(!dying(p.actor)){restoreColor(p);change(p.actor,State::Stun);}}
}
const Nerve* nerve(State s){auto n=static_cast<unsigned>(s);require(n<14,"source Nerve ordinal");return &states[n];}
void initializeNerves(Profile& p){p.actor.initNerve(nerve(State::Wait1));}
void change(Takobo& a,State s){a.setNerve(nerve(s));}
bool is(const Takobo& a,State s){return a.isNerve(nerve(s));}
void afterPlacement(Takobo& a){auto& p=current(a);TVec3f up;MR::calcUpVec(&up,&a);if(MR::getFirstPolyOnLineToMap(&a.mPosition,nullptr,a.mPosition+up*500.0f,-up*500.0f))p.home=a.mPosition;if(std::getenv("PETARI_DIAG_PLACEMENT"))std::fprintf(stderr,"[diag-takobo] sol %.0f,%.0f,%.0f haut %.2f,%.2f,%.2f\n",a.mPosition.x,a.mPosition.y,a.mPosition.z,up.x,up.y,up.z);}
void appeared(Takobo& a){current(a);if(!is(a,State::Dead))a.LiveActor::makeActorAppeared();}
void kill(Takobo& a){auto& p=current(a);reaction(p,a,"\x8e\x80\x96\x53",false);change(a,State::Dead);a.LiveActor::kill();}
void control(Takobo& a){auto& p=current(a);
 if(std::getenv("PETARI_DIAG_TAKOBO_KILL")&&(*MR::getPlayerPos()-a.mPosition).length()<700.0f&&press(p,0))std::fprintf(stderr,"[diag-takobo] mort forcee %.0f,%.0f,%.0f\n",a.mPosition.x,a.mPosition.y,a.mPosition.z);
 // Actual normal-avatar/target guard precedes the source optional Yoshi path.
 require(!p.target.requested,"Unsupported actual Yoshi target request");
 if(MR::isInDeath(&a,TVec3f(0,0,0))){a.kill();return;}
 const bool eligible=!dying(a)&&!(is(a,State::Stun)&&MR::isLessStep(&a,60))&&!is(a,State::SupportFreeze);
 if(eligible){require(p.bindState,"native bind state missing");if(!std::getenv("PETARI_DIAG_PLACEMENT")&&p.bindState->tryStartPointBind()){require(false,"Unsupported active second-pointer source request before effects");}}
 a.mScaleController->updateNerve();updateActionSounds(p);
}
void execute(Takobo& a,State state){auto& p=current(a);switch(state){
case State::Wait0:case State::Wait1:
 if(MR::isFirstStep(&a)){if(!MR::isActionStart(&a,"Wait"))startAction(p,"Wait");MR::zeroVelocity(&a);if(movable(p))MR::onBind(&a);else MR::offBind(&a);}
 updateGravity(p);turn(p);
 requireScenarioPosition(p);
 if(MR::calcDistanceToPlayer(&a)<700.0f)change(a,State::AttackSign);
 else if(MR::isGreaterStep(&a,60))change(a,movable(p)?State::Move:State::Wait0);
 break;
case State::Move:{
 if(MR::isFirstStep(&a)){const float sign=p.direction?1.0f:-1.0f;p.destination=p.home-p.axis*(p.range*sign);const float dist=(p.destination-a.mPosition).length();p.moveDuration=static_cast<int>(static_cast<float>(static_cast<int>(dist/p.speed))*1.2999999523162842f);}
 float grav=std::fabs(MR::calcGravitySpeed(&a));grav=MR::isBindedGround(&a)?0.0f:grav-1.0f;
 TVec3f tangent=p.destination-a.mPosition;MR::vecKillElement(tangent,a.mGravity,&tangent);MR::normalizeOrZero(&tangent);a.mVelocity=tangent*(p.speed/1.2999999523162842f)-a.mGravity*grav;
 if(MR::isGreaterStep(&a,p.moveDuration)){p.direction=!p.direction;MR::zeroVelocity(&a);change(a,playerNearAttackOrigin(p)?State::AttackSign:State::Wait0);}else turn(p);break;}
case State::AttackSign:
 if(MR::isFirstStep(&a)){if(std::getenv("PETARI_DIAG_PLACEMENT"))std::fprintf(stderr,"[diag-takobo] alerte\n");MR::zeroVelocity(&a);startAction(p,"AttackSign");MR::startBrk(&a,"BlueToRed");}
 if(MR::isLessStep(&a,25))turn(p);updateGravity(p);if(MR::isActionEnd(&a))change(a,State::Shoot);break;
case State::Shoot:
 if(MR::isFirstStep(&a)){if(std::getenv("PETARI_DIAG_PLACEMENT"))std::fprintf(stderr,"[diag-takobo] tir\n");startAction(p,"Attack");}
 if(MR::isStep(&a,0)){TVec3f up;MR::calcUpVec(&up,&a);spurtInk(*p.ink,a.mPosition+a._90*150.0f+up*120.0f,a._90*12.0f+up*2.0f);}
 updateGravity(p);if(MR::isActionEnd(&a))change(a,State::AttackEnd);break;
case State::AttackEnd:
 if(MR::isFirstStep(&a)){startAction(p,"Wait");MR::startBrk(&a,"RedToBlue");}updateGravity(p);if(MR::isGreaterStep(&a,60))change(a,movable(p)?State::Move:State::Wait1);break;
case State::HitPunch:
 if(MR::isFirstStep(&a)){startAction(p,"HitPunch");MR::invalidateHitSensors(&a);MR::invalidateClipping(&a);MR::onBind(&a);}
 if(updateSpin(p)){emitItem(p,false);a.kill();}break;
case State::Press:
 if(MR::isFirstStep(&a)){MR::zeroVelocity(&a);startAction(p,"Press");MR::invalidateHitSensors(&a);MR::invalidateClipping(&a);}
 if(MR::isActionEnd(&a)){emitItem(p,true);a.kill();}break;
case State::HitReaction:
 if(MR::isFirstStep(&a)){startAction(p,"HitReaction");MR::zeroVelocity(&a);}updateGravity(p);if(MR::isActionEnd(&a))change(a,State::Wait0);break;
case State::Stun:
 if(MR::isFirstStep(&a)){startAction(p,"StunStart");MR::zeroVelocity(&a);}if(MR::isBckStopped(&a))startAction(p,"Stun");updateGravity(p);play(p,a,"EmLvSwoonS");if(MR::isGreaterStep(&a,120))change(a,State::StunEnd);break;
case State::StunEnd:
 if(MR::isFirstStep(&a))startAction(p,"StunEnd");updateGravity(p);if(MR::isActionEnd(&a))change(a,State::Wait1);break;
case State::SupportFreeze:
 require(false,"Unsupported active SupportFreeze");break;
case State::Yoshi:require(false,"Unsupported active Yoshi state");break;
case State::Dead:break;
}}
void attack(Takobo& a,HitSensor* sender,HitSensor* receiver){auto& p=current(a);actualSensors(p,sender,receiver);if(dying(a))return;
 if(!MR::isSensorPlayer(receiver)){if(MR::isSensorEnemy(receiver)||MR::isSensorMapObj(receiver))MR::sendMsgPush(receiver,sender);else require(std::getenv("PETARI_DIAG_PLACEMENT")!=nullptr,"Unsupported non-normal Takobo contact");return;}
 require(receiver->mHost==p.mario,"unadopted player contact");
 if(MR::isPlayerHipDropFalling()||MR::isPlayerHipDropLand()||sender==a.getSensor("Body"))return;
 if(is(a,State::Move)||is(a,State::Wait0)||is(a,State::Wait1)||is(a,State::AttackSign)||is(a,State::Shoot)||is(a,State::AttackEnd)||is(a,State::HitReaction)){
  if(sender==a.getSensor("Attack")&&MR::sendMsgEnemyAttack(receiver,sender)){a.mScaleController->startHitReaction();change(a,State::HitReaction);}else MR::sendMsgPush(receiver,sender);
 }else if(is(a,State::StunEnd)){change(a,State::HitReaction);MR::sendMsgPush(receiver,sender);}else if(is(a,State::SupportFreeze))MR::sendMsgPush(receiver,sender);
}
bool playerAttack(Takobo& a,unsigned msg,HitSensor* sender,HitSensor* receiver){auto& p=current(a);
 require(sender&&receiver&&receiver->mHost==&a,"actual incoming contact ownership");
 if(MR::isSensorEnemyAttack(receiver))return false;
 if(MR::isMsgPlayerTrample(msg)||MR::isMsgPlayerHipDrop(msg))return press(p,msg);
 if(dying(a))return false;
 if(MR::isMsgLockOnStarPieceShoot(msg))return true;
 if(MR::isMsgStarPieceAttack(msg)){stun(p);return true;}
 if(MR::isMsgPlayerHitAll(msg))return hit(p,msg,sender,receiver);
 return false;
}
bool enemyAttack(Takobo& a,unsigned msg,HitSensor* sender,HitSensor* receiver){auto& p=current(a);require(sender&&receiver&&receiver->mHost==&a,"actual enemy attack sensors");if(!MR::isSensorEnemy(receiver)||dying(a))return false;
 if(MR::isMsgToEnemyAttackTrample(msg))return press(p,msg);
 if(MR::isMsgToEnemyAttackBlow(msg)||MR::isMsgExplosionAttack(msg))return hit(p,msg,sender,receiver);return false;
}
bool otherMessage(Takobo& a,unsigned msg,HitSensor* sender,HitSensor* receiver){auto& p=current(a);if(MR::isMsgPlayerKick(msg)&&!dying(a)&&is(a,State::Stun))return hit(p,msg,sender,receiver);return false;}
}
