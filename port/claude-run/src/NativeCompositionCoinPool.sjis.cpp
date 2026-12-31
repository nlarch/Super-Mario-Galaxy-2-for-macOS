#include <cstdlib>
namespace MR { void incCoin(int); }
class JAISoundHandle;
namespace MR { JAISoundHandle* startSystemSE(const char*, int, int); }
#include <cstdio>
#include "NativeCompositionPipeScene.hpp"
#include "NativeCompositionCoinPool.hpp"
#include "NativeCompositionGeneratedCoinLifecycle.hpp"
#include "NativeTakoboCoinBoundary.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeSceneMessages.hpp"
#include "NativeHudData.hpp"
#include "NativeCoinConsumer.hpp"
#include "NativeKuriboPickups.hpp"
#include "Game/MapObj/Coin.hpp"
#include "Game/MapObj/CoinHolder.hpp"
#include "Game/Scene/SceneDataInitializer.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/LiveActor/FlashingCtrl.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/NPC/EventDirector.hpp"
#include "Game/Util.hpp"
#include <revolution/os.h>
#include <cstdlib>

namespace NativeCompositionCoinPool {
namespace {
void require(bool value,const char* reason){
    if(!value){OSPanic(__FILE__,__LINE__,"composition Coin pool/boundary: %s",reason);std::abort();}
}
// Only a synchronous constructor transaction, never pool readiness or gameplay ownership.
struct Constructor {
    CoinHolder* holder=nullptr;
    SceneDataInitializer* initializer=nullptr;
    NativeHudData::SceneResult* result=nullptr;
    NativeSceneMessages::SceneToken messages;
    const OSThread* thread=nullptr;
    Coin* witnessed[32]={};
    unsigned count=0;
} constructor;
struct Scene {
    SceneDataInitializer* initializer=nullptr;
    NativeHudData::SceneResult* result=nullptr;
    NativeSceneMessages::SceneToken messages;
};
Scene validateScene(){
    require(requested(),"constructor outside exact composition profile");
    // Actual SDI context validates its nonzero generation and owner thread, before borrows.
    require(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"missing actual SDI owner/generation/thread phase");
    require(MR::isExistSceneObj(SceneObj_SceneDataInitializer),"actual scene initializer absent");
    Scene scene;scene.initializer=MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer);
    require(scene.initializer,"actual initializer null");
    auto* objects=MR::getGameSystemObjHolder();
    require(objects&&objects->mMessageHolder,"actual MessageHolder absent");
    require(NativeSceneMessages::sceneToken(*objects->mMessageHolder,scene.messages)==NativeSceneMessages::Status::Ok&&
        scene.messages.owner==objects->mMessageHolder&&scene.messages.epoch,"actual initialized scene-message lifetime required");
    require(MR::isEqualStageName("IslandFleetGalaxy")&&MR::getCurrentScenarioNo()==1,"unqualified stage/scenario");
    require(MR::isExistSceneObj(SceneObj_ScenePlayingResult)&&!MR::isExistSceneObj(SceneObj_35),"actual normal result/absence of reserved Score owner required");
    auto* base=MR::getSceneObj<ScenePlayingResult>(SceneObj_ScenePlayingResult);require(base,"result null");
    scene.result=static_cast<NativeHudData::SceneResult*>(base); // Accepted actual factory, no Wii layout.
    require(&NativeHudData::currentStageFields()==&scene.result->g2&&scene.result->g2.padMode==0,"actual normal result factory/profile");
    return scene;
}
void current(){
    require(constructor.holder&&constructor.initializer&&constructor.result&&constructor.messages.epoch,
        "no native CoinHolder constructor authority");
    require(constructor.thread&&constructor.thread==OSGetCurrentThread(),"constructor thread mismatch");
    const auto scene=validateScene();
    require(scene.initializer==constructor.initializer&&scene.result==constructor.result&&
        scene.messages.owner==constructor.messages.owner&&scene.messages.epoch==constructor.messages.epoch,
        "constructor scene/message lifetime changed");
    // SceneObjHolder publishes only after native init returns; no premature singleton borrow.
    require(!MR::isExistSceneObj(SceneObj_CoinHolder),"CoinHolder unexpectedly published during constructor");
}
void witness(Coin& coin,const JMapInfoIter& row){
    current();
    require(!MR::isValidInfo(row),"placed/group Coin not admitted by unassigned constructor authority");
    require(constructor.count<32&&constructor.holder->getObjNum()==static_cast<int>(constructor.count),"native Coin32 constructor/registration order changed");
    require(!coin.mHostInfo&&!coin.mIsPurpleCoin,"pool Coin must be normal and unattributed before init");
    require(!constructor.holder->hasActor(&coin),"Coin already registered");
    for(unsigned i=0;i<constructor.count;++i)require(constructor.witnessed[i]!=&coin,"Coin constructor reused");
    constructor.witnessed[constructor.count++]=&coin;
}
class CoinGot final:public Nerve {
public:void execute(Spine*)const override {} // Closed G2 8028DD90 is exactly BLR.
};
const CoinGot got;
}
bool requested(){return NativeOriginalStageComposition::requested();}
void beginConstructor(CoinHolder& holder){
    require(!constructor.holder,"reentrant native CoinHolder constructor");
    const auto scene=validateScene();const auto* thread=OSGetCurrentThread();require(thread,"scene thread absent");
    require(!MR::isExistSceneObj(SceneObj_CoinHolder),"cannot replace an already published native CoinHolder");
    require(holder.getObjNum()==0&&holder.mHostInfoCount==0&&holder.mHostInfoArr,"native Holder must begin empty with real host storage");
    constructor={};constructor.holder=&holder;constructor.initializer=scene.initializer;constructor.result=scene.result;
    constructor.messages=scene.messages;constructor.thread=thread;
}
void finishConstructor(CoinHolder& holder){
    require(constructor.holder==&holder,"wrong constructor Holder");current();
    require(constructor.count==32&&holder.getObjNum()==32&&holder.mHostInfoCount==0,"native pool32/zero declarations not established");
    for(int i=0;i<32;++i){
        auto* coin=static_cast<Coin*>(holder.getActor(i));
        require(coin&&coin==constructor.witnessed[i]&&MR::isDead(coin)&&!coin->mHostInfo&&!coin->mIsPurpleCoin&&
            coin->mModelManager&&coin->mBinder&&coin->mSoundObject&&coin->getSensorKeeper()&&coin->mFlashCtrl,
            "real Coin32 member/dead/unassigned/model/binder/sound/sensor/flash contract");
    }
    OSReport("[native-composition-coin-pool] initializer=%p messageEpoch=%llu holder=%p members=32 deadHostNull=32 constructorOnly=1 noRewardAuthority=1\n",
        constructor.initializer,static_cast<unsigned long long>(constructor.messages.epoch),&holder);
    // No pointer/capability is retained across placement or teardown.
    constructor={};
}
void initCoin(Coin& coin,const JMapInfoIter& row){
    const bool diagGroup=std::getenv("PETARI_DIAG_PLACEMENT")&&!constructor.holder;
    if(!diagGroup)witness(coin,row);
    NativeOriginalStageComposition::ensureSourceCoinFollowPass();
    MR::initDefaultPos(&coin,row);
    require(coin.mScale.x==1.0f && coin.mScale.y==1.0f && coin.mScale.z==1.0f,"Coin source scale outside S1");
    coin.initModelManagerWithAnm("Coin",nullptr,false);
    ResourceHolder* resource=MR::getResourceHolder(&coin);require(resource && resource->mModelResTable->mCount==1,"Coin model resource contract");
    const ResTable* absent[]={resource->mMotionResTable,resource->mBtkResTable,resource->mBpkResTable,resource->mBtpResTable,resource->mBlkResTable,resource->mBrkResTable,resource->mBasResTable,resource->mBmtResTable,resource->mBvaResTable,resource->mBanmtResTable};
    for (const ResTable* table:absent) require(!table || table->mCount==0,"Coin fallback has unadopted animation");
    const char* files[]={"InitActor.bcsv","InitSensor.bcsv","InitCollision.bcsv","InitSwitch.bcsv","InitScale.bcsv","ActionFlagCtrl.bcsv","ActionFootPrintCtrl.bcsv","PadAndCameraCtrl.bcsv","ActionScreenBlurCtrl.bcsv","ActorHitReactionCtrl.bcsv","ItemGenerator.bcsv","ActorParam.bcsv","ActionBgmCtrl.bcsv"};
    for (const char* file:files) require(!MR::isExistFileInArc(resource,"%s",file),"Coin fallback table unexpectedly present");
    MR::connectToSceneItemStrongLight(&coin);coin.initHitSensor(1);
    MR::addHitSensor(&coin,"coin",ATYPE_COIN,4,55.0f,TVec3f(0.0f,70.0f,0.0f));
    coin.initBinder(55.0f,70.0f,0);
    MR::initStarPointerTarget(&coin,55.0f,TVec3f(0.0f,70.0f,0.0f));
    MR::setClippingFar100m(&coin);coin.initEffectKeeper(0,nullptr,false);coin.initSound(1,false);
    if (MR::isValidInfo(row)) coin.setShadowAndPoseModeFromJMapIter(row);
    require(diagGroup||(!coin._BA && !coin.mIsNeedBubble),"Coin exact arg4/7 branch changed");
    coin.initShadow(row);coin.mFlashCtrl=new FlashingCtrl(&coin,true);
    MR::tryCreateMirrorActor(&coin,"Coin");
    // The original Coin.cpp continues with its real Nerve/appear/switch suffix.
}
}
static Coin* sG2DiagCoin=nullptr;
namespace NativeCompositionCoinPool {
void appearCoin(Coin& coin){
    if(std::getenv("PETARI_DIAG_COIN_GRAB"))sG2DiagCoin=&coin;
    if (coin.isNerve(&NativeCompositionGeneratedCoinLifecycle::actualGot(coin))) return;
    NativeTakoboRewards::requireCoin(coin,NativeTakoboRewards::CoinOperation::Appearance);
    NativeCoinConsumer::appearCoinProfile(coin); // Whole closed G2 appearance, no placed Services.
}
bool getCoin(Coin& coin,HitSensor* sender,HitSensor* receiver){
    std::fprintf(stderr,"[diag-coin] prise piece du pool %.0f,%.0f,%.0f\n",coin.mPosition.x,coin.mPosition.y,coin.mPosition.z);
    if(&coin==sG2DiagCoin)sG2DiagCoin=nullptr;
    if(std::getenv("PETARI_DIAG_PLACEMENT")){if(!coin.isNerve(&got)){coin.setNerve(&got);MR::incCoin(1);MR::startSystemSE("SE_SY_COIN",-1,-1);coin.makeActorDead();}return true;}
    NativeTakoboRewards::requireCoin(coin,NativeTakoboRewards::CoinOperation::Get);
    require(NativeKuriboPickups::requestGeneratedCoin(coin,sender,receiver,got)==NativeKuriboPickups::Route::Accepted,
        "actual generated Get route not Accepted; never fallback to placed Services");
    return true;
}
void noticeCoin(Coin& coin){
    if(std::getenv("PETARI_DIAG_PLACEMENT"))return;
    NativeTakoboRewards::requireCoin(coin,NativeTakoboRewards::CoinOperation::Notice);
    require(NativeKuriboPickups::noticeGeneratedCoin(coin)==NativeKuriboPickups::Route::Accepted,
        "actual generated notice route not Accepted; never fallback to placed Services");
}
}

const void* g2DiagCoinPos(TVec3f& out){if(!sG2DiagCoin||MR::isDead(sG2DiagCoin))return nullptr;out=sG2DiagCoin->mPosition;return sG2DiagCoin;}
namespace NativeCompositionGeneratedCoinLifecycle {
const Nerve& actualGot(const Coin& coin){
    using namespace NativeCompositionCoinPool;
    require(requested(),"generated Coin lifecycle outside composition");
    require(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"actual SDI owner/generation/thread before generated lifecycle borrow");
    if (constructor.holder) {
        current();
        require(constructor.count>0&&constructor.count<=32,"missing constructor witness ordinal");
        require(constructor.witnessed[constructor.count-1]==&coin&&
            constructor.holder->getObjNum()==static_cast<int>(constructor.count)-1,
            "constructor lifecycle must be the exact current native child before register");
        require(!coin.mHostInfo&&!coin.mIsPurpleCoin&&coin.mModelManager&&coin.mBinder&&coin.mSoundObject&&
            coin.getSensorKeeper()&&coin.mFlashCtrl&&coin.mSpine,
            "constructor Coin lifecycle requires real hostNULL core/Nerve after init");
    } else {
        requireActor(coin);
    }
    return got; // This very native Got BLR is also passed to requestGeneratedCoin by getCoin above.
}
}
