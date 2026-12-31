#include <cstdlib>
#include <cstdio>
#include <vector>
#include <limits>
#include "NativeScenarioTakoboProviderLedger.hpp"
#include "NativeScenarioTakoboPlacementKey.hpp"
#include "ScenarioTakoboLedgerPolicy.hpp"
#include "NativeSourceStarPieceFollowChildren.hpp"
#include "NativeSourceFollowChildFrame.hpp"
#include "SourceFollowPolicy.hpp"
#include "NativeSourceDreamerPlayResult.hpp"
#include "Game/Screen/GameSceneLayoutHolder.hpp"
#include "Game/Screen/OneUpBoard.hpp"
#include "Game/LiveActor/ModelManager.hpp"
#include "NativeCompositionKickStoneRewards.hpp"
#include "NativeStageKickStoneBinding.hpp"
#include "NativeKickStoneBreakAuthority.hpp"
#include "KickStoneRewardPolicy.hpp"
#include "NativeCompositionYoshiItemRewards.hpp"
#include "NativeStageYoshiFruitBinding.hpp"
#include "YoshiItemDeclarationPolicy.hpp"
#include "NativeCompositionSupportFlushRewards.hpp"
#include "NativeStageSupportFlushPointBinding.hpp"
#include "SupportFlushDeclarationPolicy.hpp"
#include "NativeStageCutBushGroupBinding.hpp"
#include "NativeCompositionPlantRewards.hpp"
#include "NativeStagePlantGroupBinding.hpp"
#include "PlantEmissionLedger.hpp"
#include "NativeCompositionPlacedCoin.hpp"
#include "NativeCompositionPlacedCoinLifecycle.hpp"
#include "NativeCompositionGeneratedCoinLifecycle.hpp"
#include "NativeCompositionCoinNerve.hpp"
#include "Game/Scene/PlacementInfoOrdered.hpp"
#include "NativeTakoboCoinBoundary.hpp"
#include "NativeCompositionGenerated.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeSourceSupportPlay.hpp"
#include "NativeSourceSupportBorrow.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "NativeTakoboRuntime.hpp"
#include "NativeTakoboRewards.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeSceneMessages.hpp"
#include "Game/Enemy/Takobo.hpp"
#include "NativeCompositionStarPoolInternal.hpp"
#include "NativeKuriboCoinAccounting.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "NativeKuriboPickups.hpp"
#include "NativeHudData.hpp"
#include "PickupTables.hpp"
#include "KuriboProfile.hpp"
#include "NativeMarioRestart.hpp"
#include "Game/Enemy/Kuribo.hpp"
#include "Game/MapObj/Coin.hpp"
#include "Game/MapObj/CoinRotater.hpp"
#include "Game/MapObj/CoinHolder.hpp"
#include "Game/LiveActor/FlashingCtrl.hpp"
#include "Game/MapObj/StarPiece.hpp"
#include "Game/MapObj/StarPieceDirector.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/MarioAccess.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSystemSceneController.hpp"
#include "Game/System/GameDataFunction.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include "Game/NPC/EventDirector.hpp"
#include "Game/Util.hpp"
#include <JSystem/JKernel/JKRArchive.hpp>
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <revolution/os.h>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdint>
namespace NativeFirstWorld { bool enabled(); }
namespace NativeMarioFixture { bool inputReady(const MarioActor*,unsigned long long*); }
namespace NativeKuriboPickups {
namespace {
void need(bool ok,const char* why) { if(!ok&&std::getenv("PETARI_DIAG_PLACEMENT")){static int seen=0;if(seen++<30)std::fprintf(stderr,"[diag-need] %s\n",why);return;} if(!ok) { OSPanic(__FILE__,__LINE__,"native Kuribo pickups: %s",why);std::abort(); } }
struct Cue { const char* label=nullptr;JAISoundID id;int type=-1; };
struct StarTicket { StarPiece* piece=nullptr;bool claimed=false; };
}
class Context;
class Producer {
public:
    enum class Phase { Preparing,Prepared,Invalidated };
    enum class HostKind { KuriboNative,Takobo160,PlantGroup,SupportFlush,YoshiPlacedRoot,YoshiAttachedFruit,KickStone,TakoboScenario };
    Context* registry=nullptr;
    const NameObj* key=nullptr;
    int sourceId=102;
    HostKind hostKind=HostKind::KuriboNative;
    Producer(NativeOriginalKuribo::Profile& p,NativeHudData::SceneResult& r)
      :key(&p.actor),profile(&p),result(r),generation(p.generation){}
    Producer(NativeOriginalTakobo::Profile& p,NativeHudData::SceneResult& r)
      :sourceId(160),key(&p.actor),hostKind(HostKind::Takobo160),profile(nullptr),takobo(&p),messages(p.scene),result(r),generation(p.generation){}
    Producer(LiveActor& a,StageDataHolder& root,NativeHudData::SceneResult& r,std::uint64_t gen,int id)
      :key(&a),sourceId(id),hostKind(HostKind::PlantGroup),plantActor(&a),plantRoot(&root),result(r),generation(gen){}
    Producer(LiveActor& a,StageDataHolder& root,NativeHudData::SceneResult& r,std::uint64_t gen,int id,HostKind kind)
      :key(&a),sourceId(id),hostKind(kind),supportActor(&a),supportRoot(&root),result(r),generation(gen){}
    Producer(LiveActor& a,StageDataHolder& root,NativeHudData::SceneResult& r,std::uint64_t gen,int id,HostKind kind,NativeCompositionYoshiItemRewards::Binding* b)
      :key(&a),sourceId(id),hostKind(kind),yoshiActor(&a),yoshiRoot(&root),yoshi(b),result(r),generation(gen){}
    Producer(LiveActor& a,StageDataHolder& root,NativeHudData::SceneResult& r,std::uint64_t gen,int id,NativeCompositionKickStoneRewards::Binding* b)
      :key(&a),sourceId(id),hostKind(HostKind::KickStone),kickActor(&a),kickRoot(&root),kick(b),result(r),generation(gen){}
    LiveActor* kickActor=nullptr;StageDataHolder* kickRoot=nullptr;
    NativeCompositionKickStoneRewards::Binding* kick=nullptr;
    LiveActor* yoshiActor=nullptr;StageDataHolder* yoshiRoot=nullptr;
    NativeCompositionYoshiItemRewards::Binding* yoshi=nullptr;
    LiveActor* supportActor=nullptr;StageDataHolder* supportRoot=nullptr;
    NativeCompositionSupportFlushRewards::Binding* supportFlush=nullptr;
    LiveActor* plantActor=nullptr;StageDataHolder* plantRoot=nullptr;
    NativeCompositionPlantRewards::Binding* plant=nullptr;
    NativeOriginalKuribo::Profile* profile=nullptr;
    NativeOriginalTakobo::Profile* takobo=nullptr;
    NativeOriginalStageComposition::ScenarioTakoboPlacementKey scenarioPlacement;
    NativeSceneMessages::SceneToken messages;
    LiveActor& actor()const{if(hostKind==HostKind::KickStone){need(kickActor,"actual KickStone host absent");return *kickActor;}if(hostKind==HostKind::YoshiPlacedRoot||hostKind==HostKind::YoshiAttachedFruit){need(yoshiActor,"actual Yoshi item actor absent");return *yoshiActor;}if(hostKind==HostKind::SupportFlush){need(supportActor,"actual SupportFlush actor absent");return *supportActor;}if(hostKind==HostKind::PlantGroup){need(plantActor,"actual Plant actor absent");return *plantActor;}return hostKind==HostKind::KuriboNative?static_cast<LiveActor&>(profile->actor):static_cast<LiveActor&>(takobo->actor);}
    MarioActor& mario()const{need(hostKind!=HostKind::YoshiPlacedRoot&&hostKind!=HostKind::YoshiAttachedFruit,"declaration-only Yoshi item has no pickup Mario authority");need(hostKind!=HostKind::SupportFlush,"inactive SupportFlush has no pickup Mario authority");if(hostKind==HostKind::PlantGroup||hostKind==HostKind::KickStone){auto* h=MR::getMarioHolder();need(h&&h->getMarioActor(),"actual Plant pickup Mario absent");return *h->getMarioActor();}return hostKind==HostKind::KuriboNative?profile->mario:*takobo->mario;}
    StageDataHolder& root()const{if(hostKind==HostKind::KickStone){need(kickRoot,"actual KickStone stage root absent");return *kickRoot;}if(hostKind==HostKind::YoshiPlacedRoot||hostKind==HostKind::YoshiAttachedFruit){need(yoshiRoot,"actual Yoshi item root absent");return *yoshiRoot;}if(hostKind==HostKind::SupportFlush){need(supportRoot,"actual SupportFlush root absent");return *supportRoot;}if(hostKind==HostKind::PlantGroup){need(plantRoot,"actual Plant root absent");return *plantRoot;}return hostKind==HostKind::KuriboNative?profile->root:*takobo->root;}
    NativeHudData::SceneResult& result;
    std::uint64_t generation;
    Phase phase=Phase::Preparing;
    CoinHolder* coins=nullptr;
    StarPieceDirector* stars=nullptr;
    CoinHostInfo* coinHost=nullptr;
    StarPieceHostInfo* starHost=nullptr;
    Coin* generatedCoin=nullptr;
    Coin* authorizedCoin=nullptr;
    unsigned coinRequests=0,coinAccepted=0,coinAwards=0;
    StarTicket tickets[3];unsigned launched=0,starAwards=0;
    StarPiece* authorizedStar=nullptr;
    bool starAwardExecuted=false;
    unsigned long long entryCalls=0;
    JKRArchive* actionArchive=nullptr;JMapInfo actionTable;
    Cue cues[3]; // SyCoin / dry Burst / water Burst, exact original rows.
};
struct PlacedCoin {
 enum class Phase{Empty,Reserved,Factory,Declaring,Declared,Core,Finished};
 Phase phase=Phase::Empty; Coin* actor=nullptr;CoinHostInfo* host=nullptr;
 const StageDataHolder* owner=nullptr;JMapInfoIter row;const PlacementInfoOrdered* queue=nullptr;
 const char* japaneseName=nullptr;unsigned tuple=~0u;
 bool fixedTR=false,sourceD3=true,poseConfigured=false;
 unsigned requests=0,accepted=0,awards=0;bool authorized=false;const Nerve* actualGot=nullptr;
};
class Context {
public:
 Context(NativeHudData::SceneResult& r,std::uint64_t g,bool c):result(r),generation(g),composition(c){}
 NativeHudData::SceneResult& result;
 std::uint64_t generation;
 bool composition=false;
 NativeSceneMessages::SceneToken messages;
 std::vector<Producer*> entries;unsigned size=0;unsigned plantMask=0;unsigned supportFlushMask=0;
 unsigned yoshiRootMask=0,yoshiChildMask=0;
 Producer* activeSourceEmission=nullptr;
 Producer* activeCoin=nullptr;Producer* activeStar=nullptr;
 StarPiece* activeFollowStar=nullptr;bool followAwardEntered=false;unsigned followContribution=0;
 PlacedCoin placed[31];PlacedCoin* pendingPlaced=nullptr;PlacedCoin* activePlaced=nullptr;
 JKRArchive* placedAudioArchive=nullptr;JMapInfo placedAudioTable;Cue placedCoinCue;
};
bool inProfile() {
    if(NativeOriginalStageComposition::requested())return true; // exact engine-only composition profile is validated by SDI, never a manual flag alias
    return NativeFirstWorld::enabled();
}
namespace {
NativeHudData::SceneResult& actualResult(const ScenePlayingResult* expected=nullptr) {
    need(inProfile(),"original terrain profile absent");
    if(NativeOriginalStageComposition::requested())need(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"composition scene/thread phase before result SDK reads");
    auto* system=SingletonHolder<GameSystem>::get();
    need(system && system->mSceneController && system->mSceneController->isExistSceneObjHolder(),"real scene holder absent");
    auto* objects=system->mSceneController->getSceneObjHolder();
    need(objects && !objects->isExist(SceneObj_35),"unexpected ScoreAttack owner in this normal profile");
    auto* base=static_cast<ScenePlayingResult*>(objects->getObj(SceneObj_ScenePlayingResult));
    need(base && (!expected || base==expected),"result is not the actual scene owner");
    // Same accepted genuine factory as NativeHudData, never a Wii offset overlay.
    auto& result=*static_cast<NativeHudData::SceneResult*>(base);
    need(&result.g2==&NativeHudData::currentStageFields(),"typed result factory provenance changed");
    need(MR::isEqualStageName("IslandFleetGalaxy") && MR::getCurrentScenarioNo()==1,"stage/scenario outside normal profile");
    need(result.g2.padMode==0,"Dreamer or unsupported avatar mode");
    return result;
}
Context* registry(){
 if(!inProfile())return nullptr;
 auto& r=actualResult();auto* c=r.normalPickups.context;if(!c)return nullptr;
 const auto life=NativeMarioFixture::observeLifecycle();
 need(life.stable&&c->generation&&life.generation==c->generation&&&c->result==&r&&c->size==c->entries.size()&&(c->composition||c->size==1),"stale generated scene registry");
 if(c->composition){
  auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken actual;
  need(NativeOriginalStageComposition::requested()&&objects&&objects->mMessageHolder&&c->messages.owner==objects->mMessageHolder&&c->messages.epoch&&
    NativeSceneMessages::sceneToken(*objects->mMessageHolder,actual)==NativeSceneMessages::Status::Ok&&actual.epoch==c->messages.epoch,"stale composition registry message owner/epoch");
  auto& support=NativeOriginalStageComposition::requireSourceSupportPlayOwner();
  need(NativeOriginalStageComposition::sourceSupportBorrowValid(&support,c->messages)&&!support.active(),"actual normal inactive Support owner required before producer borrow");
 }
 return c;
}
using ScenarioPlacementKey=NativeOriginalStageComposition::ScenarioTakoboPlacementKey;
bool scenarioKind(Producer::HostKind kind){return kind==Producer::HostKind::TakoboScenario;}
bool validScenarioKey(const ScenarioPlacementKey& k){return k.initializer&&k.generation&&k.owner&&k.table&&k.row>=0&&k.placementId>=0;}
bool sameScenarioKey(const ScenarioPlacementKey& a,const ScenarioPlacementKey& b){
 return validScenarioKey(a)&&validScenarioKey(b)&&a.initializer==b.initializer&&a.generation==b.generation&&
  a.owner==b.owner&&a.table==b.table&&a.row==b.row&&a.placementId==b.placementId;
}
bool scenarioIdentity(const Producer& p){return scenarioKind(p.hostKind)&&validScenarioKey(p.scenarioPlacement)&&p.sourceId==p.scenarioPlacement.placementId&&p.generation==p.scenarioPlacement.generation;}
void scenarioCurrentIdentity(const Producer& p){
 // The SDI bridge fences its matched ProfileBound record before Profile/actor/SDK fields.
 // It intentionally accepts Initializing with ProducerNULL; no Prepared recursion.
 const auto key=NativeOriginalStageComposition::requireSourceScenarioTakoboProfilePlacement(p.takobo);
 need(scenarioIdentity(p)&&sameScenarioKey(key,p.scenarioPlacement),"Scenario exact stored placement/role/Profile ownership changed");
}
bool yoshiKind(Producer::HostKind kind){return kind==Producer::HostKind::YoshiPlacedRoot||kind==Producer::HostKind::YoshiAttachedFruit;}
unsigned yoshiCount(const Context& r){unsigned n=0;for(unsigned i=0;i<r.size;++i)n+=yoshiKind(r.entries[i]->hostKind);return n;}
unsigned yoshiRoleCount(const Context& r,Producer::HostKind kind){unsigned n=0;for(unsigned i=0;i<r.size;++i)n+=r.entries[i]->hostKind==kind;return n;}
unsigned kickCount(const Context& r){unsigned n=0;for(unsigned i=0;i<r.size;++i)n+=r.entries[i]->hostKind==Producer::HostKind::KickStone;return n;}
unsigned scenarioTakoboCount(const Context& r){unsigned n=0;for(unsigned i=0;i<r.size;++i)n+=scenarioKind(r.entries[i]->hostKind);return n;}
unsigned retainedSize(const Context& r){return r.size-scenarioTakoboCount(r);}
unsigned legacySize(const Context& r){return retainedSize(r)-yoshiCount(r)-kickCount(r);}
unsigned sourceProducerCount(const Context& r,bool plant){unsigned n=0;for(unsigned i=0;i<r.size;++i){const auto kind=r.entries[i]->hostKind;if(kind!=Producer::HostKind::SupportFlush&&kind!=Producer::HostKind::KickStone&&!scenarioKind(kind)&&!yoshiKind(kind))n+=(kind==Producer::HostKind::PlantGroup)==plant;}return n;}
unsigned supportFlushCount(const Context& r){unsigned n=0;for(unsigned i=0;i<r.size;++i)n+=r.entries[i]->hostKind==Producer::HostKind::SupportFlush;return n;}
void ensureProducerSlot(Context& r){
 need(r.size==r.entries.size()&&r.size<std::numeric_limits<unsigned>::max()&&r.entries.size()<r.entries.max_size(),"native producer storage integer/allocator extent exhausted");
 // Real host allocator growth, no family/tuple count cap. Failure is not hidden.
 if(r.entries.size()==r.entries.capacity()){
  const auto maximum=r.entries.max_size();const auto capacity=r.entries.capacity();
  const auto target=capacity==0?std::size_t(1):(capacity>maximum/2?maximum:capacity*2);
  need(target>r.entries.size(),"native producer allocator capacity exhausted");r.entries.reserve(target);
 }
}
void append(Context& r,Producer& p){
 const bool plant=p.hostKind==Producer::HostKind::PlantGroup;
 need(r.size==r.entries.size()&&(r.composition?(scenarioTakoboCount(r)<=r.size&&retainedSize(r)<=31):r.size<1u),"source registry partition identity before allocator growth");
 if(scenarioKind(p.hostKind)){
   need(scenarioIdentity(p),"exact Scenario source key before producer append");
   for(unsigned i=0;i<r.size;++i){const auto* prior=r.entries[i];if(scenarioKind(prior->hostKind))
    need(!sameScenarioKey(prior->scenarioPlacement,p.scenarioPlacement),"duplicate family full placement key before append");}
   need(r.composition&&NativeScenarioTakoboLedger::Policy::scenarioReservation(legacySize(r),sourceProducerCount(r,false),sourceProducerCount(r,true),supportFlushCount(r)),"retained producer partitions changed before Scenario reservation");
  }else if(p.hostKind==Producer::HostKind::KickStone){
  need(r.composition&&NativeCompositionKickStoneRewards::Detail::canReserve(retainedSize(r),legacySize(r),kickCount(r)),"duplicate/surplus KickStone source host");
 }else if(yoshiKind(p.hostKind)){
  need(r.composition&&yoshiRoleCount(r,p.hostKind)<3,"surplus typed Yoshi item role before declaration");
 }else if(p.hostKind==Producer::HostKind::SupportFlush){
  need(r.composition&&NativeCompositionSupportFlushRewards::Detail::canReserve(legacySize(r),supportFlushCount(r),true,false),"surplus typed SupportFlush before declaration");
 }else need(legacySize(r)<(r.composition?24u:1u)&&sourceProducerCount(r,plant)<(plant?9u:(r.composition?5u:1u)),"surplus typed source producer before declaration");
 for(unsigned i=0;i<r.size;++i)need(r.entries[i]&&r.entries[i]->key!=p.key&&(!p.profile||r.entries[i]->profile!=p.profile)&&(!p.takobo||r.entries[i]->takobo!=p.takobo),"duplicate producer actor/Profile reservation");
 ensureProducerSlot(r);
 need(!r.composition||NativeScenarioTakoboLedger::Policy::extent(r.entries.capacity(),r.size,scenarioTakoboCount(r)),"actual grown producer storage before append");
 r.entries.push_back(&p);p.registry=&r;++r.size;
}
Producer* context(){auto* r=registry();if(!r)return nullptr;need(!r->composition&&r->size==1,"ambiguous unselected composition producer");return r->entries[0];}
Producer* byHost(const NameObj* host){auto* r=registry();if(!r)return nullptr;for(unsigned i=0;i<r->size;++i)if(r->entries[i]->key==host)return r->entries[i];return nullptr;}
Producer* byCoin(const Coin& coin){auto* r=registry();if(!r)return nullptr;for(unsigned i=0;i<r->size;++i)if(r->entries[i]->coinHost&&r->entries[i]->coinHost==coin.mHostInfo)return r->entries[i];return nullptr;}
Producer* byStar(const StarPiece& star){auto* r=registry();if(!r)return nullptr;for(unsigned i=0;i<r->size;++i)if(r->entries[i]->starHost&&r->entries[i]->starHost==star.mHostInfo)return r->entries[i];return nullptr;}
void totals(const Context& c){
 if(!c.composition)return;
 unsigned coins=0,stars=0,legacyStars=0,kickStars=0,scenarioCoins=0,scenarioStars=0;for(unsigned i=0;i<c.size;++i){auto* p=c.entries[i];if(p->hostKind==Producer::HostKind::SupportFlush||yoshiKind(p->hostKind))need(!p->coinAwards&&!p->starAwards&&!p->coinRequests&&!p->coinAccepted&&!p->launched,"inactive SupportFlush cannot contribute awards");coins+=p->coinAwards;stars+=p->starAwards;if(scenarioKind(p->hostKind)){scenarioStars+=p->starAwards;scenarioCoins+=p->coinAwards;}else if(p->hostKind==Producer::HostKind::KickStone)kickStars+=p->starAwards;else legacyStars+=p->starAwards;}
 for(const auto& p:c.placed)coins+=p.awards;
 need(coins>=scenarioCoins&&NativeScenarioTakoboLedger::Policy::awards(coins-scenarioCoins,scenarioCoins,legacyStars,scenarioStars,kickStars,scenarioTakoboCount(c))&&NativeCompositionKickStoneRewards::Detail::awardBounds(legacyStars,kickStars)&&stars==legacyStars+scenarioStars+kickStars&&c.result.mCoinNum==static_cast<int>(coins)&&c.followContribution<=999&&c.result.normalPickups.starCount==static_cast<int>(SourceFollowPolicy::total(stars,c.followContribution)),"actual shared SceneResult differs from sum of native generated and self-host awards");
}

void kickCurrent(Producer&,bool);
void destroyKick(Producer&);
void kickPreflightStar(Producer&);
void kickAfterStar(Producer&,StarPiece&);
void yoshiCurrent(Producer&,bool);
void destroyYoshi(Producer&);
void supportFlushCurrent(Producer&,bool);
void destroySupportFlush(Producer&);
void plantCurrent(Producer&,bool);
void destroyPlant(Producer&);
void plantPreflightCoin(Producer&);
void plantAfterCoin(Producer&,Coin&);
void plantPreflightStar(Producer&);
void plantAfterStar(Producer&,StarPiece&);
Route plantGetCoin(Producer&,Coin&,HitSensor*,HitSensor*,const Nerve&);
Route plantNoticeCoin(Producer&,Coin&);
void plantCoinBoundary(Producer&,const Coin&,NativeTakoboRewards::CoinOperation);
void plantCoinLifecycle(Producer&,const Coin&);
void current(Producer& c,bool running=true) {
    if(scenarioKind(c.hostKind))scenarioCurrentIdentity(c); // Before any live SDK/typed Profile borrow.
    need(!c.registry||!c.registry->activeFollowStar,"producer callback during pinned Follow award");
    // Epoch and invalidation are checked before dereferencing any borrowed old object.
    auto life=NativeMarioFixture::observeLifecycle();
    need(life.stable && life.generation==c.generation && c.phase!=Producer::Phase::Invalidated,"stale scene generation/transition");
    auto* owner=registry();need(owner&&owner==c.registry&&&actualResult(&c.result)==&c.result,"producer registry owner changed");
    bool registered=false;for(unsigned i=0;i<owner->size;++i)registered|=owner->entries[i]==&c;need(registered,"producer not registered in current scene");totals(*owner);
    if(c.hostKind==Producer::HostKind::KuriboNative){
        need(c.profile&&!c.takobo,"exact legacy Context variant");
        c.profile->checkCurrent("normal pickup owner/avatar");
        need(c.profile->actor.mNativeG2Profile==c.profile,"Kuribo exact profile changed");
    }else if(c.hostKind==Producer::HostKind::KickStone){kickCurrent(c,running);
    }else if(yoshiKind(c.hostKind)){yoshiCurrent(c,running);
    }else if(c.hostKind==Producer::HostKind::SupportFlush){supportFlushCurrent(c,running);
    }else if(c.hostKind==Producer::HostKind::PlantGroup){plantCurrent(c,running);
    }else{
        auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken actual;
        need(objects&&objects->mMessageHolder&&c.messages.owner==objects->mMessageHolder&&c.messages.epoch&&
             NativeSceneMessages::sceneToken(*objects->mMessageHolder,actual)==NativeSceneMessages::Status::Ok&&actual.epoch==c.messages.epoch,
             "stale Takobo message epoch before typed Profile borrow");
        need(c.takobo&&!c.profile,"exact Takobo Context variant");
        if(scenarioKind(c.hostKind))need(scenarioIdentity(c)&&NativeOriginalStageComposition::sourceScenarioTakoboProfileCurrent(c.takobo),"exact current Scenario Takobo role before Profile borrow");
        c.takobo->requireCurrent("normal generated Takobo owner/avatar");
    }
    need(((c.hostKind==Producer::HostKind::PlantGroup||c.hostKind==Producer::HostKind::SupportFlush||c.hostKind==Producer::HostKind::KickStone||yoshiKind(c.hostKind))?!c.coins||MR::getCoinHolder()==c.coins:MR::getCoinHolder()==c.coins) && MR::getStarPieceDirector()==c.stars,"actual pool owner changed");
    if(running) {
        need(c.phase==Producer::Phase::Prepared && life.init2Returned && life.startReturned && life.actorPresent,
             "pickups before true scene/Mario start");
        need(NativeMarioFixture::inputReady(&c.mario(),&c.entryCalls),"true current Mario control not ready");
    }
}
void readCue(Producer& c,int slot,const char* object,const char* trigger,int index,int type,const char* label) {
    Detail::CueRow row;
    need(Detail::readActionCue(c.actionTable,object,trigger,index,type,label,row)==Detail::CueStatus::Matched,
         "original ActionSound row/dispatch/defaults changed");
    c.cues[slot].label=row.label;c.cues[slot].type=row.type;
    auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();need(converter,"real sound converter missing");
    c.cues[slot].id=converter->getSoundID(c.cues[slot].label);
    need(static_cast<u32>(c.cues[slot].id)!=0xffffffffu,"original cue unresolved");
}
const Cue& verifyCue(Producer& c,unsigned slot,const LiveActor* actor=nullptr) {
    need(slot<3,"invalid original action cue");
    const Cue& v=c.cues[slot];auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();
    need(converter&&v.label&&static_cast<u32>(converter->getSoundID(v.label))==static_cast<u32>(v.id),"cue converter owner changed");
    need(v.type==2||(v.type==0&&actor&&actor->mSoundObject),"real action sound owner missing");
    return v;
}
void cue(Producer& c,unsigned slot,const LiveActor* actor=nullptr) {
    const Cue& v=verifyCue(c,slot,actor);
    JAISoundHandle* handle=nullptr;
    if(v.type==2)handle=MR::startSystemSE(v.id,-1,-1);
    else {need(v.type==0&&actor&&actor->mSoundObject,"real positional audio owner missing");handle=MR::startSound(actor,v.id,-1,-1);}
    OSReport("[native-kuribo-pickup-sound] generation=%llu entryCalls=%llu type=%d label=%s id=%08x actor=%p handle=%p\n",
        static_cast<unsigned long long>(c.generation),c.entryCalls,v.type,v.label,static_cast<u32>(v.id),actor,handle);
}
StarTicket& ticket(Producer& c,StarPiece& piece) {
    need(c.stars->hasActor(&piece)&&piece.mHostInfo==c.starHost&&c.starHost->mObj==&c.actor(),"StarPiece pool/host identity changed");
    if(c.hostKind==Producer::HostKind::PlantGroup){for(unsigned i=c.launched;i>0;--i)if(c.tickets[i-1].piece==&piece)return c.tickets[i-1];}
    else for(auto& t:c.tickets)if(t.piece==&piece)return t;
    need(false,"StarPiece was not launched by this exact host");return c.tickets[0];
}
}
void destroyContext(Context* c){if(!c)return;for(unsigned i=0;i<c->size;++i){if(c->entries[i])c->entries[i]->phase=Producer::Phase::Invalidated;if(c->entries[i]&&c->entries[i]->hostKind==Producer::HostKind::PlantGroup)destroyPlant(*c->entries[i]);if(c->entries[i]&&c->entries[i]->hostKind==Producer::HostKind::SupportFlush)destroySupportFlush(*c->entries[i]);if(c->entries[i]&&yoshiKind(c->entries[i]->hostKind))destroyYoshi(*c->entries[i]);if(c->entries[i]&&c->entries[i]->hostKind==Producer::HostKind::KickStone)destroyKick(*c->entries[i]);delete c->entries[i];}delete c;}
Status prepare(NativeOriginalKuribo::Profile& p,NativeHudData::SceneResult& r) {
    auto life=NativeMarioFixture::observeLifecycle();
    if(!life.stable||life.generation!=p.generation)return Status::WrongEpoch;
    if(!inProfile()||&actualResult(&r)!=&r)return Status::WrongOwner;
    if(r.normalPickups.context)return Status::AlreadyPrepared;
    const char* coinFlag=std::getenv("PETARI_NATIVE_MARIO_COIN");
    const char* collect=std::getenv("PETARI_NATIVE_MARIO_COIN_COLLECT");
    if(!coinFlag||std::strcmp(coinFlag,"1")||!collect||std::strcmp(collect,"1"))return Status::WrongProfile;
    p.checkCurrent("prepare normal generated pickups");
    if(p.actor.mNativeG2Profile!=&p)return Status::WrongProfile;
    auto* coins=MR::getCoinHolder();auto* stars=MR::getStarPieceDirector();
    if(!coins||!stars)return Status::WrongOwner;
    auto* ch=coins->findHostInfo(&p.actor);auto* sh=stars->findHostInfo(&p.actor);
    if(!ch||ch->mHostActor!=&p.actor||ch->_4!=1||ch->_8||ch->_C||!sh||sh->mObj!=&p.actor||sh->_4!=3||sh->_8||sh->_C)
        return Status::WrongDeclaration;
    if(coins->getObjNum()!=32||stars->getObjNum()!=0)return Status::WrongPool;
    auto* owner=new Context(r,p.generation,false);if(!owner)return Status::MissingResource;
    auto* c=new Producer(p,r);if(!c){delete owner;return Status::MissingResource;}
    append(*owner,*c);c->coins=coins;c->stars=stars;c->coinHost=ch;c->starHost=sh;r.normalPickups.context=owner;
    c->actionArchive=MR::mountArchive("/AudioRes/Info/ActionSound.arc",nullptr);
    need(c->actionArchive,"actual original ActionSound archive missing");
    void* bytes=c->actionArchive->getResource("ActionSound.bcsv");need(bytes,"ActionSound member missing");c->actionTable.attach(bytes);
    readCue(*c,0,"Coin","SyCoin",3029,2,"SE_SY_COIN");
    readCue(*c,1,"StarPiece","OjStarPieceBurst",3351,0,"SE_OJ_STAR_PIECE_BURST");
    readCue(*c,2,"StarPiece","OjStarPieceBurstW",3352,0,"SE_OJ_STAR_PIECE_BURST_W");
    // Whole native SDK creates/registers every genuine actor, not a smaller synthetic pool.
    MR::createStarPiece();
    need(stars->getObjNum()==70,"source normal StarPiece pool did not create70 actors");
    for(int i=0;i<stars->getObjNum();++i){auto* piece=static_cast<StarPiece*>(stars->getActor(i));
        need(piece&&MR::isDead(piece)&&!piece->mHostInfo&&piece->mSoundObject&&piece->mModelManager,"real StarPiece pool initialization incomplete");}
    c->phase=Producer::Phase::Prepared;
    OSReport("[native-kuribo-pickup-owner] generation=%llu kuribo=%p result=%p coinHolder=%p coinHost=%p starDirector=%p starHost=%p pools=%d/%d declared=%d/%d\n",
      static_cast<unsigned long long>(c->generation),&p.actor,&r,coins,ch,stars,sh,coins->getObjNum(),stars->getObjNum(),ch->_4,sh->_4);
    return Status::Prepared;
}
bool isGeneratedHost(const NameObj* host){auto* c=byHost(host);if(!c){need(!NativeOriginalStageComposition::requested(),"Unsupported foreign generated host before native dispatch");return false;}current(*c,false);need(!yoshiKind(c->hostKind),"Yoshi item emission has no source authorization");need(c->hostKind!=Producer::HostKind::SupportFlush,"inactive SupportFlush emission is not admitted");return host==&c->actor();}
void preflightCoinAppearance(const NameObj* host){auto* c=byHost(host);need(c,"unbound Coin producer");current(*c);need(c->hostKind!=Producer::HostKind::KickStone,"KickStone has no Coin emission authority");if(c->hostKind==Producer::HostKind::PlantGroup){plantPreflightCoin(*c);return;}need(!c->registry->activeSourceEmission,"Coin emission reentered Plant source dispatch");need(host==&c->actor(),"wrong Coin producer");
    need(c->coinHost==c->coins->findHostInfo(host)&&c->coinHost->_4==1&&!c->coinHost->_8&&!c->coinHost->_C&&!c->generatedCoin,
         "Coin source declaration already used");need(!EventFunction::isStartCometEvent("Dark"),"unexpected Dark event");
    need(c->coins->getDeadMember(),"real Coin pool exhausted before source effects");}
void preflightCoinEmission(const NameObj* host,int count){preflightCoinAppearance(host);need(count==1,"source Kuribo Coin count outside admitted suffix");}
void afterCoinAppearance(Coin& coin){auto* c=byCoin(coin);need(c,"missing producer");current(*c);if(c->hostKind==Producer::HostKind::PlantGroup){plantAfterCoin(*c,coin);return;}
    need(!c->generatedCoin&&c->coins->hasActor(&coin)&&coin.mHostInfo==c->coinHost&&!MR::isDead(&coin)&&c->coinHost->_8==1,
         "Coin did not actually appear from declared pool");c->generatedCoin=&coin;}
void preflightStarAppearance(const NameObj* host){auto* c=byHost(host);need(c,"unbound Star producer");current(*c);if(c->hostKind==Producer::HostKind::KickStone){kickPreflightStar(*c);return;}if(c->hostKind==Producer::HostKind::PlantGroup){plantPreflightStar(*c);return;}need(!c->registry->activeSourceEmission,"Star emission reentered Plant source dispatch");need(host==&c->actor(),"wrong Star producer");
    need(c->starHost==c->stars->findHostInfo(host)&&c->starHost->_4==3&&!c->starHost->_8&&!c->starHost->_C&&!c->launched,
         "Star source declaration already used");need(c->stars->getObjNum()==70&&c->stars->getLivingActorNum()<=67,"real Star pool cannot supply3");}
void preflightStarEmission(const NameObj* host,int count,bool a2,bool a3){preflightStarAppearance(host);auto* c=byHost(host);need(c&&count==((c->hostKind==Producer::HostKind::PlantGroup||c->hostKind==Producer::HostKind::KickStone)?1:3)&&!a2&&!a3,"source Star count/launch branch outside admitted suffix");}
void afterStarLaunch(StarPiece& piece){auto* c=byStar(piece);need(c,"missing Star producer");current(*c);if(c->hostKind==Producer::HostKind::KickStone){kickAfterStar(*c,piece);return;}if(c->hostKind==Producer::HostKind::PlantGroup){plantAfterStar(*c,piece);return;}
    need(c->launched<3&&c->stars->hasActor(&piece)&&piece.mHostInfo==c->starHost&&!MR::isDead(&piece),"Star launch identity/count");
    for(const auto& t:c->tickets)need(t.piece!=&piece,"same real Star member launched twice");c->tickets[c->launched++].piece=&piece;}
void playStarBurst(StarPiece& piece,bool water){auto* c=byStar(piece);need(c,"Star burst owner");current(*c);ticket(*c,piece);cue(*c,water?2:1,&piece);}
namespace {
MarioActor& sourceFollowMario(StarPiece& piece) {
 NativeOriginalStageComposition::requireSourceFollowChildPlayerFrame(&piece);
 auto* holder=MR::getMarioHolder();auto* mario=holder?holder->getMarioActor():nullptr;
 need(mario&&mario->mPlayerMode==PlayerMode_Normal&&mario->getMario(),"Follow actual normal Mario");
 return *mario;
}
void preflightFollowAward(StarPiece& piece,NativeHudData::SceneResult& result) {
 need(!NativeSourceDreamerPlayResult::sourcePadModeIsDreamer(),"Dreamer Follow collection outside normal profile");
 const auto& fields=result.normalPickups;
 need(fields.starCount>=0&&fields.starCount<=999&&fields.oneUpThreshold>=0&&
      fields.oneUpThreshold<=900&&fields.oneUpThreshold%100==0,"Follow actual stage count/one-up state");
 const auto next=Detail::applyStarDelta(fields.starCount,fields.oneUpThreshold,1);
 if(next.oneUp){
  auto* layout=MR::getGameSceneLayoutHolder();
  auto* system=SingletonHolder<GameSystem>::get();
  auto* objects=system&&system->mSceneController?system->mSceneController->getSceneObjHolder():nullptr;
  need(layout&&objects&&objects->getObj(SceneObj_GameSceneLayoutHolder)==layout&&
       layout->mOneUpBoard&&layout->mOneUpBoard->mLayoutManager,"actual initialized OneUpBoard before counter/sound effects");
  need(GameDataFunction::getPlayerLeft()>=0,"actual lives owner before one-up effects");
 }
}
}
void preflightStarInit(StarPiece& piece){
 if(NativeOriginalStageComposition::sourceFollowChildInitializing(&piece)){
  need(!piece.mHostInfo&&piece.mGroupType==StarPiece::groupType_noGroup&&!piece.mFlags.isLaunched,"Follow real new child is not a pool/host ticket");
  need(!EventFunction::isStartCometEvent("Purple"),"Purple Follow child color profile not adopted");
  auto* resource=MR::createAndAddResourceHolder("StarPiece.arc");need(resource,"original Follow StarPiece resource absent");
  const char* tables[]={"InitActor.bcsv","InitSensor.bcsv","InitCollision.bcsv","InitSwitch.bcsv","InitScale.bcsv","ActorParam.bcsv",
    "ActionFlagCtrl.bcsv","PadAndCameraCtrl.bcsv","ActionScreenBlurCtrl.bcsv","ActorHitReactionCtrl.bcsv","ItemGenerator.bcsv","ActionBgmCtrl.bcsv","ActionFootPrintCtrl.bcsv"};
  for(const char* name:tables)need(!MR::isExistFileInArc(resource,"%s",name),"unexpected Follow StarPiece ActorInfo table");
  return;
 }
 if(NativeCompositionStarPool::requested()){
    NativeCompositionStarPool::preflightMember(piece);
    need(!EventFunction::isStartCometEvent("Purple"),"Purple color profile not adopted");
    auto* resource=MR::createAndAddResourceHolder("StarPiece.arc");need(resource,"original StarPiece archive not mounted");
    const char* tables[]={"InitActor.bcsv","InitSensor.bcsv","InitCollision.bcsv","InitSwitch.bcsv","InitScale.bcsv","ActorParam.bcsv",
       "ActionFlagCtrl.bcsv","PadAndCameraCtrl.bcsv","ActionScreenBlurCtrl.bcsv","ActorHitReactionCtrl.bcsv","ItemGenerator.bcsv","ActionBgmCtrl.bcsv","ActionFootPrintCtrl.bcsv"};
    for(const char* name:tables)need(!MR::isExistFileInArc(resource,"%s",name),"unexpected StarPiece ActorInfo table");
    return;
}
auto* c=context();need(c&&c->phase==Producer::Phase::Preparing,"unadopted Star initialization");current(*c,false);
    need(!piece.mHostInfo&&piece.mGroupType==StarPiece::groupType_noGroup,"only unassigned real pool members admitted");
    need(!EventFunction::isStartCometEvent("Purple"),"Purple color profile not adopted");
    auto* resource=MR::createAndAddResourceHolder("StarPiece.arc");need(resource,"original StarPiece archive not mounted");
    const char* tables[]={"InitActor.bcsv","InitSensor.bcsv","InitCollision.bcsv","InitSwitch.bcsv","InitScale.bcsv","ActorParam.bcsv",
       "ActionFlagCtrl.bcsv","PadAndCameraCtrl.bcsv","ActionScreenBlurCtrl.bcsv","ActorHitReactionCtrl.bcsv","ItemGenerator.bcsv","ActionBgmCtrl.bcsv","ActionFootPrintCtrl.bcsv"};
    for(const char* name:tables)need(!MR::isExistFileInArc(resource,"%s",name),"unexpected StarPiece ActorInfo table");}
void refuseStarShooting(){if(std::getenv("PETARI_DIAG_PLACEMENT"))return;need(false,"StarPiece shooting/Gift outside normal generated-pickup profile");}
void preflightStarPointer(StarPiece& piece,const int* port){
 if(std::getenv("PETARI_DIAG_PLACEMENT"))return;
 if(NativeOriginalStageComposition::sourceFollowChildCurrent(&piece)){
  sourceFollowMario(piece);
  need(port&&*port==WPAD_CHAN0,"Follow second-player pointer branch not adopted");return;
 }
 auto* c=byStar(piece);need(c,"unadopted Star pointer");current(*c);ticket(*c,piece);
    need(port&&*port==WPAD_CHAN0,"second-player pointer branch outside this normal-avatar profile");}
void preflightStarMessage(StarPiece& piece,HitSensor* sender,HitSensor* receiver){
 if(std::getenv("PETARI_DIAG_PLACEMENT"))return;
 if(NativeOriginalStageComposition::sourceFollowChildCurrent(&piece)){
  auto& mario=sourceFollowMario(piece);
  need(sender&&sender==mario.getSensor("dummy")&&sender->mHost==&mario&&sender->mType==ATYPE_PLAYER,"Follow actual Mario ItemGet sender");
  need(receiver&&receiver==piece.getSensor("body")&&receiver->mHost==&piece&&receiver->isValid()&&receiver->mType==ATYPE_STAR_PIECE,"Follow actual ItemGet receiver");
  return; // Native/G2 source Nerve/delay predicates still decide the ordinary result.
 }
 auto* c=byStar(piece);need(c,"unadopted Star message");current(*c);ticket(*c,piece);
    need(sender&&sender==c->mario().getSensor("dummy")&&sender->mHost==&c->mario()&&sender->mType==ATYPE_PLAYER,"Star actual Mario dummy provenance");
    need(receiver&&receiver==piece.getSensor("body")&&receiver->mHost==&piece&&receiver->isValid()&&receiver->mType==ATYPE_STAR_PIECE,"Star actual receiver provenance");}
bool getStarAtSource(StarPiece& piece){
 if(std::getenv("PETARI_DIAG_PLACEMENT"))return MR::gotByPlayer();
 if(NativeOriginalStageComposition::tryBeginSourceFollowStarTouch(piece)){
  auto* owner=registry();need(owner&&owner->composition&&!owner->activeFollowStar&&
    !owner->activeCoin&&!owner->activeStar&&!owner->activePlaced&&!owner->pendingPlaced&&!owner->activeSourceEmission,"Follow source transaction overlap");
  auto& result=actualResult();preflightFollowAward(piece,result);
  need(&owner->result==&result&&NativeOriginalStageComposition::sourceFollowStarTouchExecuting()==&piece,"Follow actual shared result/activation");
  owner->activeFollowStar=&piece;owner->followAwardEntered=false;
  const bool got=MR::gotByPlayer();
  need(owner->activeFollowStar==&piece&&owner->followAwardEntered==got,"Follow native award suffix result mismatch");
  NativeOriginalStageComposition::finishSourceFollowStarTouch(piece,got);
  owner->activeFollowStar=nullptr;owner->followAwardEntered=false;totals(*owner);return got;
 }
 beginStarTouch(piece);const bool got=MR::gotByPlayer();endStarTouch(piece);return got;
}
void beginStarTouch(StarPiece& piece){auto* c=byStar(piece);need(c,"unadopted Star touch");current(*c);auto& t=ticket(*c,piece);
    need(!t.claimed&&!c->authorizedStar&&c->starAwards<(c->hostKind==Producer::HostKind::KickStone?1u:3u)&&!MR::isDead(&piece),"duplicate/concurrent Star pickup");
    need(!c->registry->activeStar&&!c->registry->activeFollowStar&&!c->registry->activeSourceEmission,"concurrent source Star transaction/emission");c->registry->activeStar=c;c->authorizedStar=&piece;c->starAwardExecuted=false;}
void endStarTouch(StarPiece& piece){auto* c=byStar(piece);need(c,"lost Star owner");current(*c);auto& t=ticket(*c,piece);
    need(c->authorizedStar==&piece&&c->starAwardExecuted,"Star source did not execute actual stage award");t.claimed=true;
    need(c->registry->activeStar==c,"wrong source Star transaction");c->registry->activeStar=nullptr;c->authorizedStar=nullptr;c->starAwardExecuted=false;totals(*c->registry);}
int getStarCount(const ScenePlayingResult& expected){auto& r=actualResult(&expected);need(r.normalPickups.starCount>=0&&r.normalPickups.starCount<=999,"invalid source stage star field");return r.normalPickups.starCount;}
void addStarCount(ScenePlayingResult& expected,int delta){auto& r=actualResult(&expected);if(std::getenv("PETARI_DIAG_PLACEMENT")){r.normalPickups.starCount+=delta;std::fprintf(stderr,"[diag-star] compteur +%d\n",delta);return;}auto* owner=registry();
 if(owner&&owner->activeFollowStar){
  auto* piece=owner->activeFollowStar;
  need(delta==1&&!owner->followAwardEntered&&NativeOriginalStageComposition::sourceFollowStarTouchExecuting()==piece&&
       !owner->activeCoin&&!owner->activeStar&&!owner->activePlaced&&!owner->pendingPlaced&&!owner->activeSourceEmission,"duplicate/reentrant Follow counter entry");
  preflightFollowAward(*piece,r);need(SourceFollowPolicy::enterCounter(owner->followAwardEntered),"duplicate Follow counter before effects"); // Before the first native counter/one-up effect.
  auto& fields=r.normalPickups;const int before=fields.starCount;
  const auto value=Detail::applyStarDelta(fields.starCount,fields.oneUpThreshold,delta);
  fields.starCount=value.count;fields.oneUpThreshold=value.threshold;
  owner->followContribution=SourceFollowPolicy::contribution(owner->followContribution);
  if(value.oneUp){MR::requestOneUp();GameDataFunction::addPlayerLeft(1);}
  NativeOriginalStageComposition::markSourceFollowStarAward(r,*piece);
  OSReport("[native-follow-star-award] generation=%llu piece=%p count=%d->%d threshold=%d oneUp=%d contributionSaturated=%u\n",
    static_cast<unsigned long long>(owner->generation),piece,before,fields.starCount,fields.oneUpThreshold,value.oneUp,owner->followContribution);
  return;
 }
 auto* c=owner?owner->activeStar:nullptr;need(c,"Star award without exact Context");current(*c);
    need(delta==1&&c->authorizedStar&&!c->starAwardExecuted,"unadopted Star increment/debit/caller");auto& t=ticket(*c,*c->authorizedStar);need(!t.claimed,"duplicate Star award");
    auto& s=r.normalPickups;need(s.starCount>=0&&s.starCount<=999&&s.oneUpThreshold>=0&&s.oneUpThreshold<=900&&s.oneUpThreshold%100==0,"invalid stage star/threshold state");
    const int before=s.starCount;const auto value=Detail::applyStarDelta(s.starCount,s.oneUpThreshold,delta);s.starCount=value.count;s.oneUpThreshold=value.threshold;
    if(value.oneUp){MR::requestOneUp();GameDataFunction::addPlayerLeft(1);}
    c->starAwardExecuted=true;++c->starAwards;
    OSReport("[native-kuribo-star-award] generation=%llu entryCalls=%llu piece=%p host=%p result=%p count=%d->%d threshold=%d oneUp=%d accepted=%u\n",
       static_cast<unsigned long long>(c->generation),c->entryCalls,c->authorizedStar,c->starHost,&r,before,s.starCount,s.oneUpThreshold,value.oneUp,c->starAwards);}
Route requestGeneratedCoin(Coin& coin,HitSensor* sender,HitSensor* receiver,const Nerve& got){auto* c=byCoin(coin);if(!c||coin.mHostInfo!=c->coinHost)return Route::NotGenerated;
    current(*c);if(c->hostKind==Producer::HostKind::PlantGroup)return plantGetCoin(*c,coin,sender,receiver,got);need(c->generatedCoin==&coin&&c->coins->hasActor(&coin),"get was not exact generated member");
    need(sender&&sender==c->mario().getSensor("dummy")&&sender->mHost==&c->mario()&&sender->mType==ATYPE_PLAYER,"actual Mario dummy provenance");
    need(receiver&&receiver==coin.getSensor("coin")&&receiver->mHost==&coin&&receiver->mType==ATYPE_COIN&&receiver->isValid(),"actual Coin receiver provenance");
    need(!MR::isDead(&coin)&&!coin.mIsPurpleCoin&&!coin.mIsNeedBubble&&coin.mFlashCtrl&&coin.mHostInfo->mHostActor==&c->actor()
        &&coin.mHostInfo->_4==1&&coin.mHostInfo->_8==1&&!coin.mHostInfo->_C&&!c->coinRequests&&!c->coinAccepted&&!c->coinAwards&&!c->authorizedCoin,"generated pickup state/duplicate");
    need(!c->registry->activeCoin&&!c->registry->activePlaced&&!c->registry->activeSourceEmission,"concurrent source Coin transaction/emission");c->registry->activeCoin=c;verifyCue(*c,0);++c->coinRequests;c->authorizedCoin=&coin;coin.noticeGetCoin();need(c->coinAwards==1,"real notice route did not execute award");c->authorizedCoin=nullptr;need(c->registry->activeCoin==c,"wrong source Coin transaction");c->registry->activeCoin=nullptr;totals(*c->registry);
    MR::emitEffect(&coin,"CoinGet");coin.mFlashCtrl->end();coin.setNerve(&got);coin.kill();++c->coinAccepted;
    OSReport("[native-kuribo-coin-get] generation=%llu entryCalls=%llu coin=%p producer=%p host=%p requests=%u accepted=%u awards=%u declared=%d appeared=%d collected=%u dead=%d\n",
      static_cast<unsigned long long>(c->generation),c->entryCalls,&coin,&c->actor(),c->coinHost,c->coinRequests,c->coinAccepted,c->coinAwards,c->coinHost->_4,c->coinHost->_8,c->coinHost->_C,MR::isDead(&coin));
    return Route::Accepted;}
Route noticeGeneratedCoin(Coin& coin){auto* c=byCoin(coin);if(!c||coin.mHostInfo!=c->coinHost)return Route::NotGenerated;current(*c);if(c->hostKind==Producer::HostKind::PlantGroup)return plantNoticeCoin(*c,coin);
    need(c->generatedCoin==&coin&&c->registry->activeCoin==c&&!c->registry->activePlaced&&c->authorizedCoin==&coin&&c->coinRequests==1&&!c->coinAwards&&!coin.mHostInfo->_C,"unauthorized/duplicate generated notice");
    verifyCue(*c,0);need(c->result.mCoinNum>=0&&c->result.mCoinNum<=999,"real coin count outside source bounds");const int before=c->result.mCoinNum;
    c->result.mCoinNum=before<999?before+1:999;MR::incPlayerLife(1);++c->coinAwards;cue(*c,0);++coin.mHostInfo->_C;
    need(MR::getCoinNum()==c->result.mCoinNum,"HUD getter not same Coin owner");
    OSReport("[native-kuribo-coin-award] generation=%llu entryCalls=%llu result=%p coin=%p count=%d->%d\n",
      static_cast<unsigned long long>(c->generation),c->entryCalls,&c->result,&coin,before,c->result.mCoinNum);return Route::Accepted;}
}

namespace NativeKuriboPickups {
CoinReadStatus readCoinAccounting(unsigned long long expectedGeneration,CoinAccounting& out) {
    // This function is called only by the scene-owner after-list publisher.
    // Do not use context()/current(): they traverse SDK before an expected-epoch gate,
    // and current() updates the last callback's entryCalls through inputReady.
    const auto before=NativeMarioFixture::observeLifecycle();
    if(!expectedGeneration||!before.stable||before.generation!=expectedGeneration
       ||!before.actorPresent||!before.init2Returned||!before.startReturned||!before.controlCalls)
        return CoinReadStatus::WrongEpoch;
    const char* enabled=std::getenv("PETARI_NATIVE_ORIGINAL_KURIBO");
    if(!enabled||std::strcmp(enabled,"1")||!inProfile())return CoinReadStatus::WrongProfile;
    auto* system=SingletonHolder<GameSystem>::get();
    if(!system||!system->mSceneController||!system->mSceneController->isExistSceneObjHolder())return CoinReadStatus::WrongOwner;
    auto* objects=system->mSceneController->getSceneObjHolder();
    if(!objects||objects->isExist(SceneObj_35))return CoinReadStatus::WrongOwner;
    auto* base=static_cast<ScenePlayingResult*>(objects->getObj(SceneObj_ScenePlayingResult));
    if(!base)return CoinReadStatus::WrongOwner;
    auto& result=*static_cast<NativeHudData::SceneResult*>(base);
    if(&result.g2!=&NativeHudData::currentStageFields()
       ||!MR::isEqualStageName("IslandFleetGalaxy")||MR::getCurrentScenarioNo()!=1||result.g2.padMode!=0)
        return CoinReadStatus::WrongProfile;
    auto* owner=result.normalPickups.context;
    if(!owner||owner->composition||owner->size!=1)return CoinReadStatus::WrongProfile;auto* c=owner->entries[0];
    if(!c||c->phase!=Producer::Phase::Prepared)return CoinReadStatus::NotPrepared;
    if(c->hostKind!=Producer::HostKind::KuriboNative||!c->profile)return CoinReadStatus::WrongProfile;
    if(c->generation!=expectedGeneration)return CoinReadStatus::WrongEpoch;
    // No borrowed Profile/actor/pool is touched until the real current result/epoch is established.
    if(&c->result!=&result||c->profile->generation!=expectedGeneration)return CoinReadStatus::WrongOwner;
    auto* marioHolder=MR::getMarioHolder();
    if(MR::getStageDataHolder()!=&c->root()||!marioHolder||marioHolder->getMarioActor()!=&c->mario()
       ||!MR::isPlayerElementModeNormal()||c->profile->actor.mNativeG2Profile!=c->profile)
        return CoinReadStatus::WrongOwner;
    if(!c->coins||!c->stars||MR::getCoinHolder()!=c->coins||MR::getStarPieceDirector()!=c->stars
       ||!c->coinHost||c->coins->findHostInfo(&c->actor())!=c->coinHost
       ||c->coinHost->mHostActor!=&c->actor())return CoinReadStatus::WrongOwner;
    if(c->generatedCoin&&(!c->coins->hasActor(c->generatedCoin)||c->generatedCoin->mHostInfo!=c->coinHost))
        return CoinReadStatus::WrongOwner;
    CoinAccounting value;
    value.generation=before.generation;value.controlCalls=before.controlCalls;
    value.stageCount=result.mCoinNum;value.hudCount=MR::getCoinNum();
    value.generatedRequests=c->coinRequests;value.generatedAccepted=c->coinAccepted;value.generatedAwards=c->coinAwards;
    value.hostDeclared=c->coinHost->_4;value.hostAppeared=c->coinHost->_8;value.hostCollected=c->coinHost->_C;
    value.generatedCoinPresent=c->generatedCoin!=nullptr;
    value.generatedCoinDead=c->generatedCoin&&MR::isDead(c->generatedCoin);
    // kill disconnects an actor; it does not destroy the same-generation scene-owned Profile.
    value.producerDead=MR::isDead(&c->actor());
    if(!Detail::validCoinAccounting(value))return CoinReadStatus::Inconsistent;
    const auto after=NativeMarioFixture::observeLifecycle();
    if(!after.stable||after.generation!=before.generation||after.controlCalls!=before.controlCalls
       ||after.phase!=before.phase||!after.actorPresent||!after.init2Returned||!after.startReturned)
        return CoinReadStatus::WrongEpoch;
    out=value;
    return CoinReadStatus::Ready;
}
}

namespace NativeTakoboRewards {
Status begin(NativeOriginalTakobo::Profile& p,NativeHudData::SceneResult& r){
 using namespace NativeKuriboPickups;
 if(!NativeOriginalStageComposition::requested())return Status::WrongPhase;
 if(NativeOriginalStageComposition::sourceScenarioTakoboProfileCurrent(&p)){
  auto* c=byHost(&p.actor);need(c&&scenarioKind(c->hostKind)&&scenarioIdentity(*c)&&c->takobo==&p&&c->phase==Producer::Phase::Preparing,"Scenario declarations require the already-reserved exact producer");
  current(*c,false);need(!c->coins->findHostInfo(&p.actor)&&!c->stars->findHostInfo(&p.actor),"Scenario declarations must be new actual native hosts");return Status::Preparing;
 }
 p.requireCurrent("prepare actual generated Takobo Context");
 const auto life=NativeMarioFixture::observeLifecycle();if(!life.stable||!p.generation||life.generation!=p.generation)return Status::WrongEpoch;
 if(&actualResult(&r)!=&r)return Status::WrongOwner;
 auto* existing=registry();if(existing&&(!existing->composition||byHost(&p.actor)))return Status::AlreadyPrepared;
 auto* stars=MR::getStarPieceDirector();if(!stars||stars->getObjNum()!=70)return Status::WrongPool;
 for(int i=0;i<70;++i){auto* a=static_cast<StarPiece*>(stars->getActor(i));if(!a||!MR::isDead(a)||a->mHostInfo||!a->mModelManager||!a->mSoundObject)return Status::WrongPool;}
 if(r.mCoinNum!=0||r.normalPickups.starCount!=0||r.normalPickups.oneUpThreshold!=0)return Status::WrongPhase;
 auto* owner=existing?existing:new Context(r,p.generation,true);if(!owner)return Status::MissingResource;
 if(existing){need(owner->generation==p.generation&&owner->messages.owner==p.scene.owner&&owner->messages.epoch==p.scene.epoch&&!owner->pendingPlaced,"existing placed registry owner/epoch/pending changed");totals(*owner);}else owner->messages=p.scene;
 auto* c=new Producer(p,r);if(!c){if(!existing)delete owner;return Status::MissingResource;}
 append(*owner,*c);c->stars=stars;r.normalPickups.context=owner;
 c->actionArchive=MR::mountArchive("/AudioRes/Info/ActionSound.arc",nullptr);
 need(c->actionArchive,"actual original ActionSound archive missing");
 void* bytes=c->actionArchive->getResource("ActionSound.bcsv");need(bytes&&c->actionTable.attach(bytes),"actual ActionSound member missing");
 readCue(*c,0,"Coin","SyCoin",3029,2,"SE_SY_COIN");
 readCue(*c,1,"StarPiece","OjStarPieceBurst",3351,0,"SE_OJ_STAR_PIECE_BURST");
 readCue(*c,2,"StarPiece","OjStarPieceBurstW",3352,0,"SE_OJ_STAR_PIECE_BURST_W");
 return Status::Preparing;
}
Status finish(NativeOriginalTakobo::Profile& p){
 using namespace NativeKuriboPickups;
 if(NativeOriginalStageComposition::sourceScenarioTakoboProfileCurrent(&p)){
  auto* c=byHost(&p.actor);need(c&&scenarioKind(c->hostKind)&&scenarioIdentity(*c)&&c->takobo==&p&&c->phase==Producer::Phase::Preparing,"Scenario declaration finish requires reserved producer");
  auto* ch=c->coins->findHostInfo(&p.actor);auto* sh=c->stars->findHostInfo(&p.actor);
  need(ch&&ch->mHostActor==&p.actor&&ch->_4==1&&!ch->_8&&!ch->_C&&sh&&sh->mObj==&p.actor&&sh->_4==3&&!sh->_8&&!sh->_C,"Scenario actual source1/3 declarations");
  c->coinHost=ch;c->starHost=sh;c->phase=Producer::Phase::Prepared;current(*c,false);return Status::Prepared;
 }
 // The real CoinHolder may have been created lazily inside declareCoin. It is now published.
 auto& r=actualResult();auto* c=byHost(&p.actor);
 if(!c||c->hostKind!=Producer::HostKind::Takobo160||c->takobo!=&p||c->phase!=Producer::Phase::Preparing)return Status::WrongPhase;
 p.requireCurrent("finish actual generated Takobo Context");
 auto* coins=MR::getCoinHolder();auto* stars=MR::getStarPieceDirector();
 if(!coins||!stars||stars!=c->stars||coins->getObjNum()!=32||stars->getObjNum()!=70)return Status::WrongPool;
 auto* ch=coins->findHostInfo(&p.actor);auto* sh=stars->findHostInfo(&p.actor);
 if(!ch||ch->mHostActor!=&p.actor||ch->_4!=1||ch->_8||ch->_C||!sh||sh->mObj!=&p.actor||sh->_4!=3||sh->_8||sh->_C)return Status::WrongDeclaration;
 for(int i=0;i<32;++i){auto* a=static_cast<Coin*>(coins->getActor(i));if(!a||!MR::isDead(a)||a->mHostInfo||!a->mModelManager||!a->mSoundObject||!a->mFlashCtrl)return Status::WrongPool;}
 c->coins=coins;c->coinHost=ch;c->starHost=sh;c->phase=Producer::Phase::Prepared;current(*c,false);
 OSReport("[native-stage-takobo-pickup-owner] generation=%llu actor=%p result=%p coinHolder=%p coinHost=%p starDirector=%p starHost=%p actualPools=32/70 declared=1/3 noCounterReset=1\n",p.generation,&p.actor,&r,coins,ch,stars,sh);
 return Status::Prepared;
}
void requireCoin(const Coin& coin,CoinOperation op){if(std::getenv("PETARI_DIAG_PLACEMENT"))return;
 using namespace NativeKuriboPickups;
 auto* selected=byCoin(coin);need(selected,"Unsupported foreign Coin before dispatch");current(*selected,true);auto& c=*selected;if(c.hostKind==Producer::HostKind::PlantGroup){plantCoinBoundary(c,coin,op);return;}
 need(c.phase==Producer::Phase::Prepared&&c.coins&&c.coinHost&&c.coins->hasActor(&coin)&&coin.mHostInfo==c.coinHost&&coin.mHostInfo->mHostActor==&c.actor(),"Unsupported placed/foreign Coin before dispatch");
 need(!coin.mIsPurpleCoin&&!coin.mIsNeedBubble&&coin.mModelManager&&coin.mSoundObject&&coin.mFlashCtrl,"exact generated normal Coin required");
 switch(op){
 case CoinOperation::Appearance:need(!c.generatedCoin&&c.coinHost->_4==1&&!c.coinHost->_8&&!c.coinHost->_C,"duplicate generated Coin appearance");break;
 case CoinOperation::Get:need(c.generatedCoin==&coin&&!MR::isDead(&coin),"Get must be exact recorded living generated Coin");break;
 case CoinOperation::Notice:need(c.generatedCoin==&coin&&c.authorizedCoin==&coin,"Notice must be real authorized generated transaction");break;
 default:need(false,"unqualified Coin operation");
 }
}
}

namespace NativeCompositionGenerated {
namespace {
using namespace NativeKuriboPickups;
Producer& findProfile(const NativeOriginalKuribo::Profile* p){
 auto* owner=registry();need(owner&&owner->composition,"actual generated scene registry required before Profile borrow");
 for(unsigned i=0;i<owner->size;++i)if(owner->entries[i]->profile==p&&p){auto& h=*owner->entries[i];need(h.registry==owner&&h.phase!=Producer::Phase::Invalidated,"stale producer reservation");return h;}
 need(false,"unreserved actual Kuribo Profile");return *owner->entries[0];
}
}
void requireKuriboProfile(const NativeOriginalKuribo::Profile* p){
 auto& h=findProfile(p); // scene thread/gen/messages checked before any Profile read
 need(h.profile==p&&!h.takobo,"wrong typed Kuribo producer");
 // Do not call current(): Profile.checkCurrent invokes this guard.
 need(p->generation==h.generation&&p->actor.mNativeG2Profile==p&&&p->actor==h.key,"exact current Kuribo actor/Profile");
}
void requireKuriboActor(const Kuribo* a){
 auto* owner=registry();need(owner&&owner->composition,"actual registry before actor/Profile borrow");
 Producer* found=nullptr;for(unsigned i=0;i<owner->size;++i)if(owner->entries[i]->key==a)found=owner->entries[i];
 need(found&&found->profile&&!found->takobo,"foreign composition Kuribo actor");requireKuriboProfile(found->profile);
}
void preflightKuriboReservation(int placementId){
 auto* owner=registry();need(owner&&owner->composition&&sourceProducerCount(*owner,false)<5&&!owner->activeCoin&&!owner->activeStar&&!owner->activeFollowStar&&!owner->activeSourceEmission,"actual available producer reservation before Profile effects");
 need(placementId==59||placementId==90||placementId==100||placementId==102,"foreign source Kuribo tuple");
 for(unsigned i=0;i<owner->size;++i)need(owner->entries[i]->hostKind!=Producer::HostKind::KuriboNative||owner->entries[i]->sourceId!=placementId,"duplicate Kuribo role/source tuple before Profile effects");
}
void reserveKuribo(NativeOriginalKuribo::Profile& p,int placementId){
 auto* owner=registry();need(owner&&owner->composition&&!owner->activeCoin&&!owner->activeStar&&!owner->activeFollowStar&&!owner->activeSourceEmission,"actual idle registry before new declarations");
 const auto life=NativeMarioFixture::observeLifecycle();need(life.stable&&life.generation==owner->generation&&p.generation==owner->generation,"producer generation changed");
 need(p.actor.mNativeG2Profile==&p&&!p.actor.mModelManager&&p.resources,"actual bound uninitialized Kuribo Profile required");
 need(placementId==59||placementId==90||placementId==100||placementId==102,"foreign source Kuribo tuple");
 for(unsigned i=0;i<owner->size;++i)need(owner->entries[i]->hostKind!=Producer::HostKind::KuriboNative||owner->entries[i]->sourceId!=placementId,"duplicate Kuribo role/source tuple before declaration");
 auto* h=new Producer(p,owner->result);need(h,"producer reservation allocation");h->sourceId=placementId;h->messages=owner->messages;h->coins=MR::getCoinHolder();h->stars=MR::getStarPieceDirector();
 need(h->coins&&h->stars&&h->coins->getObjNum()==32&&h->stars->getObjNum()==70,"shared actual pools32/70 required");
 auto* audio=owner->entries[0];
 if(audio&&(audio->hostKind==Producer::HostKind::SupportFlush||yoshiKind(audio->hostKind))){audio=nullptr;for(unsigned i=0;i<owner->size;++i){auto* candidate=owner->entries[i];if(candidate->hostKind!=Producer::HostKind::SupportFlush&&!yoshiKind(candidate->hostKind)&&candidate->phase==Producer::Phase::Prepared&&candidate->actionArchive){audio=candidate;break;}}}
 need(audio&&audio->phase==Producer::Phase::Prepared&&audio->actionArchive,"actual shared pickup ActionSound owner not prepared");
 h->actionArchive=audio->actionArchive;for(unsigned i=0;i<3;++i)h->cues[i]=audio->cues[i];
 append(*owner,*h);
}
void sealKuribo(NativeOriginalKuribo::Profile& p){
 auto& h=findProfile(&p);requireKuriboProfile(&p);need(h.phase==Producer::Phase::Preparing,"duplicate producer seal");
 need(MR::getCoinHolder()==h.coins&&MR::getStarPieceDirector()==h.stars,"shared pool identity changed");
 auto* coin=h.coins->findHostInfo(&p.actor);auto* star=h.stars->findHostInfo(&p.actor);
 need(coin&&coin->mHostActor==&p.actor&&coin->_4==1&&!coin->_8&&!coin->_C&&star&&star->mObj==&p.actor&&star->_4==3&&!star->_8&&!star->_C,"real per-producer native declarations1/3 missing");
 for(unsigned i=0;i<h.registry->size;++i){auto* other=h.registry->entries[i];if(other!=&h)need(other->coinHost!=coin&&other->starHost!=star,"native host record collision");}
 h.coinHost=coin;h.starHost=star;h.phase=Producer::Phase::Prepared;current(h,false);
 OSReport("[native-composition-generated-host] generation=%llu host=%p profile=%p sourceId=%d reservations=%u/5 nativePools=32/70 declared=1/3\n",h.generation,&p.actor,&p,h.sourceId,h.registry->size);
}
}

namespace NativeCompositionPlacedCoin {
namespace {
using namespace NativeKuriboPickups;
Context& composition(bool create=false){
 need(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"placed Coin owner/thread phase before token/SDK reads");
 need(NativeOriginalStageComposition::requested(),"placed Coin exact composition profile");
 auto& result=actualResult();auto* c=registry();
 if(!c&&create){
  const auto life=NativeMarioFixture::observeLifecycle();need(life.stable&&life.generation,"actual generation before placed registry allocation");
  auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken token;
  need(objects&&objects->mMessageHolder&&NativeSceneMessages::sceneToken(*objects->mMessageHolder,token)==NativeSceneMessages::Status::Ok&&token.epoch,"actual scene message token before placed registry");
  need(!result.mCoinNum&&!result.normalPickups.starCount&&!result.normalPickups.oneUpThreshold,"fresh source totals before first native producer");
  auto& support=NativeOriginalStageComposition::requireSourceSupportPlayOwner();need(NativeOriginalStageComposition::sourceSupportBorrowValid(&support,token)&&!support.active(),"normal actual Support owner before placed registry");
  c=new Context(result,life.generation,true);need(c,"scene-owned placed registry allocation");c->messages=token;result.normalPickups.context=c;
 }
 need(c&&c->composition&&!c->activeFollowStar,"placed Coin scene registry absent or busy Follow award");totals(*c);return *c;
}
PlacedCoin* find(Context& c,const Coin& actor){for(auto& p:c.placed)if(p.actor==&actor&&p.phase!=PlacedCoin::Phase::Empty)return &p;return nullptr;}
PlacedCoin& bound(Context& c,const Coin& actor){
 auto* p=find(c,actor);need(p,"unreserved placed Coin identity");
 need(p->owner&&p->row.isValid()&&p->tuple<31,"placed owner/tuple lifetime");
 BindingFields f;need(inspect(*p->owner,p->row,f)==BindingStatus::Qualified&&f.tupleIndex==p->tuple,"placed actual source tuple changed");
 return *p;
}
void hostCurrent(Context& c,PlacedCoin& p){
 need(p.actor&&p.host&&p.phase>=PlacedCoin::Phase::Declared,"placed native declaration not complete");
 auto* holder=MR::getCoinHolder();need(holder&&holder->getObjNum()==32&&!holder->hasActor(p.actor)&&holder->findHostInfo(p.actor)==p.host&&p.actor->mHostInfo==p.host&&p.host->mHostActor==p.actor&&p.host->_4==1,"actual self-host record/pool identity changed");
 need(p.host->_8>=0&&p.host->_C==p.awards&&p.awards<=1&&p.requests<=1&&p.accepted<=1,"placed source record/ledger counters changed");
 for(unsigned i=0;i<c.size;++i)need(c.entries[i]->coinHost!=p.host&&c.entries[i]->key!=p.actor,"placed self-host aliases generated producer");
 for(const auto& other:c.placed)if(&other!=&p&&other.host)need(other.host!=p.host&&other.actor!=p.actor,"placed self-host collision");
}
void initialized(Context& c,PlacedCoin& p){
 hostCurrent(c,p);need(p.phase>=PlacedCoin::Phase::Core&&p.actualGot&&p.poseConfigured&&p.sourceD3&&p.actor->mModelManager&&p.actor->mSoundObject&&p.actor->mFlashCtrl&&p.actor->mBinder&&!p.actor->mIsPurpleCoin&&!p.actor->mIsNeedBubble&&!p.actor->mAirBubble,"placed actual fallback/pose components not initialized");
}
MarioActor& currentMario(Context& c){
 const auto life=NativeMarioFixture::observeLifecycle();need(life.stable&&life.generation==c.generation&&life.init2Returned&&life.startReturned&&life.actorPresent,"placed pickup before actual Mario start");
 auto* holder=MR::getMarioHolder();auto* actor=holder?holder->getMarioActor():nullptr;unsigned long long calls=0;
 need(actor&&MR::isPlayerElementModeNormal()&&NativeMarioFixture::inputReady(actor,&calls),"placed actual normal Mario/input owner");return *actor;
}
void prepareCue(Context& c){
 if(c.placedAudioArchive)return;
 c.placedAudioArchive=MR::mountArchive("/AudioRes/Info/ActionSound.arc",nullptr);need(c.placedAudioArchive,"original ActionSound archive absent");
 void* bytes=c.placedAudioArchive->getResource("ActionSound.bcsv");need(bytes&&c.placedAudioTable.attach(bytes),"actual ActionSound table absent");
 Detail::CueRow row;need(Detail::readActionCue(c.placedAudioTable,"Coin","SyCoin",3029,2,"SE_SY_COIN",row)==Detail::CueStatus::Matched,"placed native Coin action cue changed");
 auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();need(converter,"actual sound converter absent");
 c.placedCoinCue.label=row.label;c.placedCoinCue.type=row.type;c.placedCoinCue.id=converter->getSoundID(row.label);need(static_cast<u32>(c.placedCoinCue.id)!=0xffffffffu,"placed original cue unresolved");
}
const Cue& checkedCue(Context& c){
 need(c.placedAudioArchive&&c.placedCoinCue.label&&c.placedCoinCue.type==2,"placed source cue not prepared");auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();need(converter&&static_cast<u32>(converter->getSoundID(c.placedCoinCue.label))==static_cast<u32>(c.placedCoinCue.id),"placed converter/cue identity changed");return c.placedCoinCue;
}
}
void beginPlacement(const PlacementInfoOrdered& queue,const JMapInfoIter& row,const char* japaneseName){
 auto& c=composition(true);need(!c.pendingPlaced&&!c.activeCoin&&!c.activePlaced&&!c.activeStar&&!c.activeFollowStar&&!c.activeSourceEmission,"placed factory scope reentrance");
 auto* root=MR::getStageDataHolder();need(root,"actual published SDH before factory scope");
 auto* owner=root->findPlacedStageDataHolder(row);need(owner,"actual row owner/ranges before factory");
 BindingFields f;need(inspect(*owner,row,f)==BindingStatus::Qualified&&f.tupleIndex<31,"unqualified original placed Coin tuple before creator");
 need(&queue==(f.commonInitialization?root->_100:root->_108),"placed source normal queue/phase mismatch");
 bool present=false;for(unsigned i=0;i<queue.mIndexCount;++i)if(queue.mIndexArray[i].mInfoIter.mInfo==row.mInfo&&queue.mIndexArray[i].mInfoIter.mIndex==row.mIndex)present=true;
 need(present&&japaneseName&&*japaneseName,"actual queue iterator/JP name missing before creator");
 need(root->getJapaneseObjectName("Coin")&&std::strcmp(root->getJapaneseObjectName("Coin"),japaneseName)==0,"native Japanese object-name provenance");
 auto& p=c.placed[f.tupleIndex];need(p.phase==PlacedCoin::Phase::Empty,"duplicate source placed reservation");
 prepareCue(c);p.owner=owner;p.row=row;p.queue=&queue;p.japaneseName=japaneseName;p.tuple=f.tupleIndex;p.phase=PlacedCoin::Phase::Reserved;c.pendingPlaced=&p;
}
void requireCreator(const char* japaneseName){
 auto& c=composition();auto* p=c.pendingPlaced;need(p&&p->phase==PlacedCoin::Phase::Reserved&&japaneseName&&std::strcmp(japaneseName,p->japaneseName)==0,"actual placed authority before new Coin");p->phase=PlacedCoin::Phase::Factory;
}
void beforeSelfDeclaration(Coin& actor){
 auto& c=composition();auto* p=c.pendingPlaced;need(p&&p->phase==PlacedCoin::Phase::Factory&&!p->actor&&!find(c,actor),"actual creator authority before self-declaration");
 need(actor.mName&&std::strcmp(actor.mName,p->japaneseName)==0&&!actor.mHostInfo&&!actor.mModelManager&&!actor.mSoundObject&&!actor.mFlashCtrl&&!actor.mIsPurpleCoin&&!actor.mIsNeedBubble,"fresh native placed Coin before self effects");
 auto* holder=MR::getCoinHolder();need(holder&&holder->getObjNum()==32&&!holder->hasActor(&actor)&&!holder->findHostInfo(&actor),"published native pool distinct from placed candidate");
 // The member constructors above must have used the separate CoinPool capability; no placed identity existed yet.
 p->actor=&actor;p->phase=PlacedCoin::Phase::Declaring;
}
void afterSelfDeclaration(Coin& actor){
 auto& c=composition();auto* p=c.pendingPlaced;need(p&&p->phase==PlacedCoin::Phase::Declaring&&p->actor==&actor,"paired actual self declaration");
 auto* holder=MR::getCoinHolder();need(holder&&actor.mHostInfo&&holder->findHostInfo(&actor)==actor.mHostInfo&&actor.mHostInfo->mHostActor==&actor&&actor.mHostInfo->_4==1&&!actor.mHostInfo->_8&&!actor.mHostInfo->_C&&!holder->hasActor(&actor),"native self declare1 result");
 p->host=actor.mHostInfo;p->phase=PlacedCoin::Phase::Declared;hostCurrent(c,*p);
}
bool isPlaced(const Coin& actor){
 need(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"Coin classification phase before registry fields");
 need(NativeOriginalStageComposition::requested(),"Coin classification exact composition profile");
 auto* c=registry();if(!c)return false; // No placed reservation exists yet; the separate constructor/host capability still must admit this candidate.
 need(c->composition,"foreign pickup registry in composition");totals(*c);return find(*c,actor)!=nullptr;
}
void requireInit(Coin& actor,const JMapInfoIter& row){
 auto& c=composition();auto& p=bound(c,actor);hostCurrent(c,p);
 need(c.pendingPlaced==&p&&p.phase==PlacedCoin::Phase::Declared&&p.row.mInfo==row.mInfo&&p.row.mIndex==row.mIndex&&!actor.mModelManager&&!actor.mFlashCtrl&&!actor.mSoundObject,"native placed init order/row");
}
void configurePose(Coin& actor,const JMapInfoIter& row){
 auto& c=composition();auto& p=bound(c,actor);hostCurrent(c,p);int argument=9,shadow=9;
 need(c.pendingPlaced==&p&&p.phase==PlacedCoin::Phase::Declared&&!p.poseConfigured&&p.row.mInfo==row.mInfo&&p.row.mIndex==row.mIndex&&row.getValue<int>("Obj_arg4",&argument)&&row.getValue<int>("Obj_arg3",&shadow)&&shadow==-1&&(argument==-1||argument==0),"exact G2 integer pose branch");
 p.fixedTR=argument==0;p.sourceD3=true;p.poseConfigured=true;actor._B9=false;
 // Donor _BA means a different bool-presence rule. It remains ctor-default; this typed scene-owned state controls G2 pose.
 need(!actor._BA&&!actor.mIsPurpleCoin&&!Coin::isNeedBubble(row),"unadopted donor pose/bubble branch");
}
void applyPoseGravity(Coin& actor){
 auto& c=composition();auto& p=bound(c,actor);hostCurrent(c,p);need(p.poseConfigured&&c.pendingPlaced==&p&&p.phase==PlacedCoin::Phase::Declared,"pose gravity source phase");
 if(p.fixedTR){TVec3f up;MR::calcActorAxisY(&up,&actor);actor.mGravity.set(-up);}
}
void afterInitCore(Coin& actor){
 auto& c=composition();auto& p=bound(c,actor);hostCurrent(c,p);need(c.pendingPlaced==&p&&p.phase==PlacedCoin::Phase::Declared&&p.poseConfigured,"placed core/init order");
 p.phase=PlacedCoin::Phase::Core;initialized(c,p);
}
void finishPlacement(const NameObj& actor){
 auto& c=composition();auto* p=c.pendingPlaced;need(p&&p->phase==PlacedCoin::Phase::Core&&static_cast<NameObj*>(p->actor)==&actor,"actual creator/init pair before scope release");initialized(c,*p);
 need(p->host->_8==(EventFunction::isStartCometEvent("Dark")?0:1)&&!p->host->_C&&!p->requests&&!p->awards,"native placed appearance source result");
 p->phase=PlacedCoin::Phase::Finished;c.pendingPlaced=nullptr;
 OSReport("[native-composition-placed-coin] generation=%llu tuple=%u zone=%d row=%d actor=%p selfHost=%p fixedTR=%d appeared=%d generatedPool=32\n",c.generation,p->tuple,p->owner->mZoneID,p->row.mIndex,p->actor,p->host,p->fixedTR,p->host->_8);
}
void appear(Coin& actor){
 auto& c=composition();auto& p=bound(c,actor);initialized(c,p);
 if(p.actualGot&&actor.isNerve(p.actualGot))return;
 need(!p.awards,"reappearance after self quota collected");MR::offCalcGravity(&actor);if(!p.fixedTR)MR::calcGravityOrZero(&actor);
 if(EventFunction::isStartCometEvent("Dark")){actor.LiveActor::makeActorDead();return;}
 MR::showModel(&actor);actor.LiveActor::makeActorAppeared();MR::setSensorRadius(&actor,"coin",55.0f*actor.mScale.x);
 actor.mFlashCtrl->end();actor.setCalcShadowMode();MR::validateShadow(&actor,nullptr);++p.host->_8;actor.mIsInWater=MR::isInWater(actor.mPosition);
}
void calcBaseMtx(Coin& actor){
 auto& c=composition();auto& p=bound(c,actor);initialized(c,p);
 TVec3f up=MR::isNearZero(actor.mGravity)?TVec3f(0.0f,1.0f,0.0f):-actor.mGravity;TPos3f matrix;
 if(p.fixedTR){MR::makeMtxTR(matrix.toMtxPtr(),&actor);up.set(matrix.mMtx[0][1],matrix.mMtx[1][1],matrix.mMtx[2][1]);}else MR::makeMtxUpNoSupportPos(&matrix,up,actor.mPosition);
 actor.mDropPosition.scaleAdd(70.0f,up,actor.mPosition);
 if(NativeCompositionCoinNerve::isSpinDrained(actor))matrix.concat(matrix,MR::getCoinHiSpeedRotateYMatrix());
 else matrix.concat(matrix,actor.mIsInWater?MR::getCoinInWaterRotateYMatrix():MR::getCoinRotateYMatrix());
 MR::setBaseTRMtx(&actor,matrix);
}
bool requestGet(Coin& actor,HitSensor* sender,HitSensor* receiver,const Nerve& got){
 auto& c=composition();auto& p=bound(c,actor);initialized(c,p);auto& mario=currentMario(c);
 need(p.phase==PlacedCoin::Phase::Finished&&!MR::isDead(&actor)&&p.host->_8>=1&&!p.host->_C&&!p.requests&&!p.accepted&&!p.awards&&!p.authorized,"placed self quota/state before Get");
 need(sender&&sender==mario.getSensor("dummy")&&sender->mHost==&mario&&sender->mType==ATYPE_PLAYER,"placed actual normal Mario sender");
 need(receiver&&receiver==actor.getSensor("coin")&&receiver->mHost==&actor&&receiver->mType==ATYPE_COIN&&receiver->isValid(),"placed actual valid Coin receiver");
 need(!c.activeCoin&&!c.activePlaced&&!c.activeSourceEmission,"concurrent native Coin transaction/emission");checkedCue(c);need(p.actualGot==&got,"placed Get must use actual init-bound Got");++p.requests;p.authorized=true;c.activePlaced=&p;
 actor.noticeGetCoin();need(p.awards==1&&p.host->_C==1,"real placed notice did not execute source award");
 need(c.activePlaced==&p&&!c.activeCoin,"placed transaction owner changed");p.authorized=false;c.activePlaced=nullptr;totals(c);
 MR::emitEffect(&actor,"CoinGet");actor.mFlashCtrl->end();actor.setNerve(&got);actor.kill();++p.accepted;return true;
}
void noticeGet(Coin& actor){
 auto& c=composition();auto& p=bound(c,actor);initialized(c,p);currentMario(c);
 need(c.activePlaced==&p&&!c.activeCoin&&p.authorized&&p.requests==1&&!p.awards&&!p.host->_C,"unauthorized placed notice before source effects");
 const Cue& sound=checkedCue(c);need(c.result.mCoinNum>=0&&c.result.mCoinNum<=999,"real shared Coin stage bounds");
 const int before=c.result.mCoinNum;c.result.mCoinNum=before<999?before+1:999;MR::incPlayerLife(1);++p.awards;
 MR::startSystemSE(sound.id,-1,-1);++p.host->_C;need(MR::getCoinNum()==c.result.mCoinNum,"placed HUD getter differs from actual stage owner");
 OSReport("[native-composition-placed-award] generation=%llu tuple=%u actor=%p result=%p count=%d->%d selfCollected=%u\n",c.generation,p.tuple,&actor,&c.result,before,c.result.mCoinNum,p.host->_C);
}
}

namespace NativeCompositionPlacedCoinLifecycle {
void bindGot(Coin& actor,const Nerve& got){
 using namespace NativeCompositionPlacedCoin;auto& c=composition();auto& p=bound(c,actor);hostCurrent(c,p);
 need(c.pendingPlaced==&p&&p.phase==NativeKuriboPickups::PlacedCoin::Phase::Declared&&!p.actualGot&&!p.poseConfigured,"actual Got binding before native init effects");p.actualGot=&got;
}
const Nerve& actualGot(const Coin& actor){
 using namespace NativeCompositionPlacedCoin;auto& c=composition();auto& p=bound(c,actor);initialized(c,p);need(p.actualGot,"native Got not bound at init");return *p.actualGot;
}
}

namespace NativeCompositionGeneratedCoinLifecycle {
void requireActor(const Coin& actor){
 if(std::getenv("PETARI_DIAG_PLACEMENT"))return;
 using namespace NativeKuriboPickups;
 need(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"generated Coin lifecycle phase before registry/Coin fields");
 auto* p=byCoin(actor);need(p,"Unsupported foreign or placed Coin lifecycle");current(*p,true);
 need(p->registry&&p->registry->composition&&p->coins&&p->coinHost&&p->coins->hasActor(&actor)&&actor.mHostInfo==p->coinHost&&p->coinHost->mHostActor==&p->actor(),"exact generated pool/host before lifecycle");
 if(p->hostKind==Producer::HostKind::PlantGroup){plantCoinLifecycle(*p,actor);return;}
 need(p->coinHost->_4==1&&p->coinHost->_8>=0&&p->coinHost->_8<=1&&p->coinHost->_C==p->coinAwards&&p->coinAwards<=1&&(!p->generatedCoin||p->generatedCoin==&actor),"generated lifecycle source counters/identity");
 need(!actor.mIsPurpleCoin&&!actor.mIsNeedBubble&&actor.mModelManager&&actor.mSoundObject&&actor.mFlashCtrl,"generated lifecycle actual normal components");
}
}

// New typed PlantGroup authority. The original actor/Profile and placed-Coin branches above remain separate.
namespace NativeCompositionPlantRewards {
class Binding {
public:
 NativeKuriboPickups::Producer* producer=nullptr;
 const StageDataHolder* owner=nullptr;JMapInfoIter row;
 unsigned tuple=~0u;int quota=0;bool star=false,cutBush=false,sealed=false,invalid=false;
 Member members[12]{};Detail::EmissionLedger emissions;
 using CoinBirth=Detail::BirthTicket<Coin>;CoinBirth coins[3]{};unsigned coinBirths=0;
 unsigned pendingMember=~0u;Coin* pendingCoin=nullptr;StarPiece* pendingStar=nullptr;
 bool dispatched=false;
};
}
namespace NativeKuriboPickups { namespace {
using PlantBinding=NativeCompositionPlantRewards::Binding;
PlantBinding& plant(Producer& p){need(p.hostKind==Producer::HostKind::PlantGroup&&p.plant,"actual typed Plant binding missing");return *p.plant;}
bool inspectPlantRewardSource(const StageDataHolder& owner,const JMapInfoIter& row,
 NativeOriginalStageComposition::PlantGroupBindingFields& fields,bool& cutBush){
 const char* rawName=nullptr;if(!row.getValue<const char*>("name",&rawName)||!rawName)return false;
 cutBush=std::strcmp(rawName,"CutBushGroup")==0;
 if(!cutBush)return NativeOriginalStageComposition::inspectCommonPlantGroup(owner,row,fields)==NativeOriginalStageComposition::PlantGroupBindingStatus::Qualified;
 NativeOriginalStageComposition::CutBushGroupBindingFields source;
 if(NativeOriginalStageComposition::inspectCommonCutBushGroup(owner,row,source)!=NativeOriginalStageComposition::CutBushGroupBindingStatus::Qualified||source.tupleIndex!=0)return false;
 // Source kinds remain distinct; only the internal registry index is normalized, never raw ShapeModelNo.
 fields.tupleIndex=8;fields.expectedZone=source.expectedZone;fields.placementId=source.placementId;fields.shape=source.shape;
 fields.pathId=source.pathId;fields.viewGroup=source.viewGroup;for(unsigned i=0;i<8;++i)fields.args[i]=source.args[i];
 fields.expectedMember=source.expectedMember;fields.expectedArchive=source.expectedArchive;fields.failedField=source.failedField;
 return source.expectedZone==6&&source.placementId==39&&source.shape==-1&&source.pathId==-1&&source.viewGroup==101&&source.args[1]==2&&source.args[2]==-1;
}
void plantCurrent(Producer& p,bool){
 auto& b=plant(p);need(!b.invalid&&b.producer==&p&&p.plantActor==p.key&&p.plantRoot&&MR::getStageDataHolder()==p.plantRoot,"stale typed Plant actor/root");
 need(p.messages.owner==p.registry->messages.owner&&p.messages.epoch==p.registry->messages.epoch&&b.owner&&b.row.isValid()&&b.tuple<9,"Plant message/row provenance");
 NativeOriginalStageComposition::PlantGroupBindingFields f;bool cutBush=false;
 need(inspectPlantRewardSource(*b.owner,b.row,f,cutBush)&&cutBush==b.cutBush&&f.tupleIndex==b.tuple&&f.placementId==p.sourceId&&f.args[1]==b.quota&&(f.args[2]==1)==b.star&&
      (b.cutBush?(b.tuple==8&&b.quota==2&&!b.star):(b.tuple<8&&(b.quota==0||b.quota==3))),"Plant original typed tuple changed");
 need(p.root().findPlacedStageDataHolder(b.row)==b.owner&&b.emissions.quota==static_cast<unsigned>(b.quota)&&b.emissions.used<=static_cast<unsigned>(b.quota),"Plant actual placement owner/emission bounds");
 if(p.phase==Producer::Phase::Preparing){need(!b.sealed,"Plant sealed twice");return;}
 need(p.phase==Producer::Phase::Prepared&&b.sealed&&b.emissions.count==(f.args[0]>0?static_cast<unsigned>(f.args[0]):7u),"Plant native members not sealed");
 auto* coins=MR::getCoinHolder();auto* ch=coins?coins->findHostInfo(p.key):nullptr;auto* sh=p.stars->findHostInfo(p.key);
 if(!b.quota)need(!ch&&!sh&&!p.coinHost&&!p.starHost&&!b.emissions.used,"zero native declaration must have no fabricated host");
 else if(b.star){
  need(!ch&&sh&&p.starHost==sh&&sh->mObj==p.key&&sh->_4==3&&sh->_8>=0&&sh->_8<=3&&sh->_C>=0&&sh->_C<=3&&p.launched<=b.emissions.used&&p.starAwards<=p.launched&&!p.coinHost&&!b.coinBirths,"Plant actual Star declaration/counters");
 }else{
  need(ch&&p.coinHost==ch&&ch->mHostActor==p.key&&ch->_4==b.quota&&ch->_8>=static_cast<int>(b.coinBirths)&&ch->_8<=static_cast<int>(b.coinBirths+(p.registry->activeSourceEmission==&p&&!b.dispatched?1u:0u))&&ch->_C==p.coinAwards&&b.coinBirths<=b.emissions.used&&p.coinAwards<=p.coinRequests&&p.coinRequests<=b.coinBirths&&p.coinAccepted<=p.coinRequests&&!sh&&!p.starHost,"Plant actual Coin declaration/counters");
 }
}
void destroyPlant(Producer& p){if(p.plant){p.plant->invalid=true;p.plant->producer=nullptr;delete p.plant;p.plant=nullptr;}}
void plantEmission(Producer& p,bool star){
 auto& b=plant(p);need(b.sealed&&!b.invalid&&(star?b.quota==3:(b.quota==2||b.quota==3))&&b.star==star&&p.registry->activeSourceEmission==&p&&b.pendingMember<b.emissions.count&&b.emissions.consumed[b.pendingMember]&&!b.dispatched,"unreserved or reentrant Plant native emission");
 need(!p.registry->activeCoin&&!p.registry->activePlaced&&!p.registry->activeStar&&!p.registry->activeFollowStar,"Plant emission during a pickup transaction");
 const auto& m=b.members[b.pendingMember];need(m.actor&&m.hasItem&&m.canEmit&&*m.hasItem&&*m.canEmit&&!MR::isDead(p.plantActor)&&!MR::isDead(m.actor),"Plant source member no longer eligible");
}
void plantPreflightCoin(Producer& p){
 plantEmission(p,false);auto& b=plant(p);
 need(p.coins&&p.coins->getObjNum()==32&&p.coinHost&&p.coinHost==p.coins->findHostInfo(p.key)&&p.coinHost->_8<b.quota&&!EventFunction::isStartCometEvent("Dark"),"Plant native Coin dispatch prerequisites");
 need(b.pendingCoin&&p.coins->getDeadMember()==b.pendingCoin&&MR::isDead(b.pendingCoin),"Plant reserved native dead Coin changed before appearance");
}
void plantAfterCoin(Producer& p,Coin& coin){
 auto& b=plant(p);plantEmission(p,false);
 need(b.coinBirths<static_cast<unsigned>(b.quota)&&b.pendingCoin==&coin&&p.coins->hasActor(&coin)&&coin.mHostInfo==p.coinHost&&!MR::isDead(&coin)&&p.coinHost->_8==static_cast<int>(b.coinBirths+1),"Plant Coin appearance did not use reserved native member");
 b.coins[b.coinBirths++]={&coin,false};b.dispatched=true;
}
void plantPreflightStar(Producer& p){
 plantEmission(p,true);auto& b=plant(p);
 need(p.starHost&&p.starHost==p.stars->findHostInfo(p.key)&&p.starHost->_4==3&&p.starHost->_8+p.starHost->_C<3&&p.stars->getObjNum()==70&&p.launched<3,"Plant native Star dispatch prerequisites");
 need(b.pendingStar&&p.stars->getDeadStarPiece()==b.pendingStar&&MR::isDead(b.pendingStar),"Plant reserved native dead Star changed before launch");
}
void plantAfterStar(Producer& p,StarPiece& piece){
 auto& b=plant(p);plantEmission(p,true);
 need(p.launched<3&&b.pendingStar==&piece&&p.stars->hasActor(&piece)&&piece.mHostInfo==p.starHost&&!MR::isDead(&piece),"Plant Star launch did not use reserved native member");
 p.tickets[p.launched++]={&piece,false};b.dispatched=true;
}
PlantBinding::CoinBirth& plantCoinBirth(Producer& p,const Coin& coin){
 auto& b=plant(p);need(p.coins&&p.coins->hasActor(&coin)&&coin.mHostInfo==p.coinHost,"Plant Coin actual pool/host identity");
 if(auto* ticket=NativeCompositionPlantRewards::Detail::latestBirth(b.coins,b.coinBirths,const_cast<Coin*>(&coin)))return *ticket;
 need(false,"Plant Coin lacks native appearance ticket");return b.coins[0];
}
void plantCoinLifecycle(Producer& p,const Coin& coin){
 auto& b=plant(p);
 need(b.sealed&&p.coinHost&&p.coins&&p.coins->hasActor(&coin)&&coin.mHostInfo==p.coinHost&&p.coinHost->mHostActor==p.key&&p.coinHost->_4==b.quota&&!b.star&&(b.quota==2||b.quota==3),"Plant generated Coin lifecycle provenance");
 const bool pending=p.registry->activeSourceEmission==&p&&!b.dispatched&&b.pendingCoin==&coin&&b.pendingMember<b.emissions.count&&b.emissions.consumed[b.pendingMember];
 if(!pending)plantCoinBirth(p,coin);
 need(!coin.mIsPurpleCoin&&!coin.mIsNeedBubble&&coin.mModelManager&&coin.mSoundObject&&coin.mFlashCtrl,"Plant Coin normal native lifecycle components");
}
void plantCoinBoundary(Producer& p,const Coin& coin,NativeTakoboRewards::CoinOperation op){
 plantCoinLifecycle(p,coin);auto& b=plant(p);
 switch(op){
 case NativeTakoboRewards::CoinOperation::Appearance:
  plantEmission(p,false);need(b.pendingCoin==&coin,"Plant appearance before recorded birth must be reserved Coin");break;
 case NativeTakoboRewards::CoinOperation::Get:
  need(!plantCoinBirth(p,coin).claimed&&!MR::isDead(&coin),"Plant Get requires unclaimed native live birth");break;
 case NativeTakoboRewards::CoinOperation::Notice:
  need(!plantCoinBirth(p,coin).claimed&&p.authorizedCoin==&coin&&p.registry->activeCoin==&p,"Plant notice requires actual active transaction");break;
 default:need(false,"unsupported Plant Coin operation");
 }
}
Route plantGetCoin(Producer& p,Coin& coin,HitSensor* sender,HitSensor* receiver,const Nerve& got){
 plantCoinBoundary(p,coin,NativeTakoboRewards::CoinOperation::Get);auto& birth=plantCoinBirth(p,coin);
 auto& mario=p.mario();need(sender&&sender==mario.getSensor("dummy")&&sender->mHost==&mario&&sender->mType==ATYPE_PLAYER,"Plant Coin actual normal Mario dummy sender");
 need(receiver&&receiver==coin.getSensor("coin")&&receiver->mHost==&coin&&receiver->mType==ATYPE_COIN&&receiver->isValid(),"Plant Coin actual valid receiver");
 need(MR::isPlayerElementModeNormal()&&!p.registry->activeCoin&&!p.registry->activePlaced&&!p.registry->activeSourceEmission&&!p.authorizedCoin&&p.coinRequests<static_cast<unsigned>(plant(p).quota)&&p.coinAwards==p.coinRequests&&p.coinAccepted==p.coinRequests,"duplicate/reentrant Plant Coin Get");
 verifyCue(p,0);p.registry->activeCoin=&p;p.authorizedCoin=&coin;++p.coinRequests;
 coin.noticeGetCoin();need(p.coinAwards==p.coinRequests&&p.coinHost->_C==p.coinAwards&&p.registry->activeCoin==&p&&!birth.claimed,"Plant real native notice/award did not complete");
 birth.claimed=true;p.authorizedCoin=nullptr;p.registry->activeCoin=nullptr;totals(*p.registry);
 MR::emitEffect(&coin,"CoinGet");coin.mFlashCtrl->end();coin.setNerve(&got);coin.kill();++p.coinAccepted;return Route::Accepted;
}
Route plantNoticeCoin(Producer& p,Coin& coin){
 plantCoinBoundary(p,coin,NativeTakoboRewards::CoinOperation::Notice);
 need(!p.registry->activePlaced&&!p.registry->activeSourceEmission&&p.coinRequests==p.coinAwards+1&&p.coinRequests<=static_cast<unsigned>(plant(p).quota)&&p.coinHost->_C==p.coinAwards,"unauthorized Plant Coin notice before award effects");
 verifyCue(p,0);need(p.result.mCoinNum>=0&&p.result.mCoinNum<=999,"actual Plant Coin stage count bounds");
 const int before=p.result.mCoinNum;p.result.mCoinNum=before<999?before+1:999;MR::incPlayerLife(1);++p.coinAwards;cue(p,0);++coin.mHostInfo->_C;
 need(MR::getCoinNum()==p.result.mCoinNum,"Plant Coin HUD must read actual SceneResult");return Route::Accepted;
}
}}
namespace NativeCompositionPlantRewards {
namespace {
using namespace NativeKuriboPickups;
Producer& selected(const Binding* binding,const LiveActor& actor){
 // registry() checks real source phase/thread/gen/messages before any borrowed Binding/actor access.
 auto* owner=registry();need(owner&&owner->composition&&binding,"Plant authority without current scene registry");
 Producer* found=nullptr;for(unsigned i=0;i<owner->size;++i)if(owner->entries[i]->plant==binding&&owner->entries[i]->key==&actor)found=owner->entries[i];
 need(found&&found->hostKind==Producer::HostKind::PlantGroup,"foreign/stale Plant binding or group");current(*found,false);return *found;
}
}
Binding* begin(LiveActor& group,const JMapInfoIter& row,int quota,bool star){
 using namespace NativeKuriboPickups;
 auto& context=NativeCompositionPlacedCoin::composition(true);
 need(!context.pendingPlaced&&!context.activeCoin&&!context.activePlaced&&!context.activeStar&&!context.activeFollowStar&&!context.activeSourceEmission,"Plant begin during native source transaction");
 auto* root=MR::getStageDataHolder();need(root,"published source SDH before Plant begin");auto* owner=root->findPlacedStageDataHolder(row);need(owner,"actual source Plant row owner");
 NativeOriginalStageComposition::PlantGroupBindingFields f;bool cutBush=false;
 need(inspectPlantRewardSource(*owner,row,f,cutBush)&&f.tupleIndex<9&&f.args[1]==quota&&(f.args[2]==1)==star&&
      (cutBush?(f.tupleIndex==8&&quota==2&&!star):(f.tupleIndex<8&&(quota==0||quota==3))),"exact original Plant/CutBush quota/type before declarations");
 need(!(context.plantMask&(1u<<f.tupleIndex))&&!byHost(&group)&&!group.mModelManager,"duplicate or already initialized source Plant group");
 auto* stars=MR::getStarPieceDirector();need(stars&&stars->getObjNum()==70&&!stars->findHostInfo(&group),"native source Star70 before Plant declarations");
 auto* coins=MR::getCoinHolder();need(!coins||!coins->findHostInfo(&group),"Plant declaration already exists before reservation");
 auto* p=new Producer(group,*root,context.result,context.generation,f.placementId);auto* b=new Binding;need(p&&b,"scene-owned typed Plant reservation allocation");
 p->plant=b;p->messages=context.messages;p->stars=stars;p->coins=coins;b->producer=p;b->owner=owner;b->row=row;b->tuple=f.tupleIndex;b->quota=quota;b->star=star;b->cutBush=cutBush;b->emissions.quota=quota;
 append(context,*p);context.plantMask|=1u<<f.tupleIndex;
 p->actionArchive=MR::mountArchive("/AudioRes/Info/ActionSound.arc",nullptr);need(p->actionArchive,"real pickup ActionSound archive absent");
 void* bytes=p->actionArchive->getResource("ActionSound.bcsv");need(bytes&&p->actionTable.attach(bytes),"actual pickup ActionSound table absent");
 readCue(*p,0,"Coin","SyCoin",3029,2,"SE_SY_COIN");readCue(*p,1,"StarPiece","OjStarPieceBurst",3351,0,"SE_OJ_STAR_PIECE_BURST");readCue(*p,2,"StarPiece","OjStarPieceBurstW",3352,0,"SE_OJ_STAR_PIECE_BURST_W");
 current(*p,false);return b;
}
void finish(Binding& b,LiveActor& group,const Member* members,unsigned count){
 using namespace NativeKuriboPickups;auto& p=selected(&b,group);int declaredCount=-1;need(b.row.getValue<int>("Obj_arg0",&declaredCount),"actual Plant count field");need(p.phase==Producer::Phase::Preparing&&!b.sealed&&members&&count==(declaredCount>0?static_cast<unsigned>(declaredCount):7u),"Plant finish native member phase/count");
 p.coins=MR::getCoinHolder();need(!p.coins||p.coins->getObjNum()==32,"native Coin32 lazy pool identity");
 p.coinHost=p.coins?p.coins->findHostInfo(&group):nullptr;p.starHost=p.stars->findHostInfo(&group);
 if(!b.quota)need(!p.coinHost&&!p.starHost,"zero native declaration must not invent HostInfo");
 else if(b.star)need(!p.coinHost&&p.starHost&&p.starHost->mObj==&group&&p.starHost->_4==3&&!p.starHost->_8&&!p.starHost->_C,"Plant real source Star declaration3 missing");
 else need(p.coinHost&&p.coinHost->mHostActor==&group&&p.coinHost->_4==b.quota&&!p.coinHost->_8&&!p.coinHost->_C&&!p.starHost,"Plant real source Coin declaration3 missing");
 for(unsigned i=0;i<p.registry->size;++i){auto* q=p.registry->entries[i];if(q!=&p)need((!p.coinHost||p.coinHost!=q->coinHost)&&(!p.starHost||p.starHost!=q->starHost),"Plant actual native host collision");}
 unsigned items=0;for(unsigned i=0;i<count;++i){const auto& m=members[i];need(m.actor&&m.actor!=&group&&m.hasItem&&m.canEmit&&m.hasItem!=m.canEmit&&m.actor->mModelManager&&m.actor->mSoundObject&&!MR::isDead(m.actor)&&!*m.canEmit,"Plant finish actual initialized member/flag references");
  for(unsigned j=0;j<i;++j)need(m.actor!=members[j].actor&&m.hasItem!=members[j].hasItem&&m.hasItem!=members[j].canEmit&&m.canEmit!=members[j].hasItem&&m.canEmit!=members[j].canEmit,"Plant member/flag alias");
  for(unsigned j=0;j<p.registry->size;++j){auto* q=p.registry->entries[j];need(q->key!=m.actor,"Plant member aliases a source host");if(q!=&p&&q->hostKind==Producer::HostKind::PlantGroup){auto& other=plant(*q);for(unsigned k=0;k<other.emissions.count;++k){auto& v=other.members[k];need(m.actor!=v.actor&&m.hasItem!=v.hasItem&&m.hasItem!=v.canEmit&&m.canEmit!=v.hasItem&&m.canEmit!=v.canEmit,"Plant member/flags borrowed across source groups");}}}
  items+=*m.hasItem;b.members[i]=m;
 }
 need(items==static_cast<unsigned>(b.quota),"Plant actual source member item assignment differs from declaration");b.emissions.count=count;b.sealed=true;p.phase=Producer::Phase::Prepared;current(p,false);
}
void requireCurrent(const Binding* b,const LiveActor& group){selected(b,group);}
void emit(Binding& b,LiveActor& group,LiveActor& member){
 using namespace NativeKuriboPickups;auto& p=selected(&b,group);current(p,true);
 unsigned index=~0u;for(unsigned i=0;i<b.emissions.count;++i)if(b.members[i].actor==&member)index=i;
 need(index<b.emissions.count,"foreign Plant member before native emission");auto& source=b.members[index];
 const bool busy=p.registry->activeSourceEmission||p.registry->activeCoin||p.registry->activeStar||p.registry->activePlaced||p.registry->activeFollowStar||p.registry->pendingPlaced;
 need(b.emissions.reserve(index,b.sealed&&!b.invalid,!MR::isDead(&group)&&!MR::isDead(&member),*source.hasItem,*source.canEmit,busy)==NativeCompositionPlantRewards::Detail::Reserve::Accepted,"Plant member emission authority already used/ineligible/reentrant");
 p.registry->activeSourceEmission=&p;b.pendingMember=index;b.dispatched=false;
 if(b.star){b.pendingStar=p.stars->getDeadStarPiece();need(b.pendingStar,"actual Star pool exhausted");need(MR::appearStarPiece(&group,member.mPosition,1,10.0f,40.0f,false),"native Plant Star dispatch failed");}
 else{need(p.coins,"actual Plant CoinHolder absent");b.pendingCoin=p.coins->getDeadMember();need(b.pendingCoin,"actual Coin pool exhausted");MR::appearCoinPop(&group,member.mPosition,1);}
 need(b.dispatched&&p.registry->activeSourceEmission==&p,"Plant native dispatch did not produce exactly one ticket");
 b.pendingCoin=nullptr;b.pendingStar=nullptr;b.pendingMember=~0u;p.registry->activeSourceEmission=nullptr;
}
void invalidate(Binding* binding,const LiveActor& group){
 if(!binding)return;
 if(!NativeOriginalStageComposition::sourceSupportInputPhaseValid())return; // never borrow a former heap's Binding during teardown
 using namespace NativeKuriboPickups;auto* owner=registry();need(owner&&owner->composition,"Plant invalidation without current scene owner");
 Producer* selectedProducer=nullptr;for(unsigned i=0;i<owner->size;++i)if(owner->entries[i]->plant==binding&&owner->entries[i]->key==&group)selectedProducer=owner->entries[i];
 need(selectedProducer&&selectedProducer->hostKind==Producer::HostKind::PlantGroup,"foreign/stale Plant invalidation");
 if(selectedProducer->phase==Producer::Phase::Invalidated)return; // matching current-scene invalidation is idempotent, no SDK borrow
 auto& p=*selectedProducer;current(p,false);auto& b=plant(p);
 need(!p.registry->activeSourceEmission&&!p.registry->activeCoin&&!p.registry->activeStar&&!p.registry->activeFollowStar&&!p.registry->activePlaced,"Plant destruction during native reward transaction");b.invalid=true;p.phase=Producer::Phase::Invalidated;
}
}

namespace NativeCompositionSupportFlushRewards {
class Binding {
public:
 NativeKuriboPickups::Producer* producer=nullptr;
 const StageDataHolder* owner=nullptr;JMapInfoIter row;
 NativeOriginalStageComposition::SupportPlayOwner* supportOwner=nullptr;
 unsigned tuple=~0u;bool sealed=false,invalid=false;
};
}
namespace NativeKuriboPickups { namespace {
using SupportBinding=NativeCompositionSupportFlushRewards::Binding;
SupportBinding& supportFlush(Producer& p){need(p.hostKind==Producer::HostKind::SupportFlush&&p.supportFlush,"actual typed SupportFlush binding missing");return *p.supportFlush;}
void supportFlushCurrent(Producer& p,bool running){
 // This kind has declarations, never an emission/collection fallback or a Mario borrow.
 need(!running,"active SupportFlush pickup/award path is not admitted");
 auto& b=supportFlush(p);
 need(!b.invalid&&b.producer==&p&&p.supportActor==p.key&&p.supportRoot&&MR::getStageDataHolder()==p.supportRoot,"stale typed SupportFlush actor/root");
 auto& support=NativeOriginalStageComposition::requireSourceSupportPlayOwner();
 need(b.supportOwner==&support&&NativeOriginalStageComposition::sourceSupportBorrowValid(&support,p.messages)&&support.ready()&&!support.active(),"actual inactive Support group/owner changed");
 need(p.messages.owner==p.registry->messages.owner&&p.messages.epoch==p.registry->messages.epoch&&b.owner&&b.row.isValid()&&b.tuple<10,"SupportFlush message/row provenance");
 NativeOriginalStageComposition::SupportFlushPointBindingFields f;
 need(NativeOriginalStageComposition::inspectCommonSupportFlushPoint(*b.owner,b.row,f)==NativeOriginalStageComposition::SupportFlushPointBindingStatus::Qualified&&f.tupleIndex==b.tuple&&f.placementId==p.sourceId&&f.expectedZone==6&&f.args[0]==-1,"SupportFlush original typed tuple changed");
 need(p.root().findPlacedStageDataHolder(b.row)==b.owner&&!p.profile&&!p.takobo&&!p.plant&&!p.coinHost&&!p.generatedCoin&&!p.authorizedCoin&&!p.authorizedStar&&!p.launched&&!p.starAwards&&!p.coinRequests&&!p.coinAccepted&&!p.coinAwards,"SupportFlush source/declaration-only authority changed");
 if(p.phase==Producer::Phase::Preparing){need(!b.sealed,"SupportFlush sealed twice");return;}
 need(p.phase==Producer::Phase::Prepared&&b.sealed&&MR::isDead(p.supportActor)&&p.supportActor->mModelManager&&p.supportActor->mSoundObject,"SupportFlush must remain genuinely initialized/dead");
 auto* coins=MR::getCoinHolder();auto* sh=p.stars->findHostInfo(p.key);
 need((!coins||!coins->findHostInfo(p.key))&&sh&&p.starHost==sh&&sh->mObj==p.key&&NativeCompositionSupportFlushRewards::Detail::declaration(sh->_4,sh->_8,sh->_C),"SupportFlush actual additive Host6 or inactive counters changed");
}
void destroySupportFlush(Producer& p){if(p.supportFlush){p.supportFlush->invalid=true;p.supportFlush->producer=nullptr;delete p.supportFlush;p.supportFlush=nullptr;}}
}}
namespace NativeCompositionSupportFlushRewards {
namespace {
using namespace NativeKuriboPickups;
Producer& selected(const Binding* binding,const LiveActor& actor){
 // registry checks phase/thread/gen/messages and real inactive Support BEFORE any Binding/actor SDK access.
 auto* owner=registry();need(owner&&owner->composition&&binding,"SupportFlush authority without current scene registry");
 Producer* found=nullptr;for(unsigned i=0;i<owner->size;++i)if(owner->entries[i]->supportFlush==binding&&owner->entries[i]->key==&actor)found=owner->entries[i];
 need(found&&found->hostKind==Producer::HostKind::SupportFlush,"foreign/stale SupportFlush binding or actor");current(*found,false);return *found;
}
}
Binding* begin(LiveActor& actor,const JMapInfoIter& row){
 using namespace NativeKuriboPickups;
 auto& context=NativeCompositionPlacedCoin::composition(true);
 const bool idle=!context.pendingPlaced&&!context.activeCoin&&!context.activePlaced&&!context.activeStar&&!context.activeFollowStar&&!context.activeSourceEmission;
 auto* root=MR::getStageDataHolder();need(root,"published SDH before SupportFlush init");auto* owner=root->findPlacedStageDataHolder(row);need(owner,"actual SupportFlush row owner");
 NativeOriginalStageComposition::SupportFlushPointBindingFields f;
 need(NativeOriginalStageComposition::inspectCommonSupportFlushPoint(*owner,row,f)==NativeOriginalStageComposition::SupportFlushPointBindingStatus::Qualified&&f.tupleIndex<10&&f.expectedZone==6&&f.args[0]==-1,"exact original SupportFlush before declarations");
 const bool seen=(context.supportFlushMask&(1u<<f.tupleIndex))||byHost(&actor);
 need(Detail::canReserve(legacySize(context),supportFlushCount(context),idle,seen),"duplicate/surplus/reentrant SupportFlush reservation");
 auto& support=NativeOriginalStageComposition::requireSourceSupportPlayOwner();
 need(NativeOriginalStageComposition::sourceSupportBorrowValid(&support,context.messages)&&support.ready()&&!support.active(),"actual inactive Support owner before initActor");
 need(!actor.mModelManager&&!actor.mSoundObject&&!actor.mSpine,"SupportFlush begin must precede initActor/nerve/declarations");
 auto* stars=MR::getStarPieceDirector();auto* coins=MR::getCoinHolder();
 need(stars&&stars->getObjNum()==70&&!stars->findHostInfo(&actor)&&(!coins||!coins->findHostInfo(&actor)),"native Star70/no declarations before SupportFlush reservation");
 auto* p=new Producer(actor,*root,context.result,context.generation,f.placementId,Producer::HostKind::SupportFlush);auto* b=new Binding;need(p&&b,"scene-owned typed SupportFlush reservation allocation");
 p->supportFlush=b;p->messages=context.messages;p->stars=stars;p->coins=coins;b->producer=p;b->owner=owner;b->row=row;b->tuple=f.tupleIndex;b->supportOwner=&support;
 append(context,*p);context.supportFlushMask|=1u<<f.tupleIndex;current(*p,false);return b;
}
void finish(Binding& binding,LiveActor& actor){
 using namespace NativeKuriboPickups;auto& p=selected(&binding,actor);auto& b=supportFlush(p);
 need(p.phase==Producer::Phase::Preparing&&!b.sealed&&MR::isDead(&actor)&&actor.mModelManager&&actor.mSoundObject&&actor.mSpine&&actor.mShadowControllerList&&actor.mStarPointerTarget&&actor.getSensor("Body"),"SupportFlush finish requires genuine complete dead actor init");
 p.coins=MR::getCoinHolder();need(!p.coins||p.coins->getObjNum()==32,"native Coin32 remains lazy/actual");
 p.coinHost=p.coins?p.coins->findHostInfo(&actor):nullptr;p.starHost=p.stars->findHostInfo(&actor);
 need(!p.coinHost&&p.starHost&&p.starHost->mObj==&actor&&Detail::declaration(p.starHost->_4,p.starHost->_8,p.starHost->_C),"SupportFlush real two ordered declarations must accumulate6");
 for(unsigned i=0;i<p.registry->size;++i){auto* q=p.registry->entries[i];if(q!=&p)need(q->key!=&actor&&q->starHost!=p.starHost,"SupportFlush actual native host collision");}
 b.sealed=true;p.phase=Producer::Phase::Prepared;current(p,false);
 OSReport("[native-composition-support-flush-owner] generation=%llu host=%p sourceId=%d tuple=%u starHost=%p declared=6 emissionAuthority=0 dead=1 nativeStarPool=70\n",p.generation,&actor,p.sourceId,b.tuple,p.starHost);
}
void requireCurrent(const Binding* binding,const LiveActor& actor){selected(binding,actor);}
void invalidate(Binding* binding,const LiveActor& actor){
 if(!binding)return;
 if(!NativeOriginalStageComposition::sourceSupportInputPhaseValid())return; // former heap is never borrowed during teardown
 using namespace NativeKuriboPickups;auto* owner=registry();need(owner&&owner->composition,"SupportFlush invalidation without current owner");
 Producer* found=nullptr;for(unsigned i=0;i<owner->size;++i)if(owner->entries[i]->supportFlush==binding&&owner->entries[i]->key==&actor)found=owner->entries[i];
 need(found&&found->hostKind==Producer::HostKind::SupportFlush,"foreign/stale SupportFlush invalidation");
 if(found->phase==Producer::Phase::Invalidated)return;
 current(*found,false);auto& b=supportFlush(*found);
 need(!owner->activeSourceEmission&&!owner->activeCoin&&!owner->activeStar&&!owner->activeFollowStar&&!owner->activePlaced&&!owner->pendingPlaced,"SupportFlush destruction during reward transaction");b.invalid=true;found->phase=Producer::Phase::Invalidated;
}
}

// New source roles are declaration-only; old producer and pickup protocols above remain separate.
namespace NativeCompositionYoshiItemRewards {
class Binding {
public:
 NativeKuriboPickups::Producer* producer=nullptr;
 const StageDataHolder* owner=nullptr;
 JMapInfoIter rootRow;
 Binding* parent=nullptr;LiveActor* rootActor=nullptr;
 unsigned tuple=~0u;
 Detail::Role role=Detail::Role::PlacedRoot;
 bool sealed=false,invalid=false;
};
}
namespace NativeKuriboPickups { namespace {
using YoshiBinding=NativeCompositionYoshiItemRewards::Binding;
YoshiBinding& yoshiBinding(Producer& p){
 need(yoshiKind(p.hostKind)&&p.yoshi,"actual typed Yoshi item binding absent");return *p.yoshi;
}
Producer* findYoshiBinding(Context& context,const YoshiBinding* binding,const LiveActor* actor){
 if(!binding||!actor)return nullptr;
 for(unsigned i=0;i<context.size;++i){auto* p=context.entries[i];
  if(yoshiKind(p->hostKind)&&p->yoshi==binding&&p->key==actor)return p;
 }return nullptr;
}
void yoshiCurrent(Producer& p,bool running){
 need(!running,"Yoshi item emission/collection requires a separate source contract");
 auto& b=yoshiBinding(p);
 need(!b.invalid&&b.producer==&p&&p.yoshiActor==p.key&&p.yoshiRoot&&MR::getStageDataHolder()==p.yoshiRoot,
      "stale actual Yoshi item actor/root");
 need(b.owner&&b.rootRow.isValid()&&b.tuple<3&&p.messages.owner==p.registry->messages.owner&&p.messages.epoch==p.registry->messages.epoch,
      "Yoshi item original row/message provenance");
 NativeOriginalStageComposition::YoshiFruitFields f;
 need(NativeOriginalStageComposition::inspectYoshiFruit(*b.owner,b.rootRow,f)==NativeOriginalStageComposition::YoshiFruitStatus::Qualified&&
      f.tupleIndex==b.tuple&&f.placementId==p.sourceId&&f.expectedZone==6&&p.root().findPlacedStageDataHolder(b.rootRow)==b.owner,
      "Yoshi item actual source tuple changed");
 need(!p.profile&&!p.takobo&&!p.plant&&!p.supportFlush&&!p.supportActor&&!p.supportRoot&&
      !p.generatedCoin&&!p.authorizedCoin&&!p.authorizedStar&&!p.launched&&!p.starAwards&&!p.coinRequests&&!p.coinAccepted&&!p.coinAwards&&!p.starAwardExecuted&&!p.actionArchive,
      "Yoshi declaration-only host acquired foreign authority");
 if(p.hostKind==Producer::HostKind::YoshiPlacedRoot){
  need(b.role==NativeCompositionYoshiItemRewards::Detail::Role::PlacedRoot&&!b.parent&&b.rootActor==p.yoshiActor,
       "Yoshi placed-root role changed");
 }else{
  auto* parent=findYoshiBinding(*p.registry,b.parent,b.rootActor);
  need(parent&&parent!=&p&&parent->hostKind==Producer::HostKind::YoshiPlacedRoot&&parent->phase!=Producer::Phase::Invalidated,
       "Yoshi attached-fruit parent provenance");
  const auto& pb=yoshiBinding(*parent);
  need(!pb.invalid&&pb.tuple==b.tuple&&pb.owner==b.owner&&pb.rootRow.mInfo==b.rootRow.mInfo&&pb.rootRow.mIndex==b.rootRow.mIndex&&
       b.role==NativeCompositionYoshiItemRewards::Detail::Role::AttachedFruit&&b.rootActor!=p.yoshiActor,
       "Yoshi attached child must retain its true original preparing parent");
 }
 if(p.phase==Producer::Phase::Preparing){need(!b.sealed,"Yoshi item sealed twice");return;}
 need(p.phase==Producer::Phase::Prepared&&b.sealed&&p.yoshiActor->mModelManager,
      "Yoshi item source model not genuinely initialized");
 auto* coins=MR::getCoinHolder();auto* ch=coins?coins->findHostInfo(p.key):nullptr;auto* sh=p.stars->findHostInfo(p.key);
 need(NativeCompositionYoshiItemRewards::Detail::declaration(b.role,ch,ch?ch->_4:0,ch?ch->_8:0,ch?ch->_C:0,
      sh,sh?sh->_4:0,sh?sh->_8:0,sh?sh->_C:0),"Yoshi item actual declaration/unused counters changed");
 need(p.coinHost==ch&&p.starHost==sh&&(!ch||ch->mHostActor==p.key)&&(!sh||sh->mObj==p.key),
      "Yoshi item actual native HostInfo owner changed");
}
void destroyYoshi(Producer& p){
 if(p.yoshi){p.yoshi->invalid=true;p.yoshi->producer=nullptr;delete p.yoshi;p.yoshi=nullptr;}
}
}}
namespace NativeCompositionYoshiItemRewards {
namespace {
using namespace NativeKuriboPickups;
Producer& selected(const Binding* binding,const LiveActor& actor){
 // registry fences scene/input-thread/generation/messages before Binding or actor SDK reads.
 auto* context=registry();need(context&&context->composition&&binding,"Yoshi item authority without current scene");
 auto* p=findYoshiBinding(*context,binding,&actor);need(p,"foreign/stale Yoshi item binding or actor");
 current(*p,false);return *p;
}
void idle(Context& c){
 need(!c.pendingPlaced&&!c.activePlaced&&!c.activeCoin&&!c.activeStar&&!c.activeFollowStar&&!c.activeSourceEmission,
      "Yoshi item reservation/destruction during reward transaction");
}
Binding* reserve(LiveActor& actor,Context& context,StageDataHolder& root,const StageDataHolder& owner,const JMapInfoIter& row,
                 unsigned tuple,int id,Binding* parent,LiveActor& rootActor,Detail::Role role){
 idle(context);need(!actor.mModelManager&&!actor.mSoundObject&&!byHost(&actor),"Yoshi item reservation must precede source model declaration");
 const auto kind=role==Detail::Role::PlacedRoot?Producer::HostKind::YoshiPlacedRoot:Producer::HostKind::YoshiAttachedFruit;
 const unsigned mask=role==Detail::Role::PlacedRoot?context.yoshiRootMask:context.yoshiChildMask;
 need(Detail::canReserve(retainedSize(context)-kickCount(context),legacySize(context),yoshiRoleCount(context,kind),tuple,(mask&(1u<<tuple))!=0,true,
      role==Detail::Role::PlacedRoot||parent),"duplicate/surplus Yoshi item source role");
 auto* stars=MR::getStarPieceDirector();auto* coins=MR::getCoinHolder();
 need(stars&&stars->getObjNum()==70&&(!coins||coins->getObjNum()==32)&&!stars->findHostInfo(&actor)&&(!coins||!coins->findHostInfo(&actor)),
      "actual native pools/no prior HostInfo before Yoshi item declaration");
 auto* b=new Binding;need(b,"typed Yoshi item binding allocation");
 auto* p=new Producer(actor,root,context.result,context.generation,id,kind,b);need(p,"typed Yoshi item producer allocation");
 b->producer=p;b->owner=&owner;b->rootRow=row;b->tuple=tuple;b->parent=parent;b->rootActor=&rootActor;b->role=role;
 p->messages=context.messages;p->coins=coins;p->stars=stars;
 append(context,*p);
 (role==Detail::Role::PlacedRoot?context.yoshiRootMask:context.yoshiChildMask)|=1u<<tuple;
 current(*p,false);return b;
}
}
Binding* beginPlacedRoot(LiveActor& actor,const JMapInfoIter& row){
 using namespace NativeKuriboPickups;
 auto& context=NativeCompositionPlacedCoin::composition(true);idle(context);
 auto* root=MR::getStageDataHolder();need(root,"actual stage root before Yoshi placed-root reservation");
 auto* owner=root->findPlacedStageDataHolder(row);need(owner,"original Yoshi root row owner");
 NativeOriginalStageComposition::YoshiFruitFields f;
 need(NativeOriginalStageComposition::inspectYoshiFruit(*owner,row,f)==NativeOriginalStageComposition::YoshiFruitStatus::Qualified&&
      f.tupleIndex<3&&f.expectedZone==6,"exact original Yoshi root tuple");
 const int ids[3]={188,191,192};need(f.placementId==ids[f.tupleIndex],"original Yoshi placement id");
 return reserve(actor,context,*root,*owner,row,f.tupleIndex,f.placementId,nullptr,actor,Detail::Role::PlacedRoot);
}
Binding* beginAttachedFruit(LiveActor& child,Binding& rootBinding,LiveActor& rootActor){
 using namespace NativeKuriboPickups;
 // selected scans real registry identities before dereferencing the caller's Binding.
 auto& parent=selected(&rootBinding,rootActor);auto& b=yoshiBinding(parent);
 need(parent.hostKind==Producer::HostKind::YoshiPlacedRoot&&b.role==Detail::Role::PlacedRoot&&
      parent.phase==Producer::Phase::Preparing&&!b.sealed&&&child!=&rootActor,
      "attached Fruit requires the actual preparing placed root");
 return reserve(child,*parent.registry,parent.root(),*b.owner,b.rootRow,b.tuple,parent.sourceId,&b,rootActor,Detail::Role::AttachedFruit);
}
void seal(Binding& binding,LiveActor& actor){
 using namespace NativeKuriboPickups;auto& p=selected(&binding,actor);auto& b=yoshiBinding(p);
 need(p.phase==Producer::Phase::Preparing&&!b.sealed&&actor.mModelManager,"Yoshi item seal requires genuine source model initialization");
 p.coins=MR::getCoinHolder();need(!p.coins||p.coins->getObjNum()==32,"actual lazy Coin32 after Yoshi model declaration");
 p.coinHost=p.coins?p.coins->findHostInfo(&actor):nullptr;p.starHost=p.stars->findHostInfo(&actor);
 need(Detail::declaration(b.role,p.coinHost,p.coinHost?p.coinHost->_4:0,p.coinHost?p.coinHost->_8:0,p.coinHost?p.coinHost->_C:0,
      p.starHost,p.starHost?p.starHost->_4:0,p.starHost?p.starHost->_8:0,p.starHost?p.starHost->_C:0),"actual Yoshi role HostInfo declaration1 absent");
 for(unsigned i=0;i<p.registry->size;++i){auto* q=p.registry->entries[i];if(q!=&p)
  need(q->key!=&actor&&(!p.coinHost||q->coinHost!=p.coinHost)&&(!p.starHost||q->starHost!=p.starHost),
       "Yoshi item actual native host collision");
 }
 if(b.role==Detail::Role::PlacedRoot){
  bool childComplete=false;
  for(unsigned i=0;i<p.registry->size;++i){auto* q=p.registry->entries[i];
   if(q->hostKind==Producer::HostKind::YoshiAttachedFruit&&q->yoshi&&q->yoshi->parent==&b&&q->phase==Producer::Phase::Prepared)childComplete=true;
  }
  need(childComplete,"placed-root source init must construct and initialize its attached Fruit");
 }
 b.sealed=true;p.phase=Producer::Phase::Prepared;current(p,false);
 OSReport("[native-composition-yoshi-item-owner] generation=%llu host=%p role=%s sourceId=%d tuple=%u coinHost=%p starHost=%p declaration=1 emissionAuthority=0\n",
          p.generation,&actor,b.role==Detail::Role::PlacedRoot?"PlacedRootStemCoin":"AttachedFruitStar",p.sourceId,b.tuple,p.coinHost,p.starHost);
}
void requireCurrent(const Binding* binding,const LiveActor& actor){selected(binding,actor);}
void invalidate(Binding*& binding,const LiveActor& actor){
 if(!binding)return;
 if(!NativeOriginalStageComposition::sourceSupportInputPhaseValid()){binding=nullptr;return;}
 using namespace NativeKuriboPickups;auto* context=registry();need(context&&context->composition,"Yoshi item invalidation without source scene");
 auto* p=findYoshiBinding(*context,binding,&actor);need(p,"foreign Yoshi item invalidation");
 if(p->phase==Producer::Phase::Invalidated){binding=nullptr;return;}
 current(*p,false);idle(*context);auto& b=yoshiBinding(*p);
 // Ownership is Context-only. Mark children invalid before a parent destructor can make their root dangling.
 if(p->hostKind==Producer::HostKind::YoshiPlacedRoot)
  for(unsigned i=0;i<context->size;++i){auto* child=context->entries[i];
   if(child->hostKind==Producer::HostKind::YoshiAttachedFruit&&child->yoshi&&child->yoshi->parent==&b){
    child->yoshi->invalid=true;child->phase=Producer::Phase::Invalidated;
   }
  }
 b.invalid=true;p->phase=Producer::Phase::Invalidated;binding=nullptr;
}
}


namespace NativeCompositionKickStoneRewards {
struct Binding {
 NativeKuriboPickups::Producer* producer=nullptr;
 const StageDataHolder* owner=nullptr;
 JMapInfoIter row;
 LiveActor* breakModel=nullptr;
 Detail::Emission emission;
 StarPiece* pendingStar=nullptr;
 bool sealed=false,invalid=false;
};
}
namespace NativeKuriboPickups { namespace {
using KickBinding=NativeCompositionKickStoneRewards::Binding;
KickBinding& kickBinding(Producer& p){
 need(p.hostKind==Producer::HostKind::KickStone&&p.kick,"actual KickStone typed binding absent");return *p.kick;
}
Producer* findKickBinding(Context& context,const KickBinding* binding,const LiveActor* actor){
 if(!binding||!actor)return nullptr;
 for(unsigned i=0;i<context.size;++i){auto* p=context.entries[i];if(p->hostKind==Producer::HostKind::KickStone&&p->kick==binding&&p->key==actor)return p;}
 return nullptr;
}
void kickCurrent(Producer& p,bool){
 auto& b=kickBinding(p);
 need(!b.invalid&&b.producer==&p&&p.kickActor==p.key&&p.kickRoot&&MR::getStageDataHolder()==p.kickRoot,
      "stale actual KickStone actor/root");
 need(!p.profile&&!p.takobo&&!p.plant&&!p.supportFlush&&!p.yoshi&&!p.supportActor&&!p.yoshiActor&&
      !p.coinHost&&!p.generatedCoin&&!p.authorizedCoin&&!p.coinAwards&&!p.coinRequests&&!p.coinAccepted,
      "KickStone acquired foreign or Coin authority");
 need(b.owner&&b.row.isValid()&&p.messages.owner==p.registry->messages.owner&&p.messages.epoch==p.registry->messages.epoch,
      "KickStone actual row/message provenance");
 NativeOriginalStageComposition::KickStoneFields f;
 need(NativeOriginalStageComposition::inspectKickStone(*b.owner,b.row,f)==NativeOriginalStageComposition::KickStoneStatus::Qualified&&
      f.tupleIndex==0&&f.expectedZone==6&&f.placementId==189&&p.sourceId==189&&f.args[0]==-1&&p.root().findPlacedStageDataHolder(b.row)==b.owner,
      "KickStone original tuple or resource profile changed");
 if(p.phase==Producer::Phase::Preparing){
  need(!b.sealed&&!b.breakModel&&!b.emission.consumed&&!p.launched&&!p.starAwards,"KickStone preparing phase acquired emission");
  return;
 }
 need(p.phase==Producer::Phase::Prepared&&b.sealed&&p.kickActor->mModelManager&&b.breakModel&&
      b.breakModel!=p.kickActor&&b.breakModel->mModelManager,"KickStone genuine source model and BreakModel not sealed");
 auto* coins=MR::getCoinHolder();auto* ch=coins?coins->findHostInfo(p.key):nullptr;auto* sh=p.stars->findHostInfo(p.key);
 need(NativeCompositionKickStoneRewards::Detail::declaration(ch,sh,sh?sh->_4:0,sh?sh->_8:0,sh?sh->_C:0,p.launched,p.starAwards)&&
      p.starHost==sh&&sh->mObj==p.key,"KickStone native Star1 declaration/counters changed");
 need((!p.launched||b.emission.consumed)&&(!b.emission.dispatched||p.launched==1),"KickStone authority/ticket phase mismatch");
 if(b.pendingStar)need(p.registry->activeSourceEmission==&p&&b.emission.consumed,"foreign or stale KickStone native emission");
}
void destroyKick(Producer& p){if(p.kick){p.kick->invalid=true;p.kick->producer=nullptr;delete p.kick;p.kick=nullptr;}}
void kickPreflightStar(Producer& p){
 auto& b=kickBinding(p);
 need(b.sealed&&!b.invalid&&b.emission.consumed&&!b.emission.dispatched&&p.registry->activeSourceEmission==&p&&
      !p.registry->activeCoin&&!p.registry->activeStar&&!p.registry->activeFollowStar&&!p.registry->activePlaced&&!p.registry->pendingPlaced,
      "unreserved/reentrant KickStone source emission");
 need(!p.launched&&!p.starAwards&&p.starHost&&p.starHost->_4==1&&!p.starHost->_8&&!p.starHost->_C&&p.stars->getObjNum()==70,
      "KickStone Star1 authority already consumed");
 need(b.pendingStar&&p.stars->getDeadStarPiece()==b.pendingStar&&MR::isDead(b.pendingStar),"actual dead Star member changed");
 NativeCompositionKickStone::requireSourceKickStoneBreakEmission(p.actor(),*b.breakModel);
}
void kickAfterStar(Producer& p,StarPiece& piece){
 auto& b=kickBinding(p);
 need(b.sealed&&!b.invalid&&b.emission.consumed&&!b.emission.dispatched&&p.registry->activeSourceEmission==&p&&
      b.pendingStar==&piece&&!p.launched&&p.stars->hasActor(&piece)&&piece.mHostInfo==p.starHost&&!MR::isDead(&piece),
      "KickStone launch did not use the single actual reserved pool member");
 p.tickets[0]={&piece,false};p.launched=1;b.emission.dispatched=true;
}
}}
namespace NativeCompositionKickStoneRewards {
namespace {
using namespace NativeKuriboPickups;
Producer& selected(const Binding* binding,const LiveActor& actor){
 auto* context=registry();need(context&&context->composition&&binding,"KickStone binding without actual scene");
 auto* p=findKickBinding(*context,binding,&actor);need(p,"foreign/stale KickStone binding or actor");current(*p,false);return *p;
}
bool busy(Context& context){return context.activeSourceEmission||context.activeCoin||context.activeStar||context.activePlaced||context.pendingPlaced;}
}
Binding* begin(LiveActor& actor,const JMapInfoIter& row){
 using namespace NativeKuriboPickups;
 auto& context=NativeCompositionPlacedCoin::composition(true);need(!busy(context),"KickStone reservation during source transaction");
 auto* root=MR::getStageDataHolder();need(root,"KickStone actual scene root absent");auto* owner=root->findPlacedStageDataHolder(row);need(owner,"KickStone actual row owner absent");
 NativeOriginalStageComposition::KickStoneFields f;
 need(NativeOriginalStageComposition::inspectKickStone(*owner,row,f)==NativeOriginalStageComposition::KickStoneStatus::Qualified&&
      f.tupleIndex==0&&f.expectedZone==6&&f.placementId==189&&f.args[0]==-1,"exact KickStone source tuple before effects");
 need(Detail::canReserve(retainedSize(context),legacySize(context),kickCount(context))&&!byHost(&actor)&&!actor.mModelManager&&!actor.mSoundObject,
      "duplicate/surplus or initialized KickStone host before source declarations");
 auto* stars=MR::getStarPieceDirector();auto* coins=MR::getCoinHolder();
 need(stars&&stars->getObjNum()==70&&(!coins||coins->getObjNum()==32)&&!stars->findHostInfo(&actor)&&(!coins||!coins->findHostInfo(&actor)),
      "actual native pools before KickStone source Star1 declaration");
 auto* b=new Binding;need(b,"KickStone binding allocation");auto* p=new Producer(actor,*root,context.result,context.generation,189,b);need(p,"KickStone producer allocation");
 b->producer=p;b->owner=owner;b->row=row;p->messages=context.messages;p->stars=stars;p->coins=coins;
 append(context,*p);
 p->actionArchive=MR::mountArchive("/AudioRes/Info/ActionSound.arc",nullptr);need(p->actionArchive,"actual shared pickup ActionSound absent");
 void* bytes=p->actionArchive->getResource("ActionSound.bcsv");need(bytes&&p->actionTable.attach(bytes),"actual shared pickup ActionSound table absent");
 // All three shared cue records stay complete if a later legacy producer borrows this real table.
 readCue(*p,0,"Coin","SyCoin",3029,2,"SE_SY_COIN");readCue(*p,1,"StarPiece","OjStarPieceBurst",3351,0,"SE_OJ_STAR_PIECE_BURST");readCue(*p,2,"StarPiece","OjStarPieceBurstW",3352,0,"SE_OJ_STAR_PIECE_BURST_W");
 current(*p,false);return b;
}
void seal(Binding& binding,LiveActor& actor,LiveActor* actualBreakModel){
 using namespace NativeKuriboPickups;auto& p=selected(&binding,actor);auto& b=kickBinding(p);
 need(p.phase==Producer::Phase::Preparing&&!b.sealed&&actor.mModelManager&&actualBreakModel&&actualBreakModel!=&actor&&
      actualBreakModel->mModelManager&&MR::isDead(actualBreakModel)&&!MR::isDead(&actor),"genuine source KickStone/BreakModel before seal");
 p.coins=MR::getCoinHolder();need(!p.coins||p.coins->getObjNum()==32,"actual shared lazy Coin32");
 p.coinHost=p.coins?p.coins->findHostInfo(&actor):nullptr;p.starHost=p.stars->findHostInfo(&actor);
 need(Detail::declaration(p.coinHost,p.starHost,p.starHost?p.starHost->_4:0,p.starHost?p.starHost->_8:0,p.starHost?p.starHost->_C:0,0,0)&&
      p.starHost->mObj==&actor&&!p.starHost->_8&&!p.starHost->_C,"genuine source KickStone Star1 declaration absent");
 for(unsigned i=0;i<p.registry->size;++i){auto* q=p.registry->entries[i];if(q!=&p)need(q->key!=actualBreakModel&&q->starHost!=p.starHost,"KickStone BreakModel or HostInfo aliases another source producer");}
 b.breakModel=actualBreakModel;b.sealed=true;p.phase=Producer::Phase::Prepared;current(p,false);
 OSReport("[native-composition-kick-stone-item-owner] generation=%llu host=%p breakModel=%p sourceId=189 declaredStar=1 emissionAuthority=1\n",p.generation,&actor,actualBreakModel);
}
void requireCurrent(const Binding* binding,const LiveActor& actor){selected(binding,actor);}
void emitBreakStarPiece(Binding& binding,LiveActor& actor,LiveActor& actualBreakModel){
 using namespace NativeKuriboPickups;auto& p=selected(&binding,actor);auto& b=kickBinding(p);current(p,true);
 need(b.sealed&&b.breakModel==&actualBreakModel,"foreign BreakModel before KickStone dispatch");
 NativeCompositionKickStone::requireSourceKickStoneBreakEmission(actor,actualBreakModel);
 const bool eligible=!p.launched&&!p.starAwards&&p.starHost&&p.starHost->_4==1&&!p.starHost->_8&&!p.starHost->_C;
 need(b.emission.reserve(eligible,busy(*p.registry)),"duplicate/reentrant/ineligible KickStone emission before native effects");
 b.pendingStar=p.stars->getDeadStarPiece();need(b.pendingStar,"actual source Star pool exhausted");
 p.registry->activeSourceEmission=&p;
 // Source801B3B04/B0C ->807DACE4/ACE8 raw41200000/42200000: f1=10, f2=40; BL801B3B1C ->8004DA50.
 need(MR::appearStarPiece(&actor,actor.mPosition,1,10.0f,40.0f,false),"actual native KickStone Star1 dispatch failed");
 need(b.emission.dispatched&&p.launched==1&&p.registry->activeSourceEmission==&p&&p.starHost->_8+p.starHost->_C==1,
      "KickStone native dispatch did not create the single real ticket");
 b.pendingStar=nullptr;p.registry->activeSourceEmission=nullptr;current(p,true);
 // Caller retains source order: actualBreakModel.appear AFTER this dispatch, then source final Nerve.
}
void invalidate(Binding*& binding,const LiveActor& actor){
 if(!binding)return;
 if(!NativeOriginalStageComposition::sourceSupportInputPhaseValid()){binding=nullptr;return;}
 using namespace NativeKuriboPickups;auto* context=registry();need(context&&context->composition,"KickStone invalidation without current scene");
 auto* p=findKickBinding(*context,binding,&actor);need(p,"foreign KickStone invalidation");
 if(p->phase==Producer::Phase::Invalidated){binding=nullptr;return;}
 current(*p,false);need(!busy(*context),"KickStone invalidation during actual source transaction");
 auto& b=kickBinding(*p);b.invalid=true;p->phase=Producer::Phase::Invalidated;binding=nullptr;
}
}

namespace NativeScenarioTakoboLedger {
using namespace NativeKuriboPickups;
Limits limits(){
 Limits out;out.contextBytes=sizeof(Context);out.contextAlign=alignof(Context);
 out.producerBytes=sizeof(Producer);out.producerAlign=alignof(Producer);out.producerPointerBytes=sizeof(Producer*);
 out.dynamicProducerStorage=true;
 out.retainedLegacyProducers=Policy::RetainedLegacy;out.retainedNonPlantProducers=Policy::RetainedNonPlant;out.retainedPlantProducers=Policy::RetainedPlant;out.retainedSupportFlushProducers=Policy::RetainedSupport;
 out.retainedYoshiPerRole=Policy::YoshiPerRole;out.retainedKickProducers=Policy::Kick;
 out.coinMaximumPerInstance=1;out.starMaximumPerInstance=3;out.nativeCoinMembers=32;out.nativeStarMembers=70;return out;
}
void requireAvailable(const JMapInfoIter& row){
 need(NativeOriginalStageComposition::sourceScenarioTakoboPlacement(row),"Scenario ledger reservation needs authenticated exact placement");
 int id=-1;need(row.getValue<int>("l_id",&id)&&id>=0,"actual family placement id after authority");
 auto* owner=registry();need(owner&&owner->composition,"Scenario ledger actual registry/per-instance storage capacity required");
 need(!owner->activeCoin&&!owner->activeStar&&!owner->activePlaced&&!owner->pendingPlaced&&!owner->activeSourceEmission&&!owner->activeFollowStar,"Scenario ledger reservation overlaps native transaction");
 need(Policy::scenarioReservation(legacySize(*owner),sourceProducerCount(*owner,false),sourceProducerCount(*owner,true),supportFlushCount(*owner)),"Scenario dynamic storage/retained partitions unavailable");
 bool common=false;for(unsigned i=0;i<owner->size;++i){const auto* p=owner->entries[i];
  common|=p&&p->hostKind==Producer::HostKind::Takobo160&&p->sourceId==160&&p->phase==Producer::Phase::Prepared;
  if(p&&scenarioKind(p->hostKind))need(!(p->scenarioPlacement.table==row.mInfo&&p->scenarioPlacement.row==row.mIndex),"Scenario duplicate role/row before Profile allocation");
 }
 need(common,"genuine Common Takobo producer must exist before new source Profile");
 auto* coins=MR::getCoinHolder();auto* stars=MR::getStarPieceDirector();need(coins&&stars&&coins->getObjNum()==32&&stars->getObjNum()==70,"Scenario real pools32/70 before actor effects");
 totals(*owner);ensureProducerSlot(*owner);
}
Producer* reserve(NativeOriginalTakobo::Profile& p){
 // This return value is obtained from the real SDI, never supplied as a caller capability.
 const auto key=NativeOriginalStageComposition::requireSourceScenarioTakoboProfilePlacement(&p);
 need(validScenarioKey(key),"family full ProfileBound placement identity before fields");
 auto* owner=registry();need(owner&&owner->composition,"Scenario per-instance storage capacity already reserved");
 need(!owner->activeCoin&&!owner->activeStar&&!owner->activePlaced&&!owner->pendingPlaced&&!owner->activeSourceEmission&&!owner->activeFollowStar,"Scenario reservation transaction overlap");
 need(Policy::scenarioReservation(legacySize(*owner),sourceProducerCount(*owner,false),sourceProducerCount(*owner,true),supportFlushCount(*owner)),"Scenario actual dynamic storage/retained capacity changed before allocation");
 for(unsigned i=0;i<owner->size;++i){const auto* prior=owner->entries[i];
  need(prior&&prior->key!=&p.actor&&prior->takobo!=&p,"Scenario duplicate actual actor/Profile before allocation");
  if(scenarioKind(prior->hostKind))need(!sameScenarioKey(prior->scenarioPlacement,key),"Scenario duplicate role/full placement before allocation");
 }
 need(p.actor.mNativeG2Profile==&p&&p.generation==key.generation&&key.generation==owner->generation&&p.root==MR::getStageDataHolder()&&p.scene.owner==owner->messages.owner&&p.scene.epoch==owner->messages.epoch&&!p.actor.mModelManager&&!p.actor.mSoundObject&&!p.ink&&!p.inkCount&&!byHost(&p.actor),"Scenario actual uninitialized actor/Profile/source key identity");
 auto* coins=MR::getCoinHolder();auto* stars=MR::getStarPieceDirector();need(coins&&stars&&coins->getObjNum()==32&&stars->getObjNum()==70&&!coins->findHostInfo(&p.actor)&&!stars->findHostInfo(&p.actor),"Scenario real pools/no prior declaration");
 Producer* audio=nullptr;for(unsigned i=0;i<owner->size;++i){auto* a=owner->entries[i];if(a&&a->hostKind==Producer::HostKind::Takobo160&&a->sourceId==160&&a->phase==Producer::Phase::Prepared&&a->actionArchive)audio=a;}
 need(audio,"Scenario real Common pickup audio owner required before allocation");
 ensureProducerSlot(*owner);
 auto* h=new Producer(p,owner->result);need(h,"Scenario actual producer allocation");h->hostKind=Producer::HostKind::TakoboScenario;h->sourceId=key.placementId;h->scenarioPlacement=key;h->coins=coins;h->stars=stars;h->messages=owner->messages;h->actionArchive=audio->actionArchive;for(unsigned i=0;i<3;++i)h->cues[i]=audio->cues[i];
 append(*owner,*h);current(*h,false);return h;
}
void requirePrepared(const Producer* candidate,const NativeOriginalTakobo::Profile* profile){
 const auto key=NativeOriginalStageComposition::requireSourceScenarioTakoboProfilePlacement(profile);
 auto* owner=registry();need(owner&&owner->composition&&candidate,"Scenario prepared needs current registry before candidate borrow");
 Producer* found=nullptr;for(unsigned i=0;i<owner->size;++i)if(owner->entries[i]==candidate)found=owner->entries[i];
 need(found&&scenarioKind(found->hostKind)&&scenarioIdentity(*found)&&sameScenarioKey(key,found->scenarioPlacement)&&found->takobo==profile&&found->phase==Producer::Phase::Prepared,"Scenario exact prepared role/key/Profile");
 current(*found,false);auto& p=*found;auto* ch=p.coins->findHostInfo(p.key);auto* sh=p.stars->findHostInfo(p.key);
 need(ch&&sh&&p.coinHost==ch&&p.starHost==sh&&ch->mHostActor==p.key&&sh->mObj==p.key&&Policy::hostCounters(ch->_4,ch->_8,ch->_C,sh->_4,sh->_8,sh->_C,p.launched,p.starAwards,p.coinRequests,p.coinAccepted,p.coinAwards),"Scenario actual native host counters/identity");
}
void retire(Producer* candidate,const NativeOriginalTakobo::Profile* profile){
 // Matching SDI POD identifies the candidate before this borrow. No live SDI bridge/SDK lease.
 need(candidate&&scenarioKind(candidate->hostKind)&&scenarioIdentity(*candidate),"Scenario retirement wrong typed producer/key");
 if(candidate->phase==Producer::Phase::Invalidated){need(!candidate->takobo,"Scenario retired Profile reference retained");return;}
 need(candidate->takobo==profile&&candidate->registry,"Scenario retirement owner/Profile mismatch");auto* owner=candidate->registry;
 need(owner->composition&&candidate->scenarioPlacement.generation==owner->generation&&candidate->messages.owner==owner->messages.owner&&candidate->messages.epoch==owner->messages.epoch,"Scenario retirement stored generation/token identity");
 bool found=false;for(unsigned i=0;i<owner->size;++i)found|=owner->entries[i]==candidate;
 need(found&&!owner->activeCoin&&!owner->activeStar&&!owner->activePlaced&&!owner->pendingPlaced&&!owner->activeSourceEmission&&!owner->activeFollowStar,"Scenario retirement during active native transaction");
 candidate->phase=Producer::Phase::Invalidated;candidate->takobo=nullptr; // Keep own key/counters/slot tombstone.
}
}
