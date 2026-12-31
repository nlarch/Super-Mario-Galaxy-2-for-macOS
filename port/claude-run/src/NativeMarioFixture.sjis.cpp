bool v1DrapeauOuverture(int poser);
void v1StoryBookTextPrepare();
void v1StoryBookTextTest(const char*, int, bool);
namespace InformationObserverFunction { void explainInvincible(); }
namespace MR { void explainOneUpIfAtFirst(); }
void v1SauverPartie();
#include <cstdlib>
#include <cstring>
static bool v1Ordinaire(const char* s){return std::getenv("PETARI_V1")&&s&&*s&&std::strcmp(s,"IslandFleetGalaxy")!=0;}
namespace MR { void forceOpenWipeFade(); }
extern bool gV1SceneOrdinaire;
bool gDiagRetried=false;
#include "Game/Util/SystemUtil.hpp"
#include "Game/Util/JMapIdInfo.hpp"
bool gDiagRestartQueued=false;
namespace NativeMarioFixture{void doRestartAfterMissDiag();}
bool gDiagSceneRetiring=false;
namespace MR { void initEventSystemAfterPlacement(); void initStarPointerGameScene(); void setStarPointerCameraMtxAtGameScene(); }
#include "Game/System/GameSequenceDirector.hpp"
#include "Game/System/GameSequenceProgress.hpp"
#include "Game/System/StarPointerOnOffController.hpp"
#include <cstdlib>
#include <cstdio>
#include "Game/Screen/GameStageClearSequence.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include <JSystem/JGeometry/TVec.hpp>
namespace MR { s32 getCoinNum(); s32 getStarPieceNum(); }
namespace MR{bool isDemoActive();}
void diagObserveBoundDriver();
const void* g2DiagCoinPos(TVec3f& out);
const void* g2DiagStarPos(TVec3f& out);
bool g2DiagGroupStarPos(TVec3f& out);
static void diagTeleport(unsigned long long tick){
    if(const char* lv=std::getenv("PETARI_V1_LIVRE")){unsigned long long at=0;char label[64]={0};int zone=0;if(std::sscanf(lv,"%llu:%63[^:]:%d",&at,label,&zone)>=2){if(tick==at)v1StoryBookTextTest(label,zone,true);else if(tick==at+300||tick==at+600)v1StoryBookTextTest(label,zone,false);}}
    if(const char* inv=std::getenv("PETARI_V1_INFO_INV")){if(tick==std::strtoull(inv,nullptr,10)){std::fprintf(stderr,"[v1-info] essai explainInvincible image=%llu\n",tick);InformationObserverFunction::explainInvincible();}}
    if(const char* inf=std::getenv("PETARI_V1_INFO")){const unsigned long long at=std::strtoull(inf,nullptr,10);if(tick==at||tick==at+900||tick==at+3000){std::fprintf(stderr,"[v1-info] essai explainOneUpIfAtFirst image=%llu\n",tick);MR::explainOneUpIfAtFirst();}}
    if(const char* g=std::getenv("PETARI_DIAG_STAR_GRAB")){static int seen=0;static const void* last=nullptr;TVec3f c;const void* id=g2DiagStarPos(c);if(id!=last){last=id;seen=0;}int n=0;unsigned long long w0=0,w1=~0ull;std::sscanf(g,"%d:%llu:%llu",&n,&w0,&w1);if(id&&tick>=w0&&tick<=w1&&++seen>=n&&seen<n+20){MR::setPlayerPos(c);if(seen==n)std::fprintf(stderr,"[diag-star] Mario sur le Star Bit lance %.0f,%.0f,%.0f image %llu\n",c.x,c.y,c.z,tick);}}
    if(const char* g=std::getenv("PETARI_DIAG_STAR_PLACED")){TVec3f c;const unsigned long long t0=std::strtoull(g,nullptr,10);if(tick>=t0&&tick<t0+20&&g2DiagGroupStarPos(c)){MR::setPlayerPos(c);if(tick==t0)std::fprintf(stderr,"[diag-star] Mario sur le Star Bit place %.0f,%.0f,%.0f image %llu\n",c.x,c.y,c.z,tick);}}
    if(const char* g=std::getenv("PETARI_DIAG_COIN_GRAB")){static int seen=0;static const void* last=nullptr;TVec3f c;const void* id=g2DiagCoinPos(c);if(id!=last){last=id;seen=0;}const int n=std::atoi(g);if(id&&++seen>=n&&seen<n+20){MR::setPlayerPos(c);if(seen==n)std::fprintf(stderr,"[diag-coin] Mario sur la piece %.0f,%.0f,%.0f image %llu\n",c.x,c.y,c.z,tick);}}
    if(const char* k=std::getenv("PETARI_DIAG_MORT")){static bool done=false;if(!done&&tick==std::strtoull(k,nullptr,10)){done=true;std::fprintf(stderr,"[diag-mort] forceKillPlayerByAbyss, image %llu\n",tick);MR::forceKillPlayerByAbyss();}}
    if(tick%60==0&&std::getenv("PETARI_DIAG_SPIN_TRACE"))diagObserveBoundDriver();
    if((tick%60==0||tick<=3)&&std::getenv("PETARI_DIAG_PLACEMENT")){const TVec3f* m=MR::getPlayerPos();std::fprintf(stderr,"[diag-stat] tick=%llu pieces=%d starbits=%d mario=%.0f,%.0f,%.0f demo=%d\n",tick,int(MR::getCoinNum()),int(MR::getStarPieceNum()),m->x,m->y,m->z,int(MR::isDemoActive()));}
    if(const char* to=std::getenv("PETARI_DIAG_TP_LOOP")){unsigned long long from=0;float x=0,y=0,z=0;if(std::sscanf(to,"%llu:%f,%f,%f",&from,&x,&y,&z)==4&&tick>=from&&tick%30==0){TVec3f pos(x,y,z);MR::setPlayerPos(pos);}}
    const char* at=std::getenv("PETARI_DIAG_TP");
    while(at&&*at){
        unsigned long long when=0;float x=0,y=0,z=0;int used=0;
        if(std::sscanf(at,"%llu:%f,%f,%f%n",&when,&x,&y,&z,&used)!=4)return;
        if(when==tick){TVec3f pos(x,y,z);MR::setPlayerPos(pos);std::fprintf(stderr,"[diag-tp] tick=%llu %.0f %.0f %.0f\n",tick,x,y,z);}
        at+=used;if(*at==';')++at;
    }
}
void v1VillageChuteTest(unsigned);
void v1VillageOublierChutes();
void AudG2SoundLayerTick();
void v1OuvrirBlancSiCarte();
#include "NativeOriginalStageComposition.hpp"
#include "NativeScenarioTakoboTokenLifecycleV4.hpp"
#include "NativeSceneMessages.hpp"
#include "NativeCompositionStarPool.hpp"
#include "NativeCompositionAvatarBoundary.hpp"
#include "NativeCompositionSupportTicoBoundary.hpp"
#include "NativeSourceDreamerPlayResult.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/Scene/SceneDataInitializer.hpp"
#include "Game/MapObj/StarPieceDirector.hpp"
#include "NativeOriginalCameraAreas.hpp"
#include "NativeOriginalPipe.hpp"
#include "NativeOriginalSky.hpp"
#include "NativeCoinConsumer.hpp"
#include "NativeOriginalKuriboConsumer.hpp"
#include "NativeMarioStartup.hpp"
#include "NativeMarioRestart.hpp"
#include "NativeOriginalTerrain.hpp"
#include "Game/LiveActor/Binder.hpp"
#include "Game/Gravity/GravityInfo.hpp"
#include "Game/Util/GravityUtil.hpp"
#include "Game/System/GameSequenceFunction.hpp"
#include "Game/System/GameDataHolder.hpp"
#include "Game/System/GameSystemFunction.hpp"
#include "Game/System/GameSystemErrorWatcher.hpp"
#include "Game/System/SaveDataHandleSequence.hpp"
#include "Game/Util/StarPointerUtil.hpp"
#include "NativeMarioFixture.hpp"
#include "native_stationed_profile.hpp"
#include "scene_mesh-v2.hpp"
#include "Game/Scene/GameScene.hpp"
#include "Game/Scene/SceneFunction.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/Scene/PlacementStateChecker.hpp"
#include "Game/Scene/GameScenePauseControl.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/AllLiveActorGroup.hpp"
#include "Game/NPC/EventDirector.hpp"
#include "Game/Util/SystemUtil.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/CollisionParts.hpp"
#include "Game/Map/KCollision.hpp"
#include "Game/Map/LightFunction.hpp"
#include "Game/Gravity/ParallelGravity.hpp"
#include "Game/Gravity/PlanetGravityManager.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/Mario.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Camera/CameraDirector.hpp"
#include "Game/Camera/CameraManGame.hpp"
#include "Game/Camera/CameraParamChunk.hpp"
#include "Game/Camera/CameraParamChunkHolder.hpp"
#include "Game/Camera/CameraParamChunkID.hpp"
#include "Game/Camera/CameraTargetHolder.hpp"
#include "Game/Camera/CameraTargetObj.hpp"
#include "Game/Camera/CameraParallel.hpp"
#include <JSystem/J3DGraphBase/J3DSys.hpp>
#include "Game/AudioLib/AudWrap.hpp"
#include "Game/AudioLib/AudSceneMgr.hpp"
#include "Game/System/GameSystemSceneController.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSequenceDirector.hpp"
#include "Game/System/ScenarioDataParser.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/FileUtil.hpp"
#include "Game/Screen/ScreenAlphaCapture.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "Game/Util/DrawUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Map/SleepControllerHolder.hpp"
#include <JSystem/JKernel/JKRArchive.hpp>
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <JSystem/JKernel/JKRExpHeap.hpp>
#include <petari/kcl_collision.hpp>
#include <revolution/os.h>
#include <revolution/gx.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <atomic>
#include "NativeMarioInputReady.hpp"
#include "NativeSourceCompositionThreadRetry.hpp"
#include "NativeCompositionThreadInternal.hpp"
#include "NativeSourceCloudTunnelInitMario.hpp"
#include "NativeSourceAirDrawingScene.hpp"
#include "NativeCompositionPipeScene.hpp"

namespace NativeMarioFixture {
void diagRunExit();
static bool diagExitPending=false;
static bool diagExitRan=false;
static bool diagStarterEnded=false;
namespace {
// Exact physical Pipe profile; no readiness or gameplay change.
bool physicalPipeProfile() {
    if (std::getenv("PETARI_SMOKE")) return false; // empty is not absent
    const char* background=std::getenv("PETARI_SMOKE_BACKGROUND");
    if (!background || std::strcmp(background,"0")) return false;
    const char* flags[]={"PETARI_NATIVE_MARIO_FIXTURE","PETARI_NATIVE_MARIO_ORIGINAL_TERRAIN",
        "PETARI_NATIVE_MARIO_PIPE","PETARI_NATIVE_MARIO_SKY","PETARI_NATIVE_MARIO_COIN","PETARI_NATIVE_MARIO_COIN_COLLECT"};
    for (const char* key:flags) {const char* value=std::getenv(key);if(!value || std::strcmp(value,"1")) return false;}
    return true;
}
class NativeMarioGameScene;
std::atomic<NativeMarioGameScene*> currentFixture{nullptr};
std::atomic<unsigned long long> sceneGeneration{0};
std::atomic<LifecyclePhase> lifecyclePhase{LifecyclePhase::Dormant};
std::atomic<bool> restartPending{false};
const char* const stageName="IslandFleetGalaxy";
const char* const fixtureCamera="Native Mario fixture camera";
bool requested=false;
bool logoRequested=false;
bool logoStarted=false;
bool logoEnded=false;
bool stationedAvailable=false;
std::atomic<bool> started{false};
std::atomic<const MarioActor*> inputActor{nullptr};
std::atomic<const MarioActor*> init2HookActor{nullptr};
std::atomic<bool> init2Returned{false};
std::atomic<unsigned long long> actorControlCalls{0};
unsigned long long controlCalls=0;
void milestone(const char* text) { OSReport("[native-mario-fixture] %s\n",text); }

class FixtureCollision final : public LiveActor {
public:
    FixtureCollision() : LiveActor("Native authored floor-box-walls") { mFixtureBaseMtx.identity(); }
    MtxPtr getBaseMtx() const override {
        // A model-less LiveActor still owes collision/sensors a stable base matrix.
        return const_cast<TPos3f&>(mFixtureBaseMtx);
    }
    void init(const JMapInfoIter&) override {
        const char* path=std::getenv("PETARI_NATIVE_MARIO_FIXTURE_KCL");
        if(!path || !*path) OSPanic(__FILE__,__LINE__,"fixture requires explicit KCL file path");
        FILE* file=std::fopen(path,"rb");
        if(!file) OSPanic(__FILE__,__LINE__,"cannot open fixture KCL: %s",path);
        if(std::fseek(file,0,SEEK_END)) OSPanic(__FILE__,__LINE__,"cannot seek fixture KCL");
        const long size=std::ftell(file);
        if(size<0x38 || size>1024*1024) OSPanic(__FILE__,__LINE__,"invalid fixture KCL size %ld",size);
        std::rewind(file);
        bytes=new unsigned char[size];
        if(std::fread(bytes,1,size,file)!=static_cast<std::size_t>(size))
            OSPanic(__FILE__,__LINE__,"truncated fixture KCL read");
        std::fclose(file);
        const char* failure=PetariNative::KCL::convertInPlace(bytes,static_cast<std::uint32_t>(size));
        if(failure) OSPanic(__FILE__,__LINE__,"fixture KCL conversion failed: %s",failure);
        initHitSensor(1);
        HitSensor* sensor=MR::addHitSensorMapObj(this,"body",0,0.0f,TVec3f(0,0,0));
        mCollisionParts=new CollisionParts();
        mCollisionParts->init(mFixtureBaseMtx,sensor,static_cast<const void*>(bytes),nullptr,0,false);
        if(mCollisionParts->mServer->getTriangleNum()!=22 || mCollisionParts->mServer->mFile->mThickness!=40.0f)
            OSPanic(__FILE__,__LINE__,"fixture must be frozen 22-prism thickness40 KCL");
        OSReport("[native-fixture-collision] appearance begin actor=%p memberMatrix=%p baseProvider=%p parts=%p registered=%d\n",
                 this, mFixtureBaseMtx.toMtxPtr(), getBaseMtx(), mCollisionParts, mCollisionParts->_CC);
        makeActorAppeared(); // Genuine validation + resetPosition + sensor/clipping lifecycle.
        if (!mCollisionParts->_CC || getBaseMtx()!=mFixtureBaseMtx.toMtxPtr())
            OSPanic(__FILE__,__LINE__,"fixture collision did not retain its registered parts/member matrix");
        OSReport("[native-fixture-collision] appearance returned actor=%p memberMatrix=%p baseProvider=%p registered=%d\n",
                 this, mFixtureBaseMtx.toMtxPtr(), getBaseMtx(), mCollisionParts->_CC);
        OSReport("[native-mario-fixture] collision owner=%p sensor=%p parts=%p server=%p zone=%p triangles=22 thickness=40 identity=1\n",this,sensor,mCollisionParts,mCollisionParts->mServer,mCollisionParts->mZone);
    }
private:
    TPos3f mFixtureBaseMtx; // Same scene-heap lifetime as this static collision owner.
    unsigned char* bytes=nullptr; // scene-heap lifetime, never a temporary view
};

void drawFixtureMesh() {
    // loadViewMtx updates J3DSys only; immediate world vertices need an XF palette entry.
    MR::loadViewMtx();MR::loadProjectionMtx();MR::setDefaultViewportAndScissor();
    GXLoadPosMtxImm(MR::getCameraViewMtx(),GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetColorUpdate(GX_TRUE);GXSetAlphaUpdate(GX_FALSE);GXSetDstAlpha(GX_FALSE,0);
    GXSetAlphaCompare(GX_ALWAYS,0,GX_AOP_AND,GX_ALWAYS,0);
    GXSetZCompLoc(GX_TRUE);GXSetZTexture(GX_ZT_DISABLE,GX_TF_Z24X8,0);
    GXSetFog(GX_FOG_NONE,0.0f,1.0f,0.0f,1.0f,GXColor{0,0,0,0});
    GXSetNumIndStages(0);GXSetTevDirect(GX_TEVSTAGE0);
    GXSetNumTexGens(0);GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0,GX_FALSE,GX_SRC_REG,GX_SRC_VTX,0,GX_DF_NONE,GX_AF_NONE);
    GXSetNumTevStages(1);GXSetTevOp(GX_TEVSTAGE0,GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0,GX_TEXCOORD_NULL,GX_TEXMAP_NULL,GX_COLOR0A0);
    GXSetBlendMode(GX_BM_NONE,GX_BL_ONE,GX_BL_ZERO,GX_LO_COPY);
    GXSetZMode(GX_TRUE,GX_LEQUAL,GX_TRUE);GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();GXSetVtxDesc(GX_VA_POS,GX_DIRECT);GXSetVtxDesc(GX_VA_CLR0,GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0,GX_VA_POS,GX_POS_XYZ,GX_F32,0);
    GXSetVtxAttrFmt(GX_VTXFMT0,GX_VA_CLR0,GX_CLR_RGBA,GX_RGBA8,0);
    GXBegin(GX_TRIANGLES,GX_VTXFMT0,66);
    for(const auto& triangle:mario_keyboard_scene::triangles) {
        const bool floor=triangle.prism_id<=2;
        const bool box=triangle.prism_id>=3 && triangle.prism_id<=14;
        for(const auto& v:triangle.positions) {
            GXPosition3f32(v[0],v[1],v[2]);
            GXColor4u8(floor?74:box?190:65,floor?110:box?130:80,floor?120:box?65:105,255);
        }
    }
    GXEnd();MR::reinitGX();
}

// Scene-owned draw-only NameObj: native opaque list, after the sky clear and before Mario.
class FixtureMesh final : public NameObj {
public:
    FixtureMesh() : NameObj("Native authored floor-box-walls mesh") {
        MR::connectToScene(this,MR::MovementType_None,MR::CalcAnimType_None,
                           MR::DrawBufferType_None,MR::DrawType_0x3);
    }
    void draw() const override {
        drawFixtureMesh();
        if (++mDrawCalls <= 2) {
            const TPos3f& view=MR::getCameraViewMtx();
            OSReport("[native-fixture-mesh] opaque-before-player draw=%u triangles=22 gxPosMtx=0 viewT=(%.9g,%.9g,%.9g) depth=lequal-write\n",
                     mDrawCalls,view.get(0,3),view.get(1,3),view.get(2,3));
        }
    }
private:
    mutable unsigned mDrawCalls=0;
};

class NativeMarioGameScene;
class FixtureAction final : public Nerve {
public: void execute(Spine* spine) const override;
};
FixtureAction action;
class NativeMarioGameScene final : public GameScene {
public:
    NativeMarioGameScene() : GameScene() {
        lifecyclePhase.store(LifecyclePhase::Constructing);
        if (currentFixture.load() || inputActor.load() || started.load())
            OSPanic(__FILE__,__LINE__,"fixture new scene before old owner invalidation");
        diagExitPending=false;diagExitRan=false;diagStarterEnded=false;
        mGeneration=sceneGeneration.fetch_add(1)+1;
        NativeOriginalKuriboConsumer::invalidateObservation(mGeneration);
        NativeFirstWorld::invalidateOriginalTerrainObservation(mGeneration);
        currentFixture.store(this);
        lifecyclePhase.store(LifecyclePhase::Constructed);
        OSReport("[native-fixture-cycle] constructed generation=%llu scene=%p\n",mGeneration,this);
    }
    ~NativeMarioGameScene() override {
        lifecyclePhase.store(LifecyclePhase::Destroying);
        invalidateCompositionSupportTico();
        invalidateCompositionAvatar();
        invalidateCompositionStarPool();
        invalidateSceneMessages("derived-destructor");
        invalidateComposition();
        invalidatePipeCapability();
        if (mCoinServices) NativeCoinConsumer::invalidate(*mCoinServices);
        NativeOriginalKuriboConsumer::invalidateObservation(mGeneration);
        NativeFirstWorld::invalidateOriginalTerrainObservation(mGeneration);
        if (currentFixture.load()!=this)
            OSPanic(__FILE__,__LINE__,"fixture destructor does not own published scene");
        OSReport("[native-fixture-cycle] destroy generation=%llu scene=%p actor=%p actorCalls=%llu\n",
                 mGeneration,this,mario,actorControlCalls.load());
        // Invalidate the borrowed exact actor before base destructors and scene-heap release.
        started.store(false);
        init2Returned.store(false);
        inputActor.store(nullptr);
        init2HookActor.store(nullptr);
        actorControlCalls.store(0);
        currentFixture.store(nullptr);
        lifecyclePhase.store(LifecyclePhase::Destroyed);
    }
    void init() override {
        if(std::getenv("PETARI_V1")&&!MR::isScenarioDecided()){
            std::fprintf(stderr,"[scenario] init en attente du choix\n");
            MR::suspendAsyncExecuteThread("\203\126\201\133\203\223\217\211\212\372\211\273");
            std::fprintf(stderr,"[scenario] init reprise, scenario=%d\n",int(MR::getCurrentScenarioNo()));
        }
        if (NativeOriginalStageComposition::requested()) { initComposition(); return; }
        milestone("init enter: real GameScene subtype, diagnostic normal phase, animation seed only");
        initNerve(&action);
        SceneFunction::initForNameObj();
        SceneFunction::initForLiveActor();
        initEffect();
        const int objects[]={SceneObj_CameraContext,SceneObj_NameObjGroup,SceneObj_PlanetGravityManager,
            SceneObj_MarioHolder,SceneObj_AudCameraWatcher,SceneObj_AudEffectDirector,SceneObj_AudBgmConductor,
            SceneObj_ResourceShare,SceneObj_EventSequencer,SceneObj_ScenePlayingResult,SceneObj_FurDrawManager,
            SceneObj_PlacementStateChecker,SceneObj_GroupCheckManager,SceneObj_CinemaFrame,SceneObj_PlanetMapCreator};
        for(int id:objects) MR::createSceneObj(id);
        MR::createScreenAlphaSceneObj(0,1.0f);
        milestone("base services allocated");
        const int zones=MR::getZoneNum();
        if(zones<=0) OSPanic(__FILE__,__LINE__,"fixture requires actual nonempty original ZoneList");
        for(int i=0;i<zones;++i) {
            const char* zone=MR::getZoneNameFromZoneId(i);
            char path[256];std::snprintf(path,sizeof(path),"/StageData/%s/%sMap.arc",zone,zone);
            MR::mountArchive(path,MR::getAproposHeapForSceneArchive(0.03f));
            if(!MR::receiveArchive(path)) OSPanic(__FILE__,__LINE__,"missing actual zone metadata %s",path);
        }
        auto* data=static_cast<StageDataHolder*>(MR::createSceneObj(SceneObj_StageDataHolder));
        data->initAfterScenarioSelected();
        milestone("actual StageDataHolder parsed, no original actor placement");
        MR::createSceneObj(SceneObj_EventDirector);
        MR::createSceneObj(SceneObj_CameraDirector);
        MR::createSceneObj(SceneObj_GameSceneLayoutHolder);
        MR::createSceneObj(SceneObj_StarPieceDirector);
        MR::createSceneObj(SceneObj_SceneWipeHolder);
        MR::createSceneObj(SceneObj_NamePosHolder);
        MR::createSceneObj(SceneObj_InformationObserver);
        LightFunction::initLightData();
        mPauseCtrl=new GameScenePauseControl(this);
        // The diagnostic does not enter the source pause/story/clear nerves.
        // Its own draw pass does not dereference absent menu sequences.
        TVec3f marioStart(-256,0,256),marioRotation(0,0,0);
        if (NativeFirstWorld::enabled()) {
            floor=NativeFirstWorld::initialize(*data,marioStart,marioRotation);
        } else {
        auto* gravity=new ParallelGravity();
        gravity->setPlane(TVec3f(0,1,0),TVec3f(0,0,0));
        gravity->setBaseDistance(2000.0f);
        gravity->updateIdentityMtx();
        MR::getSceneObj<PlanetGravityManager>(SceneObj_PlanetGravityManager)->registerGravity(gravity);
        TVec3f vector;
        if(!gravity->calcGravity(&vector,TVec3f(-256,0,256)) || vector.x!=0 || vector.y!=-1 || vector.z!=0)
            OSPanic(__FILE__,__LINE__,"fixture ParallelGravity must produce exactly (0,-1,0)");
        MR::getPlacementStateChecker()->setCurrentPlacementZoneId(0);
        floor=new FixtureCollision();floor->initWithoutIter();
        new FixtureMesh(); // NameObjRegister + scene heap own the independent visual; no collision mutation.
        }
        mOriginalSky=NativeOriginalSky::initialize(*data,mGeneration);
        if (NativeOriginalPipe::requested()) {
            mOriginalPipe=NativeOriginalPipe::createSelectedPair(*data,mGeneration);
            NativeOriginalPipe::placeSelectedPair(*mOriginalPipe);
        }
        if (mOriginalPipe && pipeObservationAfterCalc())
            mOriginalCameraAreas=NativeOriginalCameraAreas::initialize(*data,mGeneration);
        mOriginalStart=marioStart;
        // Preserve the real root placement context during Mario and owned parts construction.
        MR::getPlacementStateChecker()->setCurrentPlacementZoneId(data->mZoneID);
        milestone("Mario ctor next");
        mario=new MarioActor("Mario");
        milestone("Mario init2 next");
        inputActor.store(mario);
        init2HookActor.store(nullptr);
        init2Returned.store(false);
        actorControlCalls.store(0);
        mario->init2(marioStart,marioRotation,1);
        if (init2HookActor.load() != mario)
            OSPanic(__FILE__,__LINE__,"fixture init2 returned without exact source actor milestone");
        if (mOriginalPipe) NativeOriginalPipe::attachMario(*mOriginalPipe,*mario,mGeneration);
        init2Returned.store(true);
        lifecyclePhase.store(LifecyclePhase::Init2Returned);
        OSReport("[native-fixture-cycle] init2-return generation=%llu scene=%p actor=%p binder=%p actorCalls=%llu\n",
                 mGeneration,this,mario,mario->mBinder,actorControlCalls.load());
        if(MR::getMarioHolder()->getMarioActor()!=mario || !mario->mBinder)
            OSPanic(__FILE__,__LINE__,"real MarioHolder/Binder ownership missing after init2");
        // Source StartPos uses the real Mario target, native chunk scan/loader
        // and the CameraParallel block. Preserve the older authored profile.
        if (NativeFirstWorld::enabled()) {
            MR::getCameraDirector()->setTargetPlayer(mario);
            MR::completeCameraParameters(); // This natively enables StartPos.
            if (mOriginalCameraAreas) NativeOriginalCameraAreas::validateLoaded(*mOriginalCameraAreas,mGeneration);
            reportOriginalCameraParameters();
        } else {
            MR::declareEventCameraProgrammable(fixtureCamera);
            MR::setProgrammableCameraParam(fixtureCamera,TVec3f(0,100,0),TVec3f(1100,900,1500),TVec3f(0,1,0),true);
            MR::completeCameraParameters();
            MR::getCameraDirector()->started();
            MR::startGlobalEventCameraNoTarget(fixtureCamera,-1);
        }
        // createServices returns a fully allocated real scene owner before any
        // Kuribo declareCoin can reenter CoinHolder::init -> Coin::init(pool32).
        const bool coinRequested=NativeCoinConsumer::requested();
        if (coinRequested)
            mCoinServices=NativeCoinConsumer::createServices(*data,mGeneration);
        if (NativeOriginalKuriboConsumer::requested())
            mOriginalKuribo=NativeOriginalKuriboConsumer::initializeSelected(*data,*mario,mGeneration);
        if (coinRequested)
            NativeCoinConsumer::placeSelectedCoin(*mCoinServices);
        if (mOriginalKuribo) NativeOriginalKuriboConsumer::preparePickups(*mOriginalKuribo);
        if (mOriginalPipe) NativeOriginalPipe::prepareSounds(*mOriginalPipe);
        // This authored metadata-only scene has no original PowerStar placements to complete.
        milestone("original PowerStar postplacement unavailable; authored callbacks remain real");
        MR::endInitLiveActorSystemInfo();
        MR::setInitializeStateAfterPlacement();
        MR::callMethodAllSceneNameObj(&NameObj::initAfterPlacement);
        SleepControlFunc::initSyncSleepController();
        MR::getPlacementStateChecker()->clearCurrentPlacementZoneId();
        milestone("init complete after authored actor/services placement callbacks; original PowerStar placement unavailable");
    }
    // The actual SDI owns source loading/queue phases. No selected-row constructor runs here.
    void initComposition() {
        using namespace NativeOriginalStageComposition;
        milestone("original composition enter: native SDI, no manual selected placement");
        initNerve(&action);
        SceneFunction::initForNameObj();
        SceneFunction::initForLiveActor();
        initEffect();
        const int objects[]={SceneObj_CameraContext,SceneObj_NameObjGroup,SceneObj_PlanetGravityManager,
            SceneObj_MarioHolder,SceneObj_AudCameraWatcher,SceneObj_AudEffectDirector,SceneObj_AudBgmConductor,
            SceneObj_ResourceShare,SceneObj_EventSequencer,SceneObj_ScenePlayingResult,SceneObj_FurDrawManager,
            SceneObj_PlacementStateChecker,SceneObj_GroupCheckManager,SceneObj_CinemaFrame,SceneObj_PlanetMapCreator};
        for (int id:objects) MR::createSceneObj(id);
        MR::createScreenAlphaSceneObj(0,1.0f);
        mCompositionInitializer=static_cast<SceneDataInitializer*>(MR::createSceneObj(SceneObj_SceneDataInitializer));
        if (!mCompositionInitializer) OSPanic(__FILE__,__LINE__,"composition requires actual scene-owned SDI");
        const Status initial=begin(*mCompositionInitializer,mGeneration);
        if (initial!=Status::Prepared) refuseComposition("begin",initial,Status::Prepared);
        requireComposition(Status::Prepared,"before-source-stage-load");
        mCompositionInitializer->startStageFileLoad();
        mCompositionInitializer->waitDoneStageFileLoad();
        // SDH preflights actual Common queues BEFORE their sort/archive callbacks.
        requireComposition(Status::CommonAdmitted,"after-source-stage-wait-before-common-request");
        StageDataHolder* data=mCompositionInitializer->mDataHolder;
        if (!data || MR::getSceneObj<StageDataHolder>(SceneObj_StageDataHolder)!=data)
            OSPanic(__FILE__,__LINE__,"composition SDI does not own actual current StageDataHolder");
        mCompositionInitializer->startActorFileLoadCommon();
        requireComposition(Status::CommonAdmitted,"after-source-common-request");
        mCompositionInitializer->initAfterScenarioSelected();
        NativeOriginalStageComposition::requireSourceScenarioTakoboDataOnlyPhase(*mCompositionInitializer,mGeneration);
        mCompositionInitializer->startActorFileLoadScenario();
        NativeOriginalStageComposition::requireSourceScenarioTakoboDataOnlyPhase(*mCompositionInitializer,mGeneration);
        // These real scene services precede source player/actor init, never Common preflight.
        MR::createSceneObj(SceneObj_EventDirector);
        initializeSceneMessages();
        NativeOriginalStageComposition::bindSourceScenarioTakoboSceneToken(
            *mCompositionInitializer,mGeneration,mSceneMessageToken);
        requireComposition(Status::ScenarioAdmitted,"after-source-scene-message-token-commit");
        const int placementServices[]={SceneObj_CameraDirector,
            SceneObj_GameSceneLayoutHolder,SceneObj_StarPieceDirector,SceneObj_SceneWipeHolder,
            SceneObj_NamePosHolder,SceneObj_InformationObserver};
        for (int id:placementServices) MR::createSceneObj(id);
        if (std::getenv("PETARI_V1_LIVRE")) v1StoryBookTextPrepare();
        LightFunction::initLightData();
        mPauseCtrl=new GameScenePauseControl(this);
        if(std::getenv("PETARI_DIAG_PLACEMENT")){auto* clear=new GameStageClearSequence();clear->initWithoutIter();mStageClearSeq=clear;}
        initializeCompositionStarPool();
        mCompositionInitializer->startActorPlacement();
        requireComposition(Status::ScenarioAdmitted,"after-source-player-and-five-placement-phases");
        if (!mario || inputActor.load()!=mario || init2HookActor.load()!=mario
            || MR::getMarioHolder()->getMarioActor()!=mario || !mario->mBinder)
            OSPanic(__FILE__,__LINE__,"composition source placement lacks exact real Mario/init2/Binder owner");
        mOriginalStart=mario->mPosition;
        init2Returned.store(true);
        lifecyclePhase.store(LifecyclePhase::Init2Returned);
        initializeCompositionAvatar();
        OSReport("[native-stage-composition-player] generation=%llu actor=%p holderActor=%p binder=%p sourceInit2=1 manualInit2=0 actorCalls=%llu\n",
                 mGeneration,mario,MR::getMarioHolder()->getMarioActor(),mario->mBinder,actorControlCalls.load());
        MR::getCameraDirector()->setTargetPlayer(mario);
        MR::completeCameraParameters();
        if(std::getenv("PETARI_DIAG_PLACEMENT")){MR::initStarPointerGameScene();MR::initEventSystemAfterPlacement();std::fprintf(stderr,"[diag-event] table d'etoiles initialisee\n");}
        MR::endInitLiveActorSystemInfo();
        MR::setInitializeStateAfterPlacement();
        MR::callMethodAllSceneNameObj(&NameObj::initAfterPlacement);
        SleepControlFunc::initSyncSleepController();
        MR::getPlacementStateChecker()->clearCurrentPlacementZoneId();
        initializeCompositionSupportTico();
        milestone("source composition placement returned; once-only native tail completed");
        auto* threadSystem=SingletonHolder<GameSystem>::get();
        if(!threadSystem||!threadSystem->mSceneController)OSPanic(__FILE__,__LINE__,"composition init seal lacks actual controller");
        NativeOriginalStageComposition::sealSourceCompositionInitialization(*this,*threadSystem->mSceneController,
            NativeOriginalStageComposition::requireEarthenPipeScene());
    }
    void refuseComposition(const char* phase,NativeOriginalStageComposition::Status actual,
                           NativeOriginalStageComposition::Status expected) const {
        NativeOriginalStageComposition::Failure failure;
        const bool recorded=mCompositionInitializer && NativeOriginalStageComposition::readFirstFailure(
            *mCompositionInitializer,mGeneration,failure);
        if (recorded) OSReport("[native-stage-composition-refused] generation=%llu phase=%s status=%u expected=%u reason=%u queue=%u initializer=%p root=%p owner=%p zone=%d zoneName=%s table=%p tableName=%s row=%d l_id=%d name=%s shape=%d creator=%p group=%d groups=%d occurrences=%d\n",
            mGeneration,phase,static_cast<unsigned>(actual),static_cast<unsigned>(expected),static_cast<unsigned>(failure.reason),
            static_cast<unsigned>(failure.queue),failure.initializer,failure.root,failure.owner,failure.zone,
            failure.zoneName?failure.zoneName:"(null)",failure.table,failure.tableName?failure.tableName:"(null)",
            failure.row,failure.placementId,failure.objectName?failure.objectName:"(null)",failure.shapeId,
            failure.creator,failure.group,failure.groups,failure.occurrences);
        OSPanic(__FILE__,__LINE__,"original stage composition refused at %s status=%u expected=%u sourceFailure=%d; no ready/world claim",
            phase,static_cast<unsigned>(actual),static_cast<unsigned>(expected),recorded);
    }
    void requireComposition(NativeOriginalStageComposition::Status expected,const char* phase) const {
        const auto actual=NativeOriginalStageComposition::status(*mCompositionInitializer,mGeneration);
        if (actual!=expected) refuseComposition(phase,actual,expected);
    }
    void initializeCompositionStarPool() {
        if (!NativeOriginalStageComposition::requested() || !mCompositionInitializer ||
            !mSceneMessagesAcquired || mCompositionStarPoolAcquired)
            OSPanic(__FILE__,__LINE__,"source StarPiece pool requires the once-only composition/message owner phase");
        requireComposition(NativeOriginalStageComposition::Status::ScenarioAdmitted,"before-source-star-pool-init");
        const auto prepared=NativeCompositionStarPool::begin(*mCompositionInitializer,mGeneration,mSceneMessageToken);
        if (prepared!=NativeCompositionStarPool::Status::Prepared)
            OSPanic(__FILE__,__LINE__,"source StarPiece pool begin refused: status=%s",NativeCompositionStarPool::statusName(prepared));
        mCompositionStarPoolAcquired=true; // Invalidate this real preparation even if construction never completes.
        MR::createStarPiece(); // Whole native 70-member pool, G2 order BEFORE actor placement/declarations.
        const auto ready=NativeCompositionStarPool::finish(*mCompositionInitializer,mGeneration,mSceneMessageToken);
        if (ready!=NativeCompositionStarPool::Status::PoolReady)
            OSPanic(__FILE__,__LINE__,"source StarPiece pool finish refused: status=%s",NativeCompositionStarPool::statusName(ready));
        OSReport("[native-stage-star-pool] generation=%llu initializer=%p messageEpoch=%llu nativeCreate=1 ready=1 beforeActorPlacement=1\n",
                 mGeneration,mCompositionInitializer,static_cast<unsigned long long>(mSceneMessageToken.epoch));
    }
    void initializeCompositionAvatar() {
        if (!NativeOriginalStageComposition::requested() || !mCompositionInitializer ||
            !mSceneMessagesAcquired || mAvatarAcquired || !mario)
            OSPanic(__FILE__,__LINE__,"Avatar publication requires actual composition/message/native-placement owners");
        auto token=NativeCompositionAvatarBoundary::adoptAfterNativePlacement(
            *mCompositionInitializer,mGeneration,mSceneMessageToken,*mario);
        if (token.initializer!=mCompositionInitializer || token.generation!=mGeneration ||
            token.actor!=mario || token.messages.owner!=mSceneMessageToken.owner ||
            token.messages.epoch!=mSceneMessageToken.epoch || !token.messages.owner || !token.messages.epoch)
            OSPanic(__FILE__,__LINE__,"Avatar provider returned a foreign or unbound publication token");
        mAvatarToken=token;
        mAvatarAcquired=true;
    }
    void initializeCompositionSupportTico() {
        if (!NativeOriginalStageComposition::requested() || !mCompositionInitializer ||
            !mSceneMessagesAcquired || !mAvatarAcquired || mSupportTicoAcquired || !mario)
            OSPanic(__FILE__,__LINE__,"Tico publication requires actual composition/message/Avatar/native-placement owners");
        // Host phase adaptation: the native initAfterPlacement tail has seeded the actual Follow owner.
        auto token=NativeCompositionSupportTicoBoundary::createAfterNativePlacement(
            *mCompositionInitializer,mGeneration,mSceneMessageToken,*mario);
        if (token.initializer!=mCompositionInitializer || token.generation!=mGeneration ||
            !token.owner || token.messages.owner!=mSceneMessageToken.owner ||
            token.messages.epoch!=mSceneMessageToken.epoch || !token.messages.owner || !token.messages.epoch)
            OSPanic(__FILE__,__LINE__,"Tico provider returned a foreign or unbound publication token");
        mSupportTicoToken=token;
        mSupportTicoAcquired=true;
    }
    void invalidateCompositionSupportTico() const {
        if (!mSupportTicoAcquired) return;
        NativeCompositionSupportTicoBoundary::invalidate(mSupportTicoToken);
        mSupportTicoAcquired=false;
    }
    void invalidateCompositionAvatar() const {
        if (!mAvatarAcquired) return;
        NativeCompositionAvatarBoundary::invalidate(mAvatarToken); // Matching POD identities only, before borrowed owners end.
        mAvatarAcquired=false;
    }
    void invalidateCompositionStarPool() const {
        if (!mCompositionStarPoolAcquired) return;
        if (!mCompositionInitializer)
            OSPanic(__FILE__,__LINE__,"source StarPiece pool lost its actual initializer before invalidation");
        const auto result=NativeCompositionStarPool::invalidate(*mCompositionInitializer,mGeneration);
        if (result!=NativeCompositionStarPool::Status::Invalidated)
            OSPanic(__FILE__,__LINE__,"source StarPiece pool invalidation refused: status=%s",NativeCompositionStarPool::statusName(result));
    }
    void initializeSceneMessages() {
        if (!NativeOriginalStageComposition::requested() || !mCompositionInitializer || mSceneMessagesAcquired)
            OSPanic(__FILE__,__LINE__,"scene messages require the once-only native composition initialization point");
        NativeOriginalStageComposition::requireSourceScenarioTakoboDataOnlyPhase(*mCompositionInitializer,mGeneration);
        auto* objects=MR::getGameSystemObjHolder();
        MessageHolder* owner=objects ? objects->mMessageHolder : nullptr;
        if (!owner) OSPanic(__FILE__,__LINE__,"scene messages require the actual persistent MessageHolder");
        MR::initSceneMessage();
        NativeSceneMessages::SceneToken staged;
        const auto result=NativeSceneMessages::sceneToken(*owner,staged);
        if (result!=NativeSceneMessages::Status::Ok || staged.owner!=owner || !staged.epoch)
            OSPanic(__FILE__,__LINE__,"native scene message token was not acquired: status=%s owner=%p epoch=%llu",
                    NativeSceneMessages::statusName(result),staged.owner,static_cast<unsigned long long>(staged.epoch));
        mSceneMessageToken=staged;
        mSceneMessagesAcquired=true;
        OSReport("[native-stage-scene-message] generation=%llu owner=%p messageEpoch=%llu acquired=1\n",
                 mGeneration,staged.owner,static_cast<unsigned long long>(staged.epoch));
    }
    void invalidateSceneMessages(const char* phase) const {
        if (!mSceneMessagesAcquired) return;
        const auto result=NativeSceneMessages::invalidate(mSceneMessageToken);
        if (result!=NativeSceneMessages::Status::Ok)
            OSPanic(__FILE__,__LINE__,"scene message invalidation rejected: phase=%s status=%s owner=%p epoch=%llu",
                    phase,NativeSceneMessages::statusName(result),mSceneMessageToken.owner,
                    static_cast<unsigned long long>(mSceneMessageToken.epoch));
        OSReport("[native-stage-scene-message] generation=%llu phase=%s owner=%p messageEpoch=%llu invalidated=1\n",
                 mGeneration,phase,mSceneMessageToken.owner,static_cast<unsigned long long>(mSceneMessageToken.epoch));
        // GameScene::~GameScene performs the one native destroy after derived invalidation.
    }
    void invalidateComposition() const {
        if (mCompositionInitializer) NativeOriginalStageComposition::invalidate(*mCompositionInitializer,mGeneration);
    }
    void adoptCompositionMario(const MarioActor* actor) {
        if (!mCompositionInitializer) return;
        requireComposition(NativeOriginalStageComposition::Status::ScenarioAdmitted,"source-mario-init2-enter");
        if (!actor || mario || inputActor.load() || init2HookActor.load() || actorControlCalls.load())
            OSPanic(__FILE__,__LINE__,"composition source Mario initialized twice or stale owner");
        // Called only by the unchanged real MarioActor::init2 enter hook, never by the app.
        mario=const_cast<MarioActor*>(actor);
        inputActor.store(actor);
    }
    void start() override {
        if(NativeOriginalStageComposition::requested()){
            auto* system=SingletonHolder<GameSystem>::get();auto* controller=system?system->mSceneController:nullptr;
            if(currentFixture.load()!=this||!controller)OSPanic(__FILE__,__LINE__,"composition start foreign actual owner");
            const auto binding=threadBinding(NativeCompositionThreadInternal::Point::Adopt);
            NativeOriginalStageComposition::adoptSourceCompositionExecution(*this,*controller,binding);
        }
        AudWrap::getSceneMgr()->startScene();
        MR::forceOpenSystemWipeFade();
        milestone("native scene start callback completed");
    }
    void update() override {
        if(diagExitRan)return;
        if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requireSourceCompositionExecution(*this);
        if(std::getenv("PETARI_DIAG_PLACEMENT")){auto* seq=SingletonHolder<GameSystem>::get()->mSequenceDirector->mGameSequenceProgress;if(seq&&seq->mStarPointerOnOffController)seq->mStarPointerOnOffController->update();MR::setStarPointerCameraMtxAtGameScene();static const void* modeScene=nullptr;if(modeScene!=this){modeScene=this;MR::startStarPointerModeGame(this);std::fprintf(stderr,"[diag-ptr] mode jeu demande\n");}}
        updateNerve();
    }
    void calcAnim() override {
        if(std::getenv("PETARI_DIAG_PLACEMENT")&&gDiagRestartQueued){gDiagRestartQueued=false;NativeMarioFixture::doRestartAfterMissDiag();return;}
        if(diagExitPending&&!isNerve(&action))setNerve(&action);
        if(!diagStarterEnded&&!isNerve(&action)&&std::getenv("PETARI_DIAG_PLACEMENT")){diagStarterEnded=true;setNerve(&action);}
        if(std::getenv("PETARI_DIAG_PLACEMENT")&&gDiagSceneRetiring)return;
        if(diagExitRan)return;
        if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requireSourceCompositionExecution(*this);
        GameScene::calcAnim();
        if (pipeObservationAfterCalc()) publishOriginalObservations(true);
        if (mCoinServices) NativeCoinConsumer::reportAfterCalc(*mCoinServices,mGeneration,actorControlCalls.load());
        if (mOriginalSky) NativeOriginalSky::reportAfterCalc(*mOriginalSky,mGeneration,actorControlCalls.load());
        if (mOriginalPipe) NativeOriginalPipe::reportAfterCalc(*mOriginalPipe,mGeneration,actorControlCalls.load());
        if(mario && (tick<=8 || tick%60==0)) {
            MtxPtr matrix=mario->getBaseMtx();
            OSReport("[native-mario-fixture] after-calc tick=%llu srcp=(%.9g,%.9g,%.9g) livep=(%.9g,%.9g,%.9g) renderT=(%.9g,%.9g,%.9g)\n",tick,mario->mMario->mPosition.x,mario->mMario->mPosition.y,mario->mMario->mPosition.z,mario->mPosition.x,mario->mPosition.y,mario->mPosition.z,matrix[0][3],matrix[1][3],matrix[2][3]);
        }
    }
    void draw() const override {
        if(std::getenv("PETARI_DIAG_PLACEMENT")&&gDiagSceneRetiring)return;
        if(diagExitRan)return;
        if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requireSourceCompositionExecution(*this);
        MR::drawInit();LightFunction::initLightRegisterAll();
        const bool cameraTrace=NativeFirstWorld::enabled() && tick>0 && (tick<=8 || tick%60==0);
        if (cameraTrace) {
            reportCameraMatrix("draw-context-view",MR::getCameraViewMtx(),3);
            reportCameraMatrix("draw-context-projection",MR::getCameraProjectionMtx(),4);
            reportCameraMatrix("draw-context-inverse",MR::getCameraInvViewMtx(),3);
        }
        GameScene::draw3D(); // Whole native draw loads these matrices before terrain/player.
        if (cameraTrace) {
            TPos3f drawn;PSMTXCopy(j3dSys.mViewMtx,drawn);
            reportCameraMatrix("draw-return-j3d-view",drawn,3);
            OSReport("[native-original-camera-draw] generation=%llu tick=%llu actorCalls=%llu draw3D=%d viewContextEqual=%d finalGXProjection=clearZ-ortho\n",
                     mGeneration,tick,actorControlCalls.load(),mDraw3D,
                     std::memcmp(j3dSys.mViewMtx,MR::getCameraViewMtx().mMtx,sizeof(Mtx))==0);
        }
        SceneFunction::executeDrawList2DNormal();
        CategoryList::execute(MR::DrawType_CameraCover);
        CategoryList::execute(MR::DrawType_WipeLayout);
        MR::reinitGX();
    }
    void executeAction() {
        if(std::getenv("PETARI_DIAG_PLACEMENT")&&gDiagRestartQueued){gDiagRestartQueued=false;NativeMarioFixture::doRestartAfterMissDiag();return;}
        if(std::getenv("PETARI_DIAG_PLACEMENT")&&restartPending.load())return;
        if(diagExitPending){static unsigned long long left=0;if(left!=mGeneration){left=mGeneration;std::fprintf(stderr,"[diag-clear] changement de scene\n");diagRunExit();}return;}
        SceneFunction::movementStopSceneController();
        SceneFunction::executeMovementList();
        ++tick;
        diagTeleport(tick);
        if (std::getenv("PETARI_V1") && !gV1SceneOrdinaire) AudG2SoundLayerTick();  // couche-son : niveau 1
        if (pipeObservationAfterCalc()) {
        if(tick<=8 || tick%60==0) OSReport("[native-mario-fixture] after-list tick=%llu controlCalls=%llu actor=%p binder=%p p=(%.9g,%.9g,%.9g) v=(%.9g,%.9g,%.9g)\n",tick,controlCalls,mario,mario->mBinder,mario->mPosition.x,mario->mPosition.y,mario->mPosition.z,mario->mVelocity.x,mario->mVelocity.y,mario->mVelocity.z);
        } else publishOriginalObservations(false);
        if (NativeFirstWorld::enabled() && (tick<=8 || tick%60==0)) {
            Binder* binder=mario->mBinder;
            TVec3f gravityVector;GravityInfo gravityInfo;
            const bool validGravity=MR::calcGravityVector(mario,&gravityVector,&gravityInfo,0);
            CollisionParts* ground=binder->mGroundInfo.mParentTriangle.mParts;
            OSReport("[native-original-observation] generation=%llu tick=%llu actorCalls=%llu actor=%p binder=%p sourceP=(%.9g,%.9g,%.9g) liveP=(%.9g,%.9g,%.9g) ground=%d groundParts=%p selectedParts=%p onSelected=%d prism=%u gravityValid=%d normalGravity=(%.9g,%.9g,%.9g) priority=%d gravity=%p\\n",
                     mGeneration,tick,actorControlCalls.load(),mario,binder,
                     mario->mMario->mPosition.x,mario->mMario->mPosition.y,mario->mMario->mPosition.z,
                     mario->mPosition.x,mario->mPosition.y,mario->mPosition.z,
                     binder->isBindedGround(),ground,floor->mCollisionParts,
                     binder->isBindedGround() && ground==floor->mCollisionParts,
                     binder->mGroundInfo.mParentTriangle.mIdx,validGravity,
                     gravityVector.x,gravityVector.y,gravityVector.z,gravityInfo.mLargestPriority,
                     gravityInfo.mGravityInstance);
        }
        if (NativeFirstWorld::enabled() && (tick<=8 || tick%60==0)) reportOriginalCameraState();
        if(!std::isfinite(mario->mPosition.x) || !std::isfinite(mario->mPosition.y) || !std::isfinite(mario->mPosition.z))
            OSPanic(__FILE__,__LINE__,"non-finite actual Mario position");
    }
    bool pipeObservationAfterCalc() const {
        const char* script=std::getenv("PETARI_SMOKE");
        const char* collect=std::getenv("PETARI_NATIVE_MARIO_COIN_COLLECT");
        return mOriginalPipe && ((script && std::strcmp(script,"native-original-pipe")==0
            && collect && std::strcmp(collect,"0")==0) || physicalPipeProfile() || NativeOriginalKuriboConsumer::controlledRequested());
    }
    void publishOriginalObservations(bool postCalc) {
        // Request/teardown invalidates the published owners before any late reader may run.
        if (postCalc && (currentFixture.load()!=this || !started.load() || !init2Returned.load()
            || !mario || inputActor.load()!=mario || init2HookActor.load()!=mario
            || lifecyclePhase.load()!=LifecyclePhase::Controlled)) return;
        if (postCalc && (tick<=4 || tick%60==0 ||
            (mario->mMario->mPosition-mario->mPosition).length()>500.0f)) {
            const TVec3f& air=mario->mMario->getAirGravityVec();
            OSReport("[native-original-observation-phase] phase=post-native-calc generation=%llu tick=%llu actorCalls=%llu sourceP=(%.9g,%.9g,%.9g) liveP=(%.9g,%.9g,%.9g) coreAir=(%.9g,%.9g,%.9g)\n",
                mGeneration,tick,actorControlCalls.load(),mario->mMario->mPosition.x,mario->mMario->mPosition.y,mario->mMario->mPosition.z,
                mario->mPosition.x,mario->mPosition.y,mario->mPosition.z,air.x,air.y,air.z);
        }
        if (mOriginalPipe) NativeOriginalPipe::reportAfterMovement(*mOriginalPipe,mGeneration,actorControlCalls.load());
        if (mCoinServices) NativeCoinConsumer::reportAfterMovement(*mCoinServices,mGeneration,actorControlCalls.load());
        if (postCalc && mOriginalKuribo) NativeOriginalKuriboConsumer::publishAfterCalc(*mOriginalKuribo,mGeneration,actorControlCalls.load());
        if (!postCalc) if(tick<=8 || tick%60==0) OSReport("[native-mario-fixture] after-list tick=%llu controlCalls=%llu actor=%p binder=%p p=(%.9g,%.9g,%.9g) v=(%.9g,%.9g,%.9g)\n",tick,controlCalls,mario,mario->mBinder,mario->mPosition.x,mario->mPosition.y,mario->mPosition.z,mario->mVelocity.x,mario->mVelocity.y,mario->mVelocity.z);
        if (NativeFirstWorld::enabled()) {
            // The app only reads this atomic publication; it never walks game
            // objects. Capture real Binder contact after this movement list.
            NativeFirstWorld::Observation observation;
            observation.generation=mGeneration;
            observation.controlCalls=actorControlCalls.load();
            observation.profileOriginal=true;
            observation.selectionValid=floor && floor->mCollisionParts;
            observation.mainPartsRegistered=observation.selectionValid && floor->mCollisionParts->_CC;
            Binder* binder=mario->mBinder;
            CollisionParts* ground=binder->mGroundInfo.mParentTriangle.mParts;
            observation.grounded=binder->isBindedGround();
            observation.contactMain=observation.grounded && ground==floor->mCollisionParts;
            observation.contactOther=observation.grounded && ground && ground!=floor->mCollisionParts;
            // Mario owns a map-selected grounding Triangle distinct from its
            // auxiliary Binder. Keep both domains and publish only after list.
            observation.marioGrounded=MR::isOnGroundPlayer();
            const Triangle* polygon=MR::getPlayerGroundingPolygon();
            observation.marioFloorValid=polygon && polygon->isValid() && polygon->mSensor && polygon->mParts
                && polygon->mParts->mServer
                && polygon->mIdx<polygon->mParts->mServer->getTriangleNum();
            if (observation.marioFloorValid) {
                CollisionParts* parts=polygon->mParts;
                observation.marioFloorKind=parts==floor->mCollisionParts
                    ? NativeFirstWorld::FloorKind::Main
                    : parts->mKeeperIndex==3 ? NativeFirstWorld::FloorKind::MoveLimit
                    : NativeFirstWorld::FloorKind::Other;
                observation.marioFloorPrism=static_cast<std::int32_t>(polygon->mIdx);
                observation.marioFloorZone=parts->getPlacementZoneID();
                observation.marioFloorKeeper=parts->mKeeperIndex;
                const TVec3f& normal=*polygon->getFaceNormal();
                const TVec3f& vertex=*polygon->getPos(0);
                const TVec3f& selected=mario->mMario->mGroundPos;
                observation.marioFloorNormal[0]=normal.x;
                observation.marioFloorNormal[1]=normal.y;
                observation.marioFloorNormal[2]=normal.z;
                observation.marioFloorVertex[0]=vertex.x;
                observation.marioFloorVertex[1]=vertex.y;
                observation.marioFloorVertex[2]=vertex.z;
                observation.marioGroundPosition[0]=selected.x;
                observation.marioGroundPosition[1]=selected.y;
                observation.marioGroundPosition[2]=selected.z;
                observation.marioFloorDistance=(mario->mMario->mPosition-vertex).dot(normal);
            }
            TVec3f atStart,atCurrent;GravityInfo startInfo,currentInfo;
            observation.gravityAtStartValid=MR::calcGravityVector(mario,mOriginalStart,&atStart,&startInfo,0);
            observation.gravityCurrentValid=MR::calcGravityVector(mario,&atCurrent,&currentInfo,0);
            observation.priorityAtStart=startInfo.mLargestPriority;
            observation.priorityCurrent=currentInfo.mLargestPriority;
            observation.startPosition[0]=mOriginalStart.x;
            observation.startPosition[1]=mOriginalStart.y;
            observation.startPosition[2]=mOriginalStart.z;
            observation.normalGravityAtStart[0]=atStart.x;
            observation.normalGravityAtStart[1]=atStart.y;
            observation.normalGravityAtStart[2]=atStart.z;
            observation.normalGravityCurrent[0]=atCurrent.x;
            observation.normalGravityCurrent[1]=atCurrent.y;
            observation.normalGravityCurrent[2]=atCurrent.z;
            observation.stable=currentFixture.load()==this && started.load()
                && init2Returned.load() && inputActor.load()==mario
                && init2HookActor.load()==mario && observation.controlCalls!=0
                && lifecyclePhase.load()==LifecyclePhase::Controlled;
            if (tick<=8 || tick%60==0) {
                OSReport("[native-original-mario-floor] generation=%llu tick=%llu actorCalls=%llu marioGround=%d valid=%d kind=%u prism=%d placementZone=%d keeper=%d signedPlaneDistance=%.9g normal=(%.9g,%.9g,%.9g) vertex=(%.9g,%.9g,%.9g) selectedPos=(%.9g,%.9g,%.9g) parts=%p main=%p sensor=%p binderGround=%d\n",
                         mGeneration,tick,observation.controlCalls,observation.marioGrounded,
                         observation.marioFloorValid,static_cast<unsigned>(observation.marioFloorKind),
                         observation.marioFloorPrism,observation.marioFloorZone,observation.marioFloorKeeper,
                         observation.marioFloorDistance,
                         observation.marioFloorNormal[0],observation.marioFloorNormal[1],observation.marioFloorNormal[2],
                         observation.marioFloorVertex[0],observation.marioFloorVertex[1],observation.marioFloorVertex[2],
                         observation.marioGroundPosition[0],observation.marioGroundPosition[1],observation.marioGroundPosition[2],
                         polygon?polygon->mParts:nullptr,floor->mCollisionParts,
                         polygon?polygon->mSensor:nullptr,observation.grounded);
            }
            NativeFirstWorld::publishOriginalTerrainObservation(observation);
            if (postCalc && mOriginalCameraAreas)
                NativeOriginalCameraAreas::reportAfterCalc(*mOriginalCameraAreas,*mario,mGeneration,observation.controlCalls);
        }
    }
    void invalidateCoinObservation() const { if (mCoinServices) NativeCoinConsumer::invalidate(*mCoinServices); }
    void invalidatePipeCapability() const {
        mOptionalCollectTicoValid=false;
        if (mOriginalCameraAreas) NativeOriginalCameraAreas::invalidate(*mOriginalCameraAreas);
        NativeOriginalKuriboConsumer::invalidateObservation(mGeneration);
        if (mOriginalPipe) NativeOriginalPipe::invalidate(*mOriginalPipe);
    }
    NativeOriginalPipe::Pair& requiredPipePair() {
        if (!mOriginalPipe || !mOptionalCollectTicoValid)
            OSPanic(__FILE__,__LINE__,"Pipe capability unconstructed or invalidated");
        return *mOriginalPipe;
    }
    const CollectTicoHolder* absentCollectTicoOwner(std::uint64_t generation) const {
        if (!mOptionalCollectTicoValid || generation!=mGeneration || !mOriginalPipe)
            OSPanic(__FILE__,__LINE__,"optional CollectTico capability owner/epoch mismatch");
        if (mOptionalCollectTicoHolder)
            OSPanic(__FILE__,__LINE__,"present CollectTicoHolder is outside admitted construction set");
        return mOptionalCollectTicoHolder;
    }
    NativeCoinConsumer::Services& requiredCoinServices() {
        if (!mCoinServices) OSPanic(__FILE__,__LINE__,"Coin services requested before actual owner allocation");
        return *mCoinServices;
    }


    NativeOriginalStageComposition::EarthenPipeSceneBinding threadBinding(NativeCompositionThreadInternal::Point point) const {
        using P=NativeCompositionThreadInternal::Point;
        const unsigned publication=mCompositionThreadPublication.load(std::memory_order_acquire);
        if(point!=P::Seal&&publication==0)OSPanic(__FILE__,__LINE__,"composition thread handoff before full init seal");
        return {mCompositionInitializer,mGeneration,mSceneMessageToken};
    }
    void validateThreadPoint(const GameSystemSceneController& controller,
            const NativeOriginalStageComposition::EarthenPipeSceneBinding& binding,
            NativeCompositionThreadInternal::Point point) const {
        using P=NativeCompositionThreadInternal::Point;
        const unsigned publication=mCompositionThreadPublication.load(std::memory_order_acquire); // Before all retained fields.
        const bool allowed=point==P::Seal?publication==0:point==P::Adopt?publication==1:
            point==P::DestroyAdopt?publication==3:point==P::DestroyRelease?(publication==1||publication==2||publication==4||publication==5):
            point==P::Retired?(publication==4||publication==5):publication==2;
        if(!allowed)OSPanic(__FILE__,__LINE__,"composition thread point/publication mismatch");
        if(!binding.initializer||!binding.generation||!binding.messages.owner||!binding.messages.epoch||
           binding.initializer!=mCompositionInitializer||binding.generation!=mGeneration||
           binding.messages.owner!=mSceneMessageToken.owner||binding.messages.epoch!=mSceneMessageToken.epoch||
           sceneGeneration.load()!=mGeneration||controller.mScene!=this)
            OSPanic(__FILE__,__LINE__,"composition thread point scene/gen/message POD mismatch");
        if(point==P::DestroyRelease||point==P::DestroyAdopt||point==P::Retired)return; // Retirement never reacquires live leases.
        if(!mario||inputActor.load()!=mario||init2HookActor.load()!=mario||!init2Returned.load()||(restartPending.load()&&!std::getenv("PETARI_DIAG_PLACEMENT")))
            OSPanic(__FILE__,__LINE__,"composition thread point lacks real returned init2 actor");
        const auto phase=lifecyclePhase.load();
        if(point==P::Seal||point==P::Adopt){
            if(started.load()||actorControlCalls.load()||phase!=LifecyclePhase::Init2Returned||
               !mAvatarAcquired||!mSupportTicoAcquired||!mSceneMessagesAcquired||!mCompositionStarPoolAcquired)
                OSPanic(__FILE__,__LINE__,"composition thread seal/start before complete native tail");
            if(point==P::Adopt&&(!controller.isSceneInitializeState(SceneInitializeState_End)||!controller.isReadyToStartScene()))
                OSPanic(__FILE__,__LINE__,"composition start before actual worker completion and ControllerReady");
        }else if(!started.load()||(phase!=LifecyclePhase::Started&&phase!=LifecyclePhase::Controlled)||
                 controller.getCurrentSceneForExecute()!=this)
            OSPanic(__FILE__,__LINE__,"composition execution outside genuine Started/current Normal scene");
    }
    void publishThreadPoint(NativeCompositionThreadInternal::Point point) {
        using P=NativeCompositionThreadInternal::Point;
        const unsigned old=mCompositionThreadPublication.load(std::memory_order_acquire);
        unsigned next=0;
        switch(point){
        case P::Seal:if(old==0)next=1;break;
        case P::Adopt:if(old==1)next=2;break;
        case P::RetryCommit:if(old==2)next=4;break;
        case P::DestroyRelease:if(old==1||old==2||old==4||old==5)next=3;break;
        case P::DestroyAdopt:if(old==3)next=4;break;
        case P::Retired:if(old==4||old==5)next=5;break;
        default:break;
        }
        if(!next)OSPanic(__FILE__,__LINE__,"composition invalid atomic publication transition");
        mCompositionThreadPublication.store(next,std::memory_order_release);
    }
    bool sourceScenarioTakoboSceneMessagesMatch(const GameSystemSceneController& controller,
            const SceneDataInitializer& initializer,unsigned long long generation,
            const NativeSceneMessages::SceneToken& actualToken) const {
        if (currentFixture.load(std::memory_order_acquire)!=this ||
            sceneGeneration.load(std::memory_order_acquire)!=generation || mGeneration!=generation ||
            lifecyclePhase.load(std::memory_order_acquire)!=LifecyclePhase::Constructed || (restartPending.load()&&!std::getenv("PETARI_DIAG_PLACEMENT")))
            return false;
        if (controller.mScene!=this || mCompositionInitializer!=&initializer || !mSceneMessagesAcquired ||
            !actualToken.owner || !actualToken.epoch ||
            mSceneMessageToken.owner!=actualToken.owner || mSceneMessageToken.epoch!=actualToken.epoch)
            return false;
        return !mario && !inputActor.load(std::memory_order_acquire) &&
            !init2HookActor.load(std::memory_order_acquire) && !init2Returned.load() && !started.load() &&
            actorControlCalls.load()==0;
    }
    const MarioActor& earlyAirMario(const LiveActor* air,const NativeOriginalStageComposition::EarthenPipeSceneBinding& binding) const {
        if(!NativeOriginalStageComposition::sourceCloudTunnelInitBorrowCurrent(air,binding))
            OSPanic(__FILE__,__LINE__,"early Air lacks exact Initializing Context authority");
        if(mCompositionThreadPublication.load(std::memory_order_acquire)!=0||
           binding.initializer!=mCompositionInitializer||binding.generation!=mGeneration||
           binding.messages.owner!=mSceneMessageToken.owner||binding.messages.epoch!=mSceneMessageToken.epoch||
           sceneGeneration.load()!=mGeneration||lifecyclePhase.load()!=LifecyclePhase::Constructed||
           init2Returned.load()||started.load()||(restartPending.load()&&!std::getenv("PETARI_DIAG_PLACEMENT"))||actorControlCalls.load()||
           !mario||inputActor.load()!=mario||init2HookActor.load()!=mario)
            OSPanic(__FILE__,__LINE__,"early Air physical init2-return marker or Fixture lifetime mismatch");
        return *mario;
    }

private:
    template<class Matrix>
    void reportCameraMatrix(const char* phase,const Matrix& matrix,int rows) const {
        float values[16]={};bool finite=true;
        for(int r=0;r<rows;++r) for(int c=0;c<4;++c) {
            values[r*4+c]=matrix.get(r,c);finite=finite && std::isfinite(values[r*4+c]);
        }
        // Fixed 16-slot payload; view/zone/inverse have count12, last4 zero padding.
        OSReport("[native-original-camera-matrix] generation=%llu tick=%llu actorCalls=%llu phase=%s count=%d finite=%d values=(%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g)\n",
                 mGeneration,tick,actorControlCalls.load(),phase,rows*4,finite,
                 values[0],values[1],values[2],values[3],values[4],values[5],values[6],values[7],
                 values[8],values[9],values[10],values[11],values[12],values[13],values[14],values[15]);
    }
    void reportOriginalCameraParameters() const {
        auto* director=MR::getCameraDirector();
        CameraParamChunkID_Tmp id;id.createStartID(MR::getCurrentStartZoneId(),static_cast<u16>(MR::getCurrentStartCameraId()));
        CameraParamChunk* chunk=director->mChunkHolder->getChunk(id);
        if (!chunk || !chunk->mParamChunkID || !chunk->mGeneralParam)
            OSPanic(__FILE__,__LINE__,"source Start camera chunk missing after native loader");
        const auto& p=*chunk->mGeneralParam;const auto& e=chunk->mExParam;
        OSReport("[native-original-camera-parameters] generation=%llu startZone=%d startId=%d chunk=%p zone=%d id=%s type=%s version=%u sorted=%d dist=%.9g angleA=%.9g angleB=%.9g num1=%d num2=%d axis=(%.9g,%.9g,%.9g) wpoint=(%.9g,%.9g,%.9g) up=(%.9g,%.9g,%.9g)\n",
                 mGeneration,MR::getCurrentStartZoneId(),MR::getCurrentStartCameraId(),chunk,
                 chunk->getZoneID(),chunk->mParamChunkID->mName,director->mHolder->getNameStrOf(chunk->mCameraTypeIndex),
                 director->mChunkHolder->mCameraVersion,director->mChunkHolder->mIsSorted,
                 p.mDist,p.mAngleA,p.mAngleB,p.mNum1,p.mNum2,p.mAxis.x,p.mAxis.y,p.mAxis.z,
                 p.mWPoint.x,p.mWPoint.y,p.mWPoint.z,p.mUp.x,p.mUp.y,p.mUp.z);
        OSReport("[native-original-camera-exparam] generation=%llu woffset=(%.9g,%.9g,%.9g) loffset=%.9g loffsetv=%.9g roll=%.9g fovy=%.9g camint=%d flag=%u useFovy=%d collisionOff=%d upper=%.9g lower=%.9g gndint=%d uplay=%.9g lplay=%.9g pushdelay=%d pushdelaylow=%d udown=%d vpanuse=%d vpanaxis=(%.9g,%.9g,%.9g)\n",
                 mGeneration,e.mWOffset.x,e.mWOffset.y,e.mWOffset.z,e.mLOffset,e.mLOffsetV,e.mRoll,e.mFovy,e.mCamInt,e.mFlag,
                 chunk->isOnUseFovy(),chunk->isCollisionOff(),e.mUpper,e.mLower,e.mGndInt,e.mUPlay,e.mLPlay,
                 e.mPushDelay,e.mPushDelayLow,e.mUDown,e.mVPanUse,e.mVPanAxis.x,e.mVPanAxis.y,e.mVPanAxis.z);
    }
    void reportOriginalCameraState() const {
        auto* director=MR::getCameraDirector();auto* game=director->mCameraManGame;
        CameraParamChunk* chunk=game->mChunk;
        CameraTargetPlayer* target=director->mTargetHolder->mTargetPlayer;
        const bool parallel=game->mCamera && director->mHolder->isCameraIndexType(director->mHolder->getIndexOf(game->mCamera),"CAM_TYPE_XZ_PARA");
        OSReport("[native-original-camera-state] generation=%llu tick=%llu actorCalls=%llu target=%p playerTarget=%p targetActor=%p expectedMario=%p targetExact=%d currentMan=%p gameMan=%p gameActive=%d eventCount=%u eventActive=%d startActive=%d startPosActive=%d startTime=%d chunk=%p zone=%d id=%s type=%s parallel=%d\n",
                 mGeneration,tick,actorControlCalls.load(),director->getTarget(),target,target?target->mActor:nullptr,mario,
                 target && director->getTarget()==target && target->mActor==mario,
                 director->getCurrentCameraMan(),game,director->getCurrentCameraMan()==game,director->mEventNum,
                 director->isEventCameraActive(),director->mIsStartCameraActive,game->mIsStartPosActive,director->mStartTime,
                 chunk,chunk?chunk->getZoneID():-1,chunk&&chunk->mParamChunkID?chunk->mParamChunkID->mName:"<none>",
                 chunk?director->mHolder->getNameStrOf(chunk->mCameraTypeIndex):"<none>",parallel);
        if (parallel) {
            const auto* camera=static_cast<const CameraParallel*>(game->mCamera);
            OSReport("[native-original-camera-parallel] generation=%llu tick=%llu actorCalls=%llu camera=%p angleX=%.9g angleY=%.9g dist=%.9g roundEnabled=%d\n",
                     mGeneration,tick,actorControlCalls.load(),camera,camera->mAngleX,camera->mAngleY,camera->mDist,camera->mIsEnableValid);
            reportCameraMatrix("camera-zone",camera->mZoneMatrix,3);
        }
    }
    mutable NativeCompositionSupportTicoBoundary::Token mSupportTicoToken{};
    mutable bool mSupportTicoAcquired=false;
    mutable NativeCompositionAvatarBoundary::Token mAvatarToken{};
    mutable bool mAvatarAcquired=false;
    NativeSceneMessages::SceneToken mSceneMessageToken{}; // Actual MessageHolder lifetime, not GameScene generation.
    bool mCompositionStarPoolAcquired=false; // Actual CPU preparation token is acquired only after begin succeeds.
    bool mSceneMessagesAcquired=false;
    std::atomic<unsigned> mCompositionThreadPublication{0};
    SceneDataInitializer* mCompositionInitializer=nullptr; // Actual scene-owned SDI, token invalidated before heap teardown.
    unsigned long long mGeneration=0;
    MarioActor* mario=nullptr;
    NativeCoinConsumer::Services* mCoinServices=nullptr;
    Kuribo* mOriginalKuribo=nullptr; // Borrowed scene/list-owned actor, never manually advanced.
    LiveActor* floor=nullptr;
    unsigned long long tick=0;
    Sky* mOriginalSky=nullptr; // Scene heap and NameObj executor own the native actor.
    NativeOriginalCameraAreas::Selection* mOriginalCameraAreas=nullptr; // Scene-heap owner, invalidated before request/destruction.
    NativeOriginalPipe::Pair* mOriginalPipe=nullptr; // Actual scene-owned capability, no static registry.
    CollectTicoHolder* mOptionalCollectTicoHolder=nullptr;
    mutable bool mOptionalCollectTicoValid=true;
    TVec3f mOriginalStart=TVec3f(0,0,0);
};
void FixtureAction::execute(Spine* spine) const { static_cast<NativeMarioGameScene*>(spine->mExecutor)->executeAction(); }
}


void requireCompositionThreadPoint(const Scene& supplied,const GameSystemSceneController& controller,
        const NativeOriginalStageComposition::EarthenPipeSceneBinding& binding,NativeCompositionThreadInternal::Point point){
    auto* scene=currentFixture.load(std::memory_order_acquire);
    if(!NativeOriginalStageComposition::requested()||!scene||static_cast<const Scene*>(scene)!=&supplied)
        OSPanic(__FILE__,__LINE__,"thread point has no actual current typed Fixture");
    auto* system=SingletonHolder<GameSystem>::get();
    if(!system||system->mSceneController!=&controller)OSPanic(__FILE__,__LINE__,"thread point foreign persistent controller");
    scene->validateThreadPoint(controller,binding,point);
}
void publishCompositionThreadPoint(const Scene& supplied,NativeCompositionThreadInternal::Point point){
    auto* scene=currentFixture.load(std::memory_order_acquire);
    if(!scene||static_cast<const Scene*>(scene)!=&supplied)OSPanic(__FILE__,__LINE__,"thread publication foreign Fixture");
    scene->publishThreadPoint(point);
}
const MarioActor& requireSourceCloudTunnelInitMario(const LiveActor* actor,
        const NativeOriginalStageComposition::EarthenPipeSceneBinding& binding){
    if(!NativeOriginalStageComposition::sourceCloudTunnelInitBorrowCurrent(actor,binding))
        OSPanic(__FILE__,__LINE__,"early Air Context pointer/epoch before Fixture borrow");
    auto* scene=currentFixture.load(std::memory_order_acquire);auto* system=SingletonHolder<GameSystem>::get();
    if(!scene||!system||!system->mSceneController||system->mSceneController->mScene!=scene)
        OSPanic(__FILE__,__LINE__,"early Air foreign current scene");
    return scene->earlyAirMario(actor,binding);
}
bool sourceScenarioTakoboSceneMessagesCurrent(const SceneDataInitializer& initializer,
        unsigned long long generation,const NativeSceneMessages::SceneToken& actualToken){
    if(!NativeOriginalStageComposition::requested()||!generation||!actualToken.owner||!actualToken.epoch)
        return false;
    // The SDI verifies ownerThread==OSGetCurrentThread, origin and Initializing POD
    // identities before this witness is entered; reassert that frozen data-only gate
    // before this Root function makes any SDK or Fixture-field borrow.
    NativeOriginalStageComposition::requireSourceScenarioTakoboDataOnlyPhase(initializer,generation);
    if(sceneGeneration.load(std::memory_order_acquire)!=generation||
       lifecyclePhase.load(std::memory_order_acquire)!=LifecyclePhase::Constructed||(restartPending.load()&&!std::getenv("PETARI_DIAG_PLACEMENT")))
        return false;
    auto* scene=currentFixture.load(std::memory_order_acquire);
    if(!scene)return false;
    auto* system=SingletonHolder<GameSystem>::get();
    if(!system||!system->mSceneController||system->mSceneController->mScene!=scene)return false;
    return scene->sourceScenarioTakoboSceneMessagesMatch(*system->mSceneController,initializer,generation,actualToken);
}
bool sourceAirDrawingSceneCurrent(){
    if(!NativeOriginalStageComposition::requested())return false;
    auto* scene=currentFixture.load(std::memory_order_acquire);auto* system=SingletonHolder<GameSystem>::get();
    if(!scene||!system||!system->mSceneController||system->mSceneController->mScene!=scene||
       system->mSceneController->getCurrentSceneForExecute()!=scene)return false;
    (void)NativeOriginalStageComposition::requireSourceAirDrawingContext();return true;
}
void releaseSourceCompositionForDestruction(const GameSystemSceneController& controller,const Scene* supplied){
    if(!NativeOriginalStageComposition::requested())return;
    auto* scene=currentFixture.load(std::memory_order_acquire);
    if(!scene||static_cast<const Scene*>(scene)!=supplied)return; // Foreign Logo/menu keep the exact parent.
    NativeOriginalStageComposition::transitionSourceCompositionDestruction(*scene,controller,false);
}
void adoptSourceCompositionDestruction(const GameSystemSceneController& controller,const Scene* supplied){
    if(!NativeOriginalStageComposition::requested())return;
    auto* scene=currentFixture.load(std::memory_order_acquire);
    if(!scene||static_cast<const Scene*>(scene)!=supplied)return;
    NativeOriginalStageComposition::transitionSourceCompositionDestruction(*scene,controller,true);
}

NativeOriginalPipe::Pair& requirePipePair() {
    auto* scene=currentFixture.load();
    if (!scene) OSPanic(__FILE__,__LINE__,"Pipe has no current actual Fixture");
    return scene->requiredPipePair();
}
const CollectTicoHolder* requireAbsentCollectTicoOwner(std::uint64_t generation) {
    const auto* scene=currentFixture.load();
    if (!scene) OSPanic(__FILE__,__LINE__,"CollectTico capability has no current Fixture");
    return scene->absentCollectTicoOwner(generation);
}
NativeCoinConsumer::Services& requireCoinServices() {
    NativeMarioGameScene* scene=currentFixture.load();
    if (!scene) OSPanic(__FILE__,__LINE__,"Coin context has no live actual scene");
    return scene->requiredCoinServices();
}

bool enabled() {
    const char* env=std::getenv("PETARI_NATIVE_MARIO_FIXTURE");
    if (NativeOriginalStageComposition::requested() && (!env || std::strcmp(env,"1")!=0))
        OSPanic(__FILE__,__LINE__,"original stage composition requires existing SB4E01 Fixture engine owner");
    if(!env || std::strcmp(env,"1")!=0) return false;
    if(!NativeStationedG2::active()) OSPanic(__FILE__,__LINE__,"native Mario fixture requires actual SB4E01 profile");
    return true;
}
void prepareMetadata() {
    if(!enabled()) return;
    MR::mountArchive("/StageData/IslandFleetGalaxy/IslandFleetGalaxyScenario.arc",MR::getStationedHeapNapa());
    if(!MR::receiveArchive("/StageData/IslandFleetGalaxy/IslandFleetGalaxyScenario.arc"))
        OSPanic(__FILE__,__LINE__,"missing original IslandFleetGalaxy scenario metadata");
    if (NativeOriginalStageComposition::requested()) {
        // PlanetMapCreator consumes this real factory table before SDI begin.
        const char* archive="/ObjectData/PlanetMapDataTable.arc";
        MR::mountArchive(archive,MR::getStationedHeapNapa());
        if (!MR::receiveArchive(archive))
            OSPanic(__FILE__,__LINE__,"missing original composition factory table: %s",archive);
        milestone("original PlanetMapDataTable resident before native PlanetMapCreator");
        const char* product="/ObjectData/ProductMapObjDataTable.arc";
        MR::mountArchive(product,MR::getStationedHeapNapa());
        if (!MR::receiveArchive(product))
            OSPanic(__FILE__,__LINE__,"missing original composition ProductMap factory table: %s",product);
        const char* actions="/AudioRes/Info/ActionSound.arc";
        MR::mountArchive(actions,MR::getStationedHeapNapa());
        if (!MR::receiveArchive(actions))
            OSPanic(__FILE__,__LINE__,"missing original composition action-sound table: %s",actions);
        milestone("original ProductMap/ActionSound resident before source factory and actor init");
        const char* supportTico="/ObjectData/SupportTico.arc";
        MR::mountArchive(supportTico,MR::getStationedHeapNapa());
        if (!MR::receiveArchive(supportTico))
            OSPanic(__FILE__,__LINE__,"missing original composition SupportTico owner resource: %s",supportTico);
    }
    if (NativeFirstWorld::enabled()) {
        const char* archives[]={"/ObjectData/UFOShapePassThroughPlanet.arc","/ObjectData/PlanetMapDataTable.arc"};
        for (const char* archive:archives) {
            MR::mountArchive(archive,MR::getStationedHeapNapa());
            if (!MR::receiveArchive(archive))
                OSPanic(__FILE__,__LINE__,"missing original terrain dependency: %s",archive);
        }
        milestone("original main terrain/model table resident; separate Parts object is not adopted");
    }
    milestone("original scenario mounted before real ScenarioDataParser constructor");
}
void requestAfterStationed(GameSystemSceneController* controller) {
    if(!enabled()) return;
    if(requested || !controller || controller->isExistRequest()) OSPanic(__FILE__,__LINE__,"fixture scene request ownership conflict");
    auto* system=SingletonHolder<GameSystem>::get();
    if(!system->mSequenceDirector || !system->mSequenceDirector->isInitializedGameDataHolder() || !system->mSequenceDirector->getGameDataHolder())
        OSPanic(__FILE__,__LINE__,"fixture requires actual CurrentUserFile/GameDataHolder");
    if(!controller->mScenarioParser)
        OSPanic(__FILE__,__LINE__,"fixture requires actual original ScenarioDataParser");
    const ScenarioData* data=controller->mScenarioParser->getScenarioData(stageName);
    if(!data || !data->getScenarioDataIter(1).isValid() || data->getZoneNum()!=11
       || !data->getZoneName(0) || std::strcmp(data->getZoneName(0),stageName)!=0)
        OSPanic(__FILE__,__LINE__,"fixture requires registered original scenario1 and eleven-zone metadata");
    OSReport("[native-mario-fixture] parser-registered parser=%p data=%p stage=%s scenario=1 row=%d zones=%d firstZone=%s\n",controller->mScenarioParser,data,data->mGalaxyName,data->getScenarioDataIter(1).mIndex,data->getZoneNum(),data->getZoneName(0));
    stationedAvailable=true;
    if (!logoEnded) {
        milestone("stationed/parser/UserFile validated; waiting for actual Logo completion and SaveData preload");
        return;
    }
    if (NativeOriginalStageComposition::requested())
        NativeSourceDreamerPlayResult::resetBeforeFirstSourceStage(*controller);
    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage(std::getenv("PETARI_V1")?"FileSelect":stageName);
    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;
    controller->requestChangeScene();
    if(std::getenv("PETARI_V1"))std::fprintf(stderr,"[v1] logo fini, demande de FileSelect\n");
    MR::setStarPointerModeBase();
    requested=true;
    milestone("requested real Game scene through existing SceneController");
}
void v1AllerAuNiveau(bool selection);
void v1AllerAuVaisseau();
void v1PrologueTest();
void v1VaisseauSansEtoile();
void startWhenReady(GameSystemSceneController* controller) {
    if (!enabled() || !controller) return;
    auto* system=SingletonHolder<GameSystem>::get();
    if (system->mSceneController!=controller)
        OSPanic(__FILE__,__LINE__,"fixture start must use the actual GameSystem SceneController");
    if (logoRequested && !logoStarted && std::strcmp(controller->mCurrSceneControlInfo.mScene,"Logo")==0
        && controller->isReadyToStartScene()) {
        // Genuine G2 auto-start order: ready -> actual start -> SystemStart pulse effects.
        GameSequenceFunction::startScene();
        logoStarted=true;
        system->mErrorWatcher->setPermissionUpdateWiiRemoteStatus(false);
        GameSystemFunction::tryToLoadSystemArchive();
        milestone("real Logo started; real stationed loading requested");
        return;
    }
    if(std::getenv("PETARI_V1")&&requested&&!started&&v1Ordinaire(controller->mCurrSceneControlInfo.mStage)){
        {const char* t="\203\126\201\133\203\223\217\211\212\372\211\273";if(MR::isSuspendedAsyncExecuteThread(t)){MR::resumeAsyncExecuteThread(t);std::fprintf(stderr,"[v1] init FileSelect reveillee\n");}}
        if(controller->isReadyToStartScene()){GameSequenceFunction::startScene();started.store(true);MR::forceOpenWipeFade();v1OuvrirBlancSiCarte();std::fprintf(stderr,"[v1] scene %s demarre\n",controller->mCurrSceneControlInfo.mStage);std::fprintf(stderr,"[v1] scenario %d\n",int(controller->mCurrSceneControlInfo.mScenarioNo));if(std::getenv("PETARI_V1_PROLOGUE_REEL")&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")&&controller->mCurrSceneControlInfo.mScenarioNo==1&&!v1DrapeauOuverture(-1)){MR::setPlayerSwingPermission(false);v1DrapeauOuverture(1);std::fprintf(stderr,"[v1-sequence] ouverture jouee : drapeau pose, toupie interdite\n");}}
        return;
    }
    if(started&&v1Ordinaire(controller->mCurrSceneControlInfo.mStage)){
        {auto* seq=SingletonHolder<GameSystem>::get()->mSequenceDirector->mGameSequenceProgress;if(seq&&seq->mStarPointerOnOffController)seq->mStarPointerOnOffController->update();MR::setStarPointerCameraMtxAtGameScene();}
        static unsigned images=0;const char* saut=std::getenv("PETARI_V1_SAUT");
        if(const char* pp=std::getenv("PETARI_V1_POSER_PROLOGUE"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")){static unsigned ig=0;++ig;for(const char* q=pp;q&&*q;){unsigned at=0;float x=0,y=0,z=0;if(std::sscanf(q,"%u:%f,%f,%f",&at,&x,&y,&z)!=4)break;if(ig==at){TVec3f d(x,y,z);MR::setPlayerPos(d);std::fprintf(stderr,"[v1-sequence] image=%u mario pose en %.0f,%.0f,%.0f\n",ig,x,y,z);}q=std::strchr(q,59);if(q)++q;}}
        if(std::getenv("PETARI_V1_VILLAGE_CHUTE")){static unsigned iv=0;if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy"))v1VillageChuteTest(++iv);else if(iv){iv=0;v1VillageOublierChutes();}}
        {static unsigned ip=0;const char* sp=std::getenv("PETARI_V1_PROLOGUE");if(sp&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++ip==unsigned(std::atoi(sp))){v1PrologueTest();return;}}
        {static unsigned it=0;if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")&&++it%120==1){const TVec3f& p=*MR::getPlayerPos();const TVec3f c=MR::getCamPos();std::fprintf(stderr,"[v1-prologue] image=%u mario=%.0f,%.0f,%.0f camera=%.0f,%.0f,%.0f sol=%d mort=%d demo=%d volet=%d/%d\n",it,p.x,p.y,p.z,c.x,c.y,c.z,int(MR::isOnGroundPlayer()),int(MR::isPlayerDead()),int(MR::isDemoActive()),int(MR::isWipeActive()),int(MR::isWipeBlank()));}}
        if(const char* dp=std::getenv("PETARI_V1_DEMO_POSER"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")){static unsigned idp=0;++idp;for(const char* q=dp;q&&*q;){unsigned at=0;float x=0,y=0,z=0;if(std::sscanf(q,"%u:%f,%f,%f",&at,&x,&y,&z)==4&&at==idp){TVec3f d(x,y,z);MR::setPlayerPos(d);std::fprintf(stderr,"[v1-demo] aide : Mario pose en %.0f,%.0f,%.0f (image %u)\n",x,y,z,idp);}q=std::strchr(q,';');if(q)++q;}}
        if(const char* po=std::getenv("PETARI_V1_LIVRE_POSER"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")){static unsigned ipo=0,fait=0;++ipo;unsigned at=0;float x=0,y=0,z=0;if(std::sscanf(po,"%u:%f,%f,%f",&at,&x,&y,&z)==4&&ipo==at&&!fait){fait=1;TVec3f d(x,y,z);MR::setPlayerPos(d);std::fprintf(stderr,"[v1-livre] aide : Mario pose en %.0f,%.0f,%.0f\n",x,y,z);}}
        AudG2SoundLayerTick();  // couche-son : couche son des zones (Sound.arc)
        {static unsigned iv=0;const char* sv=std::getenv("PETARI_V1_VAISSEAU");if(sv&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++iv==unsigned(std::atoi(sv))){v1VaisseauSansEtoile();return;}}
        {static unsigned it=0;if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"MarioFaceShipGalaxy")&&++it%120==1){const TVec3f& p=*MR::getPlayerPos();std::fprintf(stderr,"[v1-vaisseau] image=%u mario=%.0f,%.0f,%.0f sol=%d\n",it,p.x,p.y,p.z,int(MR::isOnGroundPlayer()));}if(const char* pl=std::getenv("PETARI_V1_PLACER"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"MarioFaceShipGalaxy")){static unsigned fait=0;for(const char* q=pl;q&&*q;){unsigned at=0;float x=0,y=0,z=0;if(std::sscanf(q,"%u:%f,%f,%f",&at,&x,&y,&z)!=4)break;if(it==at&&fait!=at){fait=at;TVec3f d(x,y,z);MR::setPlayerPos(d);std::fprintf(stderr,"[v1-placer] image=%u mario pose en %.0f,%.0f,%.0f\n",it,x,y,z);}q=std::strchr(q,59);if(q)++q;}}}
        if(saut&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau(std::getenv("PETARI_V1_SELECTION")!=nullptr);
        return;
    }
    if (!requested || started || std::strcmp(controller->mCurrSceneControlInfo.mScene,"Game")!=0
        || !controller->isReadyToStartScene()) return;
    if (currentFixture.load()!=controller->mScene || !init2Returned.load() || !inputActor.load())
        OSPanic(__FILE__,__LINE__,"fixture ready scene lacks actual init2 owner");
    GameSequenceFunction::startScene();
    started.store(true);
    lifecyclePhase.store(LifecyclePhase::Started);
    const bool restarted=restartPending.exchange(false);
    gDiagSceneRetiring=false;
    OSReport("[native-fixture-cycle] start-return generation=%llu scene=%p actor=%p restart=%d actorCalls=%llu\n",
             sceneGeneration.load(),controller->mScene,inputActor.load(),restarted,actorControlCalls.load());
}
void v1AllerAuNiveau(bool selection) {
    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;
    if(!controller||controller->isExistRequest())return;
    gV1SceneOrdinaire=false;started.store(false);
    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage(stageName);
    controller->mNextSceneControlInfo.mScenarioNo=selection?-1:1;controller->mNextSceneControlInfo.mSelectedScenarioNo=selection?-1:1;
    controller->requestChangeScene();
    if(selection){controller->startScenarioSelectScene();MR::setStarPointerModeBase();std::fprintf(stderr,"[scenario] selection demandee\n");}
    std::fprintf(stderr,"[v1] depart vers le niveau\n");
}
static char gV1ResultatGalaxie[48];
static int gV1ResultatScenario=-1;
static void v1PoserResultat(const char* galaxie,int scenario){std::snprintf(gV1ResultatGalaxie,sizeof(gV1ResultatGalaxie),"%s",galaxie);gV1ResultatScenario=scenario;std::fprintf(stderr,"[v1-transfo] resultat de niveau %s %d\n",galaxie,scenario);}
bool v1PrendreResultatEtoile(const char* galaxie,int scenario){
    const bool oui=gV1ResultatScenario==scenario&&!std::strcmp(gV1ResultatGalaxie,galaxie);
    gV1ResultatScenario=-1;gV1ResultatGalaxie[0]=0;
    return oui;
}
bool v1HorsPremierNiveau(){
    if(!std::getenv("PETARI_V1"))return false;
    auto* c=SingletonHolder<GameSystem>::get()?SingletonHolder<GameSystem>::get()->mSceneController:nullptr;if(!c)return false;
    const char* s=*c->mNextSceneControlInfo.mStage?c->mNextSceneControlInfo.mStage:c->mCurrSceneControlInfo.mStage;
    const unsigned l=s?unsigned(std::strlen(s)):0u;
    const bool hors=v1Ordinaire(s)&&l>6&&!std::strcmp(s+l-6,"Galaxy");static const char* vu=nullptr;
    if(hors&&vu!=s){vu=s;std::fprintf(stderr,"[v1] compositions natives inactives sur %s\n",s);}
    return hors;
}
void v1PrologueTest();
void v1ApresFichier() {
    if (std::getenv("PETARI_V1_PROLOGUE_REEL") && !v1DrapeauOuverture(-1)) {
        std::fprintf(stderr, "[v1-sequence] ouverture non jouee : prologue\n");
        v1PrologueTest();
        return;
    }
    v1AllerAuNiveau(true);
}
void v1PrologueTest() {
    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;
    if(!controller||controller->isExistRequest())return;
    gV1SceneOrdinaire=false;started.store(false);
    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("PeachCastleGalaxy");
    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;
    controller->requestChangeScene();
    std::fprintf(stderr,"[v1-livre] saut de test vers le prologue (PeachCastleGalaxy 1)\n");
}
void v1VaisseauSansEtoile() {
    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;
    if(!controller||controller->isExistRequest())return;
    gV1SceneOrdinaire=false;started.store(false);
    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("MarioFaceShipGalaxy");
    {const char* sc=std::getenv("PETARI_V1_VAISSEAU_SCENARIO");int n=sc?std::atoi(sc):1;if(n<1||n>4)n=1;
     controller->mNextSceneControlInfo.mScenarioNo=n;controller->mNextSceneControlInfo.mSelectedScenarioNo=n;
     controller->requestChangeScene();
     std::fprintf(stderr,"[v1] saut de test vers le vaisseau scenario %d\n",n);}
    if(const char* e=std::getenv("PETARI_V1_VAISSEAU_ETOILE"))if(std::atoi(e)==1)v1PoserResultat("IslandFleetGalaxy",1);
}
void v1AllerALaCarte() {
    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;
    if(!controller||controller->isExistRequest())return;
    gV1SceneOrdinaire=false;started.store(false);
    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("WorldMap01Galaxy");
    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;
    controller->requestChangeScene();
    std::fprintf(stderr,"[v1] depart vers la carte WorldMap01Galaxy\n");
}
void v1RetourAuVaisseau() {
    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;
    if(!controller||controller->isExistRequest())return;
    gV1SceneOrdinaire=false;started.store(false);
    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("MarioFaceShipGalaxy");
    controller->mNextSceneControlInfo.mScenarioNo=2;controller->mNextSceneControlInfo.mSelectedScenarioNo=2;
    controller->requestChangeScene();
    std::fprintf(stderr,"[v1] retour de la carte au vaisseau, scenario 2\n");
}
void v1AllerAuVaisseau() {
    auto* system=SingletonHolder<GameSystem>::get();
    auto* controller=system->mSceneController;
    if(!controller||controller->isExistRequest())return;
    bool v1Nouvelle=true;
    if(GameDataHolder* holder=system->mSequenceDirector->getGameDataHolder()){v1Nouvelle=!holder->hasPowerStar(stageName,1);holder->setPowerStar(stageName,1,true);std::fprintf(stderr,"[v1] etoile %s 1 posee, total %d\n",stageName,int(holder->calcCurrentPowerStarNum()));}
    v1SauverPartie();
    v1PoserResultat(stageName,1);
    gV1SceneOrdinaire=false;started.store(false);
    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("MarioFaceShipGalaxy");
    const int v1Scenario=(v1Nouvelle&&!std::strcmp(stageName,"IslandFleetGalaxy"))?1:2;
    controller->mNextSceneControlInfo.mScenarioNo=v1Scenario;controller->mNextSceneControlInfo.mSelectedScenarioNo=v1Scenario;
    controller->requestChangeScene();
    std::fprintf(stderr,"[v1] depart vers le vaisseau, scenario %d (etoile %s)\n",v1Scenario,v1Nouvelle?"nouvelle":"deja acquise");
}
void requestStartupScene(const char* name) {
    if (!enabled() || !name || std::strcmp(name,"Logo")!=0)
        OSPanic(__FILE__,__LINE__,"scene request outside native fixture startup corridor: %s",name?name:"(null)");
    auto* system=SingletonHolder<GameSystem>::get();
    auto* controller=system->mSceneController;
    if (!controller || logoRequested || controller->isExistRequest() || controller->mIsResetProcessing)
        OSPanic(__FILE__,__LINE__,"native Logo request ownership conflict");
    controller->mNextSceneControlInfo.setScene(name);
    controller->mNextSceneControlInfo.setStage("");
    controller->mNextSceneControlInfo.mScenarioNo=-1;
    controller->requestChangeScene();
    MR::setStarPointerModeBase();
    logoRequested=true; // private counterpart of G2 GameSequence pending-start, not a ready claim
    milestone("requested real Logo via SceneController with G2 stage/scenario reset");
}
void notifyStartupSceneEnd() {
    auto* system=SingletonHolder<GameSystem>::get();
    auto* controller=system->mSceneController;
    if (!enabled() || !controller || !logoStarted || logoEnded || !stationedAvailable || requested
        || std::strcmp(controller->mCurrSceneControlInfo.mScene,"Logo")!=0
        || !system->isDoneLoadSystemArchive() || controller->isExistRequest()
        || !system->mSequenceDirector->mSaveDataHandleSequence
        || system->mSequenceDirector->mSaveDataHandleSequence->isActive())
        OSPanic(__FILE__,__LINE__,"Logo completion outside true stationed/preload phase");
    // Authored normal-scene destination. G2's full FileSelect/Title effects are not simulated.
    logoEnded=true;
    milestone("actual Logo completion after SaveData preload; requesting authored Game");
    requestAfterStationed(controller);
}
Scene* createScene(const char* name) {
    if(std::getenv("PETARI_V1")){auto* c=SingletonHolder<GameSystem>::get()->mSceneController;if(c&&(v1Ordinaire(c->mNextSceneControlInfo.mStage)||(!*c->mNextSceneControlInfo.mStage&&v1Ordinaire(c->mCurrSceneControlInfo.mStage)))){std::fprintf(stderr,"[v1] scene Game ordinaire pour %s\n",*c->mNextSceneControlInfo.mStage?c->mNextSceneControlInfo.mStage:c->mCurrSceneControlInfo.mStage);return nullptr;}}
    return enabled() && name && std::strcmp(name,"Game")==0 ? new NativeMarioGameScene() : nullptr;
}
JKRArchive* receiveStageMap(const char* zoneName) {
    char path[256];std::snprintf(path,sizeof(path),"/StageData/%s/%sMap.arc",zoneName,zoneName);
    JKRArchive* archive=MR::receiveArchive(path);
    if(!archive) OSPanic(__FILE__,__LINE__,"missing original G2 Map archive %s",path);
    return archive;
}
static bool diagStageClear=false;
void requestRestartAfterMiss() {
    if(std::getenv("PETARI_DIAG_PLACEMENT")){gDiagRestartQueued=true;return;}
    doRestartAfterMissDiag();
}
void doRestartAfterMissDiag() {
    if(NativeOriginalStageComposition::requested()){
        auto* actual=currentFixture.load(std::memory_order_acquire);
        if(!actual)OSPanic(__FILE__,__LINE__,"composition retry lacks actual Fixture");
        NativeOriginalStageComposition::requireSourceCompositionExecution(*actual);
    }
    auto* system=SingletonHolder<GameSystem>::get();
    auto* controller=system?system->mSceneController:nullptr;
    const auto* scene=currentFixture.load();
    const MarioActor* actor=inputActor.load();
    if (!enabled() || !controller || !scene || controller->mScene!=scene || !actor
        || !requested || !logoEnded || !stationedAvailable || !started.load() || !init2Returned.load()
        || init2HookActor.load()!=actor || actorControlCalls.load()==0 || restartPending.load()
        || controller->isExistRequest() || controller->mIsResetProcessing
        || std::strcmp(controller->mCurrSceneControlInfo.mScene,"Game")!=0
        || std::strcmp(controller->mCurrSceneControlInfo.mStage,stageName)!=0
        || controller->getCurrentScenarioNo()!=1 || controller->getCurrentSelectedScenarioNo()!=1
        || MR::getMarioHolder()->getMarioActor()!=actor || !actor->mBinder
        || (!MR::isPlayerDead()&&!diagStageClear) || MR::isWipeActive() || !MR::isWipeBlank())
        OSPanic(__FILE__,__LINE__,"restart outside completed native fixture miss/wipe lifecycle");
    const bool diagCleared=diagStageClear;diagStageClear=false;if(diagCleared)gDiagRetried=false;
    if (NativeOriginalStageComposition::requested()) {
        NativeOriginalStageComposition::beginSourceCompositionRetryRetirement(*scene,*controller);
        NativeSourceDreamerPlayResult::advanceAttemptAndClearPadBeforeRetry(*controller);
        NativeOriginalStageComposition::commitSourceCompositionRetryRetirement(*scene,*controller);
    }
    // Same diagnostic destination; no original checkpoint/Story/galaxy progression is simulated.
    controller->mNextSceneControlInfo.setScene("Game");
    controller->mNextSceneControlInfo.setStage(stageName);
    controller->mNextSceneControlInfo.mScenarioNo=1;
    controller->mNextSceneControlInfo.mSelectedScenarioNo=1;
    controller->mNextSceneControlInfo.setStartIdInfo((std::getenv("PETARI_DIAG_PLACEMENT")&&!diagCleared)?*MR::getPlayerRestartIdInfo():*controller->mCurrSceneControlInfo.mStartIdInfo);
    if(std::getenv("PETARI_DIAG_PLACEMENT"))std::fprintf(stderr,"[diag-restart] relance, depart no=%d zone=%d\n",int(MR::getPlayerRestartIdInfo()->_0),int(MR::getPlayerRestartIdInfo()->mZoneID));
    gDiagRetried=(gDiagRetried||std::getenv("PETARI_DIAG_PLACEMENT")!=nullptr)&&!diagCleared;
    restartPending.store(true);
    gDiagSceneRetiring=std::getenv("PETARI_DIAG_PLACEMENT")!=nullptr;
    started.store(false); // The previous actor is no longer an input-ready running scene.
    lifecyclePhase.store(LifecyclePhase::RestartRequested);
    scene->invalidateCompositionSupportTico();
    scene->invalidateCompositionAvatar();
    scene->invalidateCompositionStarPool();
    scene->invalidateSceneMessages("before-restart-request");
    scene->invalidateComposition();
    scene->invalidateCoinObservation();
    scene->invalidatePipeCapability();
    NativeFirstWorld::invalidateOriginalTerrainObservation(sceneGeneration.load());
    controller->requestChangeScene();
    if (!controller->isExistRequest())
        OSPanic(__FILE__,__LINE__,"actual SceneController rejected fixture restart");
    MR::setStarPointerModeBase();
    OSReport("[native-fixture-cycle] restart-request generation=%llu scene=%p actor=%p actorCalls=%llu death=1 wipeClosed=1\n",
             sceneGeneration.load(),scene,actor,actorControlCalls.load());
}
void diagExitAfterStageClear(){diagExitPending=true;}
void diagRunExit(){if(std::getenv("PETARI_V1")){v1AllerAuVaisseau();diagExitRan=true;return;}diagStageClear=true;requestRestartAfterMiss();diagExitRan=true;}
unsigned long long diagSceneGeneration(){return sceneGeneration.load();}
LifecycleSnapshot observeLifecycle() {
    const LifecyclePhase before=lifecyclePhase.load();
    const auto generation=sceneGeneration.load();
    LifecycleSnapshot out{generation,actorControlCalls.load(),before,
                          inputActor.load()!=nullptr,init2Returned.load(),started.load(),false};
    out.stable=before!=LifecyclePhase::Constructing && before!=LifecyclePhase::Destroying
        && before==lifecyclePhase.load() && generation==sceneGeneration.load();
    return out;
}
bool inputReady(const MarioActor* actor, unsigned long long* count) {
    // No MR queries, callbacks, actor dereference or state transition in this reader.
    const MarioActor* owner = inputActor.load();
    const unsigned long long calls = actorControlCalls.load();
    const bool ready = actor && actor == owner && init2Returned.load()
        && init2HookActor.load() == actor && started.load() && calls != 0
        && inputActor.load() == owner;
    if (count) *count = actor && actor == owner ? calls : 0;
    return ready;
}
void noteActor(const char* event,const MarioActor* actor) {
    if(!enabled())return;
    if (NativeOriginalStageComposition::requested() && std::strcmp(event,"init2-enter")==0) {
        auto* scene=currentFixture.load();
        if(!scene&&std::getenv("PETARI_V1"))return;
        if (!scene) OSPanic(__FILE__,__LINE__,"source Mario init2 without composition scene owner");
        scene->adoptCompositionMario(actor);
    }
    if (actor == inputActor.load() && std::strcmp(event,"init2-return") == 0)
        init2HookActor.store(actor);
    if(std::strcmp(event,"control")==0) {
        if (actor == inputActor.load()) {
            const auto calls=actorControlCalls.fetch_add(1)+1;
            const LifecyclePhase phase=lifecyclePhase.load();
            if (phase==LifecyclePhase::Started || phase==LifecyclePhase::Controlled) {
                lifecyclePhase.store(LifecyclePhase::Controlled);
                if (calls==1) OSReport("[native-fixture-cycle] first-control generation=%llu actor=%p actorCalls=%llu\n",
                                      sceneGeneration.load(),actor,calls);
            }
        }
        ++controlCalls;
        if(controlCalls>8 && controlCalls%60) return;
    }
    OSReport("[native-mario-source] event=%s calls=%llu actor=%p binder=%p p=(%.9g,%.9g,%.9g) v=(%.9g,%.9g,%.9g)\n",event,controlCalls,actor,actor->mBinder,actor->mPosition.x,actor->mPosition.y,actor->mPosition.z,actor->mVelocity.x,actor->mVelocity.y,actor->mVelocity.z);
}
}
