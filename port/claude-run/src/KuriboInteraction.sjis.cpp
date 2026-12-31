#include <cstdlib>
#include "NativeKuriboInteraction.hpp"
#include "NativeCompositionGenerated.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeKuriboPickups.hpp"
#include "InteractionTables.hpp"
#include "NativeHudData.hpp"
#include "NativeMarioRestart.hpp"
#include "Game/Enemy/Kuribo.hpp"
#include "Game/Enemy/WalkerStateStagger.hpp"
#include "Game/MapObj/CoinHolder.hpp"
#include "Game/MapObj/Coin.hpp"
#include "Game/MapObj/StarPiece.hpp"
#include "Game/MapObj/StarPieceDirector.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSystemSceneController.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Util.hpp"
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <revolution/os.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>
namespace NativeKuriboInteraction {
namespace {
void need(bool value,const char* why){if(!value){OSPanic(__FILE__,__LINE__,"native Kuribo interaction: %s",why);std::abort();}}
struct Cue:Detail::CueDefinition {JAISoundID id;};
}
class Context {
public:
 explicit Context(NativeOriginalKuribo::Profile& p):profile(p){}
 NativeOriginalKuribo::Profile& profile;
 JKRArchive* archive=nullptr;JMapInfo table;
 Cue cues[11];AudSoundNameConverter* converter=nullptr;bool savedUpsideDown=false,emitted=false,staggerEndOnly=false;
};
namespace {
void checkOwner(NativeOriginalKuribo::Profile& p,bool running){
 if(std::getenv("PETARI_DIAG_PLACEMENT")){(void)p;(void)running;return;}
 if(NativeOriginalStageComposition::requested())NativeCompositionGenerated::requireKuriboProfile(&p);
 auto life=NativeMarioFixture::observeLifecycle();
 need(life.stable&&life.generation==p.generation,"stale scene generation/transition");
 p.checkCurrent("interaction actual actor/avatar/root");
 need(p.actor.mNativeG2Profile==&p&&!p.actor.mItemGenerator,"unadopted actor/profile/item keeper");
 auto* sys=SingletonHolder<GameSystem>::get();need(sys&&sys->mSceneController&&sys->mSceneController->isExistSceneObjHolder(),"real scene owner absent");
 auto* holder=sys->mSceneController->getSceneObjHolder();need(holder&&!holder->isExist(SceneObj_35),"unexpected actual Score owner");
 need(NativeHudData::currentStageFields().padMode==0,"unsupported Dreamer/avatar stage mode");
 need(p.actor.mSoundObject&&p.actor.mAnimKeeper&&p.target&&!p.target->requested,"actual sound/animation/normal target owner missing");
 if(running)need(life.actorPresent&&life.init2Returned&&life.startReturned,"interaction before real Mario/start");
}
Context& current(Kuribo& a,const char* why){
 if(NativeOriginalStageComposition::requested())NativeCompositionGenerated::requireKuriboActor(&a);
 auto* p=a.mNativeG2Profile;need(p&&p->interaction,why);checkOwner(*p,true);need(!MR::isDead(&a),"callback on a dead actor");need(&p->interaction->profile==p,"interaction ownership mismatch");need(AudSingletonHolder<AudSoundNameConverter>::get()==p->interaction->converter,"actual sound converter owner changed before effects");return *p->interaction;
}
Cue& findCue(Context& c,const char* trigger){for(auto& cue:c.cues)if(!std::strcmp(cue.trigger,trigger))return cue;need(false,"unqualified original cue");return c.cues[0];}
void verify(Context& c,const Cue& cue){
 auto* cv=AudSingletonHolder<AudSoundNameConverter>::get();need(cv&&cue.label&&static_cast<u32>(cue.id)!=0xffffffffu&&static_cast<u32>(cv->getSoundID(cue.label))==static_cast<u32>(cue.id),"original cue/converter changed");
 need(c.profile.actor.mSoundObject,"actual Kuribo sound object missing");
}
const NativeOriginalKuribo::ItemEntry& item(Context& c,ItemAction action){
 const char* name=action==ItemAction::Stomp?"\x93\xa5\x82\xdd":"\x83\x71\x83\x62\x83\x67";
 const NativeOriginalKuribo::ItemEntry* out=nullptr;
 for(const auto& r:c.profile.items)if(r.action&&!std::strcmp(r.action,name)){need(!out,"duplicate source item action");out=&r;}
 need(out&&!out->joint&&out->count==1,"source item record/joint/count changed");
 need((action==ItemAction::Stomp&&out->kind==1&&out->units==1)||(action==ItemAction::Hit&&out->kind==2&&out->units==3),"source item kind changed");return *out;
}
class NormalStagger final:public WalkerStateStagger {
public:
 NormalStagger(Kuribo& a,TVec3f* d,WalkerStateParam* s,WalkerStateStaggerParam* p):WalkerStateStagger(&a,d,s,p){}
 // All source state flags belong to the exact actor/gen Context; no +28 overlay or enlarged SDK data.
 void appear()override{auto& actor=*static_cast<Kuribo*>(getHost());auto& c=current(actor,"normal Stagger appear");need(!c.staggerEndOnly,"unadopted true Stagger flag");mIsDead=false;MR::invalidateClipping(&actor);WalkerStateStagger::appear();}
 void kill()override{auto& actor=*static_cast<Kuribo*>(getHost());check(actor,"normal Stagger kill");mIsDead=true;MR::validateClipping(&actor);}
};
}
Status prepare(NativeOriginalKuribo::Profile& p){
 if(NativeOriginalStageComposition::requested())NativeCompositionGenerated::requireKuriboProfile(&p);
 if(p.interaction)return Status::AlreadyConfigured;
 checkOwner(p,false);
 auto* coins=MR::getCoinHolder();auto* stars=MR::getStarPieceDirector();
 auto* coinHost=coins?coins->findHostInfo(&p.actor):nullptr;auto* starHost=stars?stars->findHostInfo(&p.actor):nullptr;
 if(!coins||!stars||coins->getObjNum()!=32||stars->getObjNum()!=70||!coinHost||coinHost->_4!=1||coinHost->_8||coinHost->_C||!starHost||starHost->_4!=3||starHost->_8||starHost->_C)return Status::WrongOwner;
 auto* resultBase=MR::getSceneObj<ScenePlayingResult>(SceneObj_ScenePlayingResult);
 if(!resultBase||!static_cast<NativeHudData::SceneResult*>(resultBase)->normalPickups.context)return Status::WrongOwner;
 auto* c=new Context(p);if(!c)return Status::MissingResource;
 c->archive=MR::mountArchive("/AudioRes/Info/ActionSound.arc",nullptr);
 if(!c->archive){delete c;return Status::MissingResource;}
 void* data=c->archive->getResource("ActionSound.bcsv");if(!data){delete c;return Status::MissingResource;}c->table.attach(data);
 auto* cv=AudSingletonHolder<AudSoundNameConverter>::get();if(!cv){delete c;return Status::WrongAudio;}
 if(!Detail::validateCues(c->table)){delete c;return Status::WrongTables;}
 for(unsigned n=0;n<11;++n){Cue e;static_cast<Detail::CueDefinition&>(e)=Detail::definitions[n];
  const char* label=nullptr;need(c->table.getValue<const char*>(e.row,"SoundLabel",&label)&&label,"validated actual sound label absent");
  e.label=label;e.id=cv->getSoundID(label);if(static_cast<u32>(e.id)==0xffffffffu){delete c;return Status::WrongAudio;}c->cues[n]=e;
 }

 const auto& reaction=p.reactions[1];
 if(!reaction.name||std::strcmp(reaction.name,"\x90\x81\x82\xab\x94\xf2\x82\xd1\x83\x71\x83\x62\x83\x67")||reaction.effect||reaction.rumble||reaction.cameraShake
    ||!reaction.sound||std::strcmp(reaction.sound,"HitSpinHit")||reaction.stopFrames!=3||!reaction.hitEffectStop){delete c;return Status::WrongTables;}
 c->converter=cv;p.interaction=c;
 OSReport("[native-kuribo-interaction-configured] generation=%llu actor=%p profile=%p cues=11 itemRows=3 reactionRows=2\n",p.generation,&p.actor,&p);
 return Status::Configured;
}
void destroyContext(Context* c){delete c;} // Borrowed SDK owners are never traversed in teardown.
void check(Kuribo& a,const char* why){current(a,why);}
void checkSensors(Kuribo& a,HitSensor* own,HitSensor* other){auto& c=current(a,"contact before exact ownership");
 need(own&&own->mHost==&a&&(own==a.getSensor("Body")||own==a.getSensor("Attack")),"exact Kuribo Body/Attack sensor required");
 need(other&&other->mHost==&c.profile.mario&&other->mType==ATYPE_PLAYER&&(other==c.profile.mario.getSensor("body")||other==c.profile.mario.getSensor("dummy")),"normal contact must be actual Mario body/dummy");
}
void preflightAward(Kuribo& a,ItemAction action){auto& c=current(a,"award before source effects");need(!c.emitted,"duplicate source item action");const auto& r=item(c,action);need(r.enabled,"disabled source item action");
 if(action==ItemAction::Stomp)NativeKuriboPickups::preflightCoinAppearance(&a);else NativeKuriboPickups::preflightStarAppearance(&a);
 verify(c,findCue(c,"EmExplodeS"));verify(c,findCue(c,"EmCrashS"));
}
void emitItem(Kuribo& a,ItemAction action){auto& c=current(a,"actual ItemGenerator call");const auto& r=item(c,action);if(!r.enabled)return;
 preflightAward(a,action);
 if(action==ItemAction::Stomp)MR::appearCoinPop(&a,a.mPosition,r.units);
 else need(MR::appearStarPiece(&a,a.mPosition,r.units,10.0f,40.0f,false),"actual StarPiece source dispatch failed");
 c.emitted=true;OSReport("[native-kuribo-item] generation=%llu actor=%p kind=%d count=%d sourceAction=%s\n",c.profile.generation,&a,r.kind,r.units,r.action);
}
void saveUpsideDown(Kuribo& a,bool v){current(a,"store actual upsideDown").savedUpsideDown=v;}
bool upsideDown(Kuribo& a){return current(a,"read stored upsideDown").savedUpsideDown;}
void play(Kuribo& a,const char* trigger){auto& c=current(a,"actual action sound");const auto& cue=findCue(c,trigger);verify(c,cue);
 JAISoundHandle* h=cue.type==1?MR::startLevelSound(&a,cue.id,-1,-1,-1):MR::startSound(&a,cue.id,-1,-1);
 if(cue.type!=1)OSReport("[native-kuribo-sound] generation=%llu actor=%p trigger=%s row=%d type=%d id=%08x handle=%p\n",c.profile.generation,&a,trigger,cue.row,cue.type,static_cast<u32>(cue.id),h);
}
void startAction(Kuribo& a,const char* action){auto& c=current(a,"actual actor action");Cue* trigger=nullptr;for(auto& q:c.cues)if(q.triggerType==1&&!std::strcmp(q.trigger,action)){trigger=&q;verify(c,q);break;}
 MR::startAction(&a,action);if(trigger)play(a,trigger->trigger);
}
void reaction(Kuribo& a){auto& c=current(a,"actual bounded hit reaction");const auto& r=c.profile.reactions[1];verify(c,findCue(c,r.sound));
 // Exact current source row has no effect/rumble/shake; sound precedes stop-for-default-hit.
 play(a,r.sound);MR::stopSceneForDefaultHit(r.stopFrames);
}
WalkerStateStagger* makeStagger(Kuribo& a,TVec3f* d,WalkerStateParam* s,WalkerStateStaggerParam* p){return new NormalStagger(a,d,s,p);}
void resetStagger(Kuribo& a){current(a,"actual Stagger reset0");need(a.mStateStagger&&a.mStateStagger->getHost()==&a,"actual normal Stagger missing");a.mNativeG2Profile->interaction->staggerEndOnly=false;}
}
