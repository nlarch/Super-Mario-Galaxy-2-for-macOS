#include <vector>
#include <limits>
#include <petari/host_allocation.hpp>
#include "NativeScenarioTakoboPlacementKey.hpp"
#include "NativeScenarioTakoboTokenLifecycleV4.hpp"
#include "NativeScenarioTakoboTokenPolicy.hpp"
#include "NativeScenarioTakoboTransport.hpp"
#include "NativeScenarioTakoboFactoryRetirement.hpp"
#include "ScenarioTakoboFactoryPolicy.hpp"
#include "NativeScenarioTakoboPosition.hpp"
#include "NativeScenarioTakoboProviderLedger.hpp"
#include "NativeTakoboRuntime.hpp"
#include "Game/Enemy/Takobo.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "NativeSourceAsteroidBLodBoundary.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/LiveActor/EffectKeeper.hpp"
#include "NativeSourceAsteroidBPlacementClassifier.hpp"
#include "NativeSourceAsteroidBParameters.hpp"
#include "NativeUfoPassThroughFields.hpp"
#include "Game/MapObj/MapObjActor.hpp"
#include "Game/LiveActor/LodCtrl.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/System/ResourceInfo.hpp"
#include "Game/AudioLib/AudAnmSoundObject.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include <JSystem/J3DGraphAnimator/J3DModelData.hpp>
#include <JSystem/JUtility/JUTNameTab.hpp>
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <JSystem/JKernel/JKRSolidHeap.hpp>
#include "NativeScenarioAsteroidBPlacement.hpp"
#include "NativeStageAsteroidBBinding.hpp"
#include "NativeStageAirProfiles.hpp"
#include "NativeSourceStarPieceFollowChildren.hpp"
#include "NativeSourceFollowChildFrame.hpp"
#include "NativeSourceFollowChildPlacementGuard.hpp"
#include "SourceFollowPolicy.hpp"
#include "Game/MapObj/StarPieceFollowGroup.hpp"
#include "Game/MapObj/StarPiece.hpp"
#include "Game/MapObj/StarPieceDirector.hpp"
#include "Game/LiveActor/ModelManager.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/Scene/ScenePlayingResult.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include <cstdlib>
#include "NativeStageStarPieceFollowGroupBinding.hpp"
#include "NativeSourceCloudTunnelInitMario.hpp"
#include "NativeSourceAirDrawingScene.hpp"
#include "NativeSourceCompositionThreadRetry.hpp"
#include "NativeCompositionThreadInternal.hpp"
#include "NativeCompositionThreadPolicy.hpp"
#include "NativeCompositionAvatarPositionBoundary.hpp"
#include "NativeDirectMarioPositionPolicy.hpp"
#include "Game/Map/Air.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSystemSceneController.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include "NativeCompositionCoinFollowInternal.hpp"
#include "NativeStageSpinSwitchAreaBinding.hpp"
#include "NativeCompositionSwingActionWatcher.hpp"
#include "NativeCompositionSwingActionRetirement.hpp"
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/AreaObj/AreaObjContainer.hpp"
#include "NativeStageUfoPassThroughBinding.hpp"
#include "NativeStageYoshiFruitBinding.hpp"
#include "NativeStageKickStoneBinding.hpp"
#include "NativeMarioRestart.hpp"
#include "NativeStageEarthenPipeBinding.hpp"
#include "NativeStageSupportFlushPointBinding.hpp"
#include "NativeStageCutBushGroupBinding.hpp"
#include "NativeStagePlantGroupBinding.hpp"
#include "Game/NameObj/ModelChangableObjFactory.hpp"
#include "NativeStageTimerSwitchBinding.hpp"
#include "NativeStageKuriboBinding.hpp"
#include "NativeCompositionPlacedCoin.hpp"
#include "Game/MapObj/Coin.hpp"
#include <JSystem/JKernel/JKRArchive.hpp>
#include "NativeStageTakoboBinding.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeSourceSupportBorrow.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "NativeSourceSupportPlay.hpp"
#include "NativeStageSpinBinding.hpp"
#include "NativeScenarioSpinDriverProfile.hpp"
#include "NativeScenarioSpinDriverCredits.hpp"
#include "Game/MapObj/SuperSpinDriver.hpp"
#include "NativeStageSkyBinding.hpp"
#include "Game/Map/PlanetMapCreator.hpp"
#include "NativeStageCameraAreaBinding.hpp"
#include "NativeScenarioCameraAreaProfile.hpp"
#include "NativeScenarioMessageAreaProfile.hpp"
#include "NativeScenarioSwitchAreaProfile.hpp"
#include "NativeScenarioSpinGuidanceAreaProfile.hpp"
#include "NativeScenarioDeathAreaBinding.hpp"
#include "NativeDeathAreaRecord.hpp"
#include "NativeScenarioDepthOfFieldAreaBinding.hpp"
#include "NativeScenarioNonSleepAreaBinding.hpp"
#include "NativeScenarioDreamerDeadCountAreaBinding.hpp"
#include "NativeSourceDreamerMissStorage.hpp"
#include "NativeCompositionAvatarBoundary.hpp"
#include "NativeDepthOfFieldAreaRecord.hpp"
#include "NativeSourceDepthOfFieldRenderer.hpp"
#include "NativeSourceDofRendererPolicy.hpp"
#include "Game/Screen/DepthOfFieldBlur.hpp"
#include "Game/Screen/ImageEffectResource.hpp"
#include "Game/Screen/ImageEffectSystemHolder.hpp"
#include "Game/AreaObj/DepthOfFieldArea.hpp"
#include "Game/Map/StageSwitch.hpp"
#include "NativeMessagePriorityLedger.hpp"
#include "NativeStageGenericAreaVolumes.hpp"
#include "NativeScenarioViewGroupProfile.hpp"
#include "NativeStageMessageAreaBinding.hpp"
#include "NativeStageSwitchAreaBinding.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageAreaBinding.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "NativeMarioFixture.hpp"
#include "Game/Scene/PlacementInfoOrdered.hpp"
#include "Game/Gravity/GlobalGravityObj.hpp"
#include "Game/NameObj/NameObjFactory.hpp"
#include "Game/Util/SystemUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include <revolution/os.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "Game/Scene/SceneDataInitializer.hpp"
#include "Game/NameObj/NameObjArchiveListCollector.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/Scene/StageFileLoader.hpp"
#include "Game/Screen/LuigiLetter.hpp"
#include "Game/Util/FileUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/SceneUtil.hpp"

SceneDataInitializer::SceneDataInitializer() : NameObj("SceneDataInitializer") {
    mFileLoader = nullptr;
    mDataHolder = nullptr;
}

#include <cstdlib>
static bool diagPlacement(){static const bool on=std::getenv("PETARI_DIAG_PLACEMENT")!=nullptr;return on;}
#include <cstdarg>
#include <cstdio>
static void diagGuard(const char* file,int line,const char* format,...){
 char text[400];va_list args;va_start(args,format);std::vsnprintf(text,sizeof(text),format,args);va_end(args);
 if(!diagPlacement())(OSPanic)(file,line,"%s",text);
 static unsigned short seen[4096];const unsigned slot=static_cast<unsigned>(line)%4096u;
 if(seen[slot]<3){++seen[slot];OSReport("[diag-guard] line=%d %s\n",line,text);}
}
#define OSPanic diagGuard
void SceneDataInitializer::startStageFileLoad() {
    mFileLoader = new StageFileLoader(MR::getCurrentStageName());
    mFileLoader->startLoadingStageFile();

    if (!NativeOriginalStageComposition::requested() && !MR::isStageDisablePauseMenu()) {
        MR::mountAsyncArchive("/LayoutData/PauseMenu.arc", MR::getAproposHeapForSceneArchive(0.03f));
    }
}

void SceneDataInitializer::startStageFileLoadAfterScenarioSelected() {
    if (NativeOriginalStageComposition::requested())
        OSPanic(__FILE__,__LINE__,"composition does not admit donor LuigiLetter/menu loading; caller uses source SDI initAfterScenarioSelected directly");
    NameObjArchiveListCollector collector;

    LuigiLetter::makeArchiveListForMenu(&collector, JMapInfoIter());

    for (int i = 0; i < collector.getArchiveNum(); i++) {
        MR::mountAsyncArchiveByObjectOrLayoutName(collector.getArchive(i), nullptr);
    }
}

void SceneDataInitializer::waitDoneStageFileLoad() {
    mFileLoader->waitLoadedStageFile();
    mDataHolder = static_cast< StageDataHolder* >(MR::createSceneObj(SceneObj_StageDataHolder));
}

void SceneDataInitializer::startActorFileLoadCommon() {
    mDataHolder->requestFileLoadCommon();
}

void SceneDataInitializer::startActorFileLoadScenario() {
    mDataHolder->requestFileLoadScenario();
}

void SceneDataInitializer::startActorPlacement() {
    if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requirePlacement();
    mDataHolder->initPlacement();
}

void SceneDataInitializer::initAfterScenarioSelected() {
    mDataHolder->initAfterScenarioSelected();
}

SceneDataInitializer::~SceneDataInitializer() {
}

bool gV1SceneOrdinaire=false;
namespace NativeOriginalStageComposition {
namespace {
enum class FollowParentState {Empty, Initializing, Ready, Retired};
struct FollowChildRecord {
 StarPiece* actor=nullptr;SourceFollowPolicy::Child policy;
 const ModelManager* model=nullptr;const Spine* spine=nullptr;const ResourceHolder* resource=nullptr;
};
struct FollowParentRecord {
 const StarPieceFollowGroup* actor=nullptr;const StageDataHolder* owner=nullptr;JMapInfoIter row;
 EarthenPipeSceneBinding binding;FollowParentState state=FollowParentState::Empty;
 StarPiece** pieces=nullptr;FollowChildRecord children[6];
};
void followAllTailComplete();
enum class AirRecordState { Empty, Initializing, Ready };
struct AirRecord {
 const LiveActor* actor=nullptr; JMapInfoIter row; const StageDataHolder* owner=nullptr;
 EarthenPipeSceneBinding binding; AirRecordState state=AirRecordState::Empty;
};
enum class AsteroidRecordState {Empty,Initializing,Ready,Retired};
struct AsteroidRecord {
 AsteroidRecordState state=AsteroidRecordState::Empty;
 const MapObjActor* actor=nullptr;const StageDataHolder* owner=nullptr;JMapInfoIter row;
 EarthenPipeSceneBinding binding;
 const LodCtrl* lod=nullptr;const ModelObj* low=nullptr;const ModelManager* highModel=nullptr;const ModelManager* lowModel=nullptr;
 const ResourceHolder* highResource=nullptr;const ResourceHolder* lowResource=nullptr;
 SourceAsteroidBCameraParameters* camera=nullptr;SourceAsteroidBPadParameters* pad=nullptr;JKRHeap* paramsHeap=nullptr;
 const AudAnmSoundObject* audio=nullptr;const JKRMemArchive* actionArchive=nullptr;const void* actionBytes=nullptr;
 bool allocatingParameters=false;
};

using ScenarioTakoboRecordState=SourceScenarioTakoboPolicy::State;
struct ScenarioTakoboRecord {
 ScenarioTakoboRecordState state=ScenarioTakoboRecordState::Empty;
 const StageDataHolder* sceneRoot=nullptr;
 const StageDataHolder* owner=nullptr;JMapInfoIter row;EarthenPipeSceneBinding binding;
 ScenarioTakoboFields source;
 Takobo* actor=nullptr;NativeOriginalTakobo::Profile* profile=nullptr;
 NativeKuriboPickups::Producer* producer=nullptr;
 SourceScenarioTakoboCreationFunc actualCreator=nullptr;
 const void* originThread=nullptr;bool factoryPublished=false;
 SceneDataInitializer* pendingInitializer=nullptr;unsigned long long pendingGeneration=0;
 bool tokenBound=false;unsigned ownCredit=0;int slot=-1,placementId=-1;
 LiveActor* ink[2]={nullptr,nullptr};
 const ModelManager* model=nullptr;const Spine* spine=nullptr;
 const ResourceHolder* mainResource=nullptr;const ResourceHolder* inkResource=nullptr;
 const ModelManager* inkModel[2]={nullptr,nullptr};const Spine* inkSpine[2]={nullptr,nullptr};
 bool bindingProducer=false;
};
void cancelScenarioTakoboReservation();
void invalidateScenarioTakoboRecord();
void requireScenarioTakoboSeal();
void requireScenarioTakoboBoundEffects();

struct Context {
    SceneDataInitializer* initializer=nullptr;
    unsigned long long generation=0;
    Status state=Status::Inactive;
    Failure failure{};
    bool hasFailure=false;
    const PlacementInfoOrdered* queues[5]{};
    unsigned queueCount=0;
    unsigned spinAreas=0;
    unsigned scenarioSpinAreas=0;
    unsigned deathAreas=0;
    DeathAreaRecord deathAreaRecord{};
    unsigned dreamerDeadCountAreas=0;
    unsigned nonSleepAreas=0;
    unsigned depthAreas=0;
    DepthOfFieldAreaRecord depthAreaRecord{};
    SourceDofRendererRecord dofRenderer{};
    unsigned spinSwitchAreas=0;
    SourceSwingActionWatcher* swingWatcher=nullptr;
    bool creatingSwingWatcher=false;
    unsigned switchAreas=0;
    unsigned scenarioSwitchAreas=0,scenarioSwitchMask=0;
    unsigned messageAreas=0;
    unsigned scenarioMessageAreas=0,scenarioMessageMask=0;
    MessagePriorityRecord messagePriorityRecords[16]{};
    unsigned messagePriorityCount=0;
    unsigned viewGroupAreas=0;
    unsigned scenarioViewGroupAreas=0,scenarioViewGroupMask=0;
    unsigned forbidSupportAreas=0;
    unsigned cameraAreas=0;
    unsigned scenarioCameraAreas=0,scenarioCameraMask=0;
    unsigned skyActors=0;
    unsigned spinDrivers=0;
    unsigned scenarioSpinDrivers=0,scenarioSpinDriverMask=0;
    unsigned switchSynchronizers=0;
    unsigned timerSwitchActors=0;
    unsigned timerSwitchTupleMask=0;
    unsigned ufoPassThroughActors=0;
    unsigned yoshiFruitActors=0,yoshiFruitTupleMask=0;
    unsigned kickStoneActors=0,kickStoneTupleMask=0;
    unsigned earthenPipeActors=0;
    unsigned earthenPipeTupleMask=0;
    unsigned supportFlushPointActors=0;
    unsigned supportFlushPointTupleMask=0;
    unsigned cutBushGroupActors=0;
    unsigned plantGroupActors=0;
    unsigned plantGroupTupleMask=0;
    unsigned takoboActors=0;
    std::size_t scenarioTakoboActors=0;
    bool scenarioTakoboDataOnly=false;
    std::size_t scenarioTakoboStagedCount=0,scenarioTakoboBoundCount=0;
    // Host-owned metadata only. Growth exclusively in unbound data-only preflight;
    // actor/Profile/Producer/Ink allocations keep their real engine allocators.
    std::vector<ScenarioTakoboRecord> scenarioTakobo;
    unsigned kuriboActors=0;
    unsigned kuriboTupleMask=0;
    unsigned placedCoinActors=0;
    unsigned placedCoinTupleMask=0;
    SourceCoinFollowPass* coinFollow=nullptr;
    NativeSceneMessages::SceneToken pipeMessages;
    SupportPlayOwner* supportPlay=nullptr;
    NativeSceneMessages::SceneToken supportMessages;
    FollowParentRecord followParents[2];
    int pendingFollowParent=-1;unsigned pendingFollowChild=~0u;
    StarPiece* followTouch=nullptr;int followTouchParent=-1,followTouchChild=-1;
    std::uint64_t followTouchActivation=0;const ScenePlayingResult* followTouchResult=nullptr;
    unsigned sourceFollowGroups=0,sourceFollowGroupMask=0;
    unsigned sourceAsteroidBs=0,sourceAsteroidBMask=0;
    AsteroidRecord sourceAsteroid[4];
    unsigned sourceAirCount=0,sourceAirMask=0;
    AirRecord sourceAir[2];
    NativeCompositionThreadPolicy::OwnerThread ownerThread;
    NativeCompositionThreadPolicy::State threadState;
    const Scene* threadScene=nullptr;
    const GameSystemSceneController* threadController=nullptr;
    EarthenPipeSceneBinding sealedBinding;
};
Context context;

NativeScenarioTakoboTokenPolicy::Facts scenarioTakoboTokenFacts(const ScenarioTakoboRecord& r){
 NativeScenarioTakoboTokenPolicy::Facts f;
 f.pendingDescriptor=r.pendingInitializer&&r.pendingGeneration&&r.owner&&r.row.mInfo&&
  SourceScenarioTakoboPolicy::live(r.state);
 f.dataOnlyComplete=context.scenarioTakoboDataOnly;f.ownCredit=r.ownCredit;
 f.tokenBound=r.tokenBound;f.storedTokenOwnerPresent=r.binding.messages.owner!=nullptr;
 f.storedTokenEpoch=r.binding.messages.epoch;f.actor=r.actor!=nullptr;f.profile=r.profile!=nullptr;
 f.producer=r.producer!=nullptr;f.factoryPublished=r.factoryPublished;f.bindingProducer=r.bindingProducer;
 f.retired=r.state==ScenarioTakoboRecordState::Retired;return f;
}
bool scenarioOtherDataCountsComplete(){
 return !(context.sourceAsteroidBs!=4||context.sourceAsteroidBMask!=15u||context.sourceFollowGroups!=2||context.sourceFollowGroupMask!=3u||context.sourceAirCount!=2||context.sourceAirMask!=3u||context.spinDrivers!=6||context.scenarioSpinDrivers!=4||context.scenarioSpinDriverMask!=15u||context.dreamerDeadCountAreas!=1||context.nonSleepAreas!=1||context.depthAreas!=1||context.deathAreas!=1||context.scenarioSpinAreas!=1||context.spinAreas!=2||
       context.scenarioSwitchAreas!=6||context.scenarioSwitchMask!=0x3fu||context.switchAreas!=50||
       context.scenarioMessageAreas!=2||context.scenarioMessageMask!=3u||context.messageAreas!=9||
       context.scenarioCameraAreas!=13||context.scenarioCameraMask!=0x1fffu);
}
bool exact(const char* key,const char* expected){const char* v=std::getenv(key);return v&&std::strcmp(v,expected)==0;}
void refuse(Failure failure){
    if(context.state==Status::Refused)return;
    cancelScenarioTakoboReservation(); // Only an unclaimed reservation/its own credit; retained Common untouched.
    failure.generation=context.generation;failure.initializer=context.initializer;
    context.failure=failure;context.hasFailure=true;context.state=Status::Refused;
    OSReport("[native-stage-composition-refused] generation=%llu initializer=%p reason=%u queue=%u owner=%p zone=%d zoneName=%s table=%p tableName=%s row=%d l_id=%d name=%s shape=%d group=%d groups=%d occurrences=%d creator=%p beforeSort=1 beforeArchiveCallbacks=1 beforeActorCreation=1\n",
        failure.generation,failure.initializer,unsigned(failure.reason),unsigned(failure.queue),failure.owner,failure.zone,
        failure.zoneName?failure.zoneName:"(none)",failure.table,failure.tableName?failure.tableName:"(none)",failure.row,failure.placementId,
        failure.objectName?failure.objectName:"(none)",failure.shapeId,failure.group,failure.groups,failure.occurrences,failure.creator);
}
bool genericVolumeQueueSupported(Queue phase){
    return phase==Queue::CommonHigh||phase==Queue::ScenarioHigh;
}
bool claimScenarioViewGroupTuple(unsigned& count,unsigned& mask,int ordinal){
    if(ordinal<0||ordinal>=9||count>=9)return false;
    const unsigned bit=1u<<static_cast<unsigned>(ordinal);
    if(mask&bit)return false;
    ++count;mask|=bit;return true;
}
bool claimScenarioCameraTuple(unsigned& count,unsigned& mask,int ordinal){
    if(ordinal<0||ordinal>=13||count>=13)return false;
    const unsigned bit=1u<<static_cast<unsigned>(ordinal);
    if(mask&bit)return false;
    ++count;mask|=bit;return true;
}
const StageDataHolder* ownerFor(const StageDataHolder& holder,const JMapInfo* info){
    for(const JMapInfo* p=holder._EC.begin();p!=holder._EC.end();++p)if(p==info)return &holder;
    for(const JMapInfo* p=holder._F4.begin();p!=holder._F4.end();++p)if(p==info)return &holder;
    for(s32 i=0;i<holder.mStageDataHolderCount;++i){if(!holder.mStageDataArray[i])return nullptr;
        if(const auto* found=ownerFor(*holder.mStageDataArray[i],info))return found;}
    return nullptr;
}
bool childMetadataConsumed(const StageDataHolder& owner,const char* name){
    for(s32 i=0;i<owner.mStageDataHolderCount;++i){const auto* child=owner.mStageDataArray[i];
        if(child&&child->mZoneID>0&&child->_A8&&name&&std::strcmp(child->_A8,name)==0)return true;}
    return false;
}

bool messageAreaProvenance(const StageDataHolder& owner,const JMapInfoIter& row,bool scenario,const char* member) {
    if(!row.isValid()||!owner._A8||!owner.mArchive||!owner._E0||!member)return false;
    bool actual=false;
    if(scenario)for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    else for(s32 i=0;i<owner._EC.size();++i)actual|=&owner._EC[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(member);
    return actual&&data&&row.mInfo->mData==data;
}
int commonMessageProfile(const StageDataHolder& owner,const JMapInfoIter& row) {
    struct Profile{int zone,row,rows,id,selector;const char* zoneName;unsigned trs[9];};
    static const Profile profiles[]={
        {0,2,11,23,30,"IslandFleetGalaxy",{0xc683d296u,0xc5d54162u,0xc730f7ceu,0x428208ebu,0x42637db7u,0xc2f83d52u,0x3f800000u,0x3f800000u,0x3f800000u}},
        {0,7,11,34,1,"IslandFleetGalaxy",{0xc6ca1c00u,0xc59dd000u,0xc69ee800u,0x00000000u,0x00000000u,0x00000000u,0x40000000u,0x40000000u,0x40000000u}},
        {4,4,9,11,0,"DrumActionPlanetZone",{0x44b8cfd1u,0x4418e505u,0xc5b2c4bbu,0x409a827bu,0x42b00002u,0xc27bfdb6u,0x402851ecu,0x3fd7d7edu,0x3fc3d70au}},
        {4,5,9,12,20,"DrumActionPlanetZone",{0x44a8c000u,0x447a0000u,0xc6347800u,0x00000000u,0x00000000u,0xc21c90dau,0x40800000u,0x40400000u,0x40800000u}},
        {4,6,9,16,10,"DrumActionPlanetZone",{0x446d8000u,0x44a8c000u,0xc5ebf000u,0x00000000u,0x00000000u,0xc21c90dau,0x40a00000u,0x40400000u,0x40800000u}},
        {4,7,9,17,10,"DrumActionPlanetZone",{0x44d48000u,0x458fc000u,0xc6354000u,0x00000000u,0x00000000u,0xc1700000u,0x3f800000u,0x40400000u,0x40000000u}},
        {6,38,40,53,6,"HoleSphere3Zone",{0x446b0000u,0x43b40000u,0xc2b40000u,0x3c7e9faeu,0x3827c5acu,0xbe9761aau,0x3ecccccdu,0x3ecccccdu,0x3f19999au}}
    };
    if(!messageAreaProvenance(owner,row,false,"/jmp/placement/common/areaobjinfo")||
       row.mInfo->getNumFields()!=32)return -1;
    MessageAreaFields fields;
    if(inspectMessageArea(row,fields)!=MessageAreaStatus::Qualified||fields.priority!=-1||
       fields.rawForm!=0||fields.nativeForm!=1)return -1;
    static const char* names[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
    for(unsigned i=0;i<7;++i){const auto& p=profiles[i];
        if(owner.mZoneID!=p.zone||!owner._A8||std::strcmp(owner._A8,p.zoneName)||
           row.mIndex!=p.row||row.mInfo->getNumEntries()!=p.rows||fields.args[0]!=p.selector)continue;
        int id=-1;if(!row.getValue<s32>("l_id",&id)||id!=p.id)continue;
        bool same=true;
        for(unsigned n=0;n<9;++n){f32 value=0;unsigned bits=0;
            if(!row.getValue<f32>(names[n],&value)){same=false;break;}
            std::memcpy(&bits,&value,sizeof(bits));if(bits!=p.trs[n]){same=false;break;}
        }
        if(same)return static_cast<int>(i);
    }
    return -1;
}
bool sourceAirProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const SourceAirFields& f) {
 if(f.tupleIndex>=2||!row.isValid()||!row.mInfo||!owner.mArchive||!owner._A8||
    !f.expectedZoneName||!f.expectedMember||std::strcmp(f.expectedMember,"/jmp/placement/layera/objinfo")||
    owner.mZoneID!=f.expectedZone||std::strcmp(owner._A8,f.expectedZoneName)||
    owner._E0!=(f.tupleIndex==0)||row.mIndex!=f.row)return false;
 bool retained=false;for(s32 i=0;i<owner._F4.size();++i)retained|=&owner._F4[i]==row.mInfo;
 const void* data=owner.mArchive->getResource(f.expectedMember);
 return retained&&data&&row.mInfo->mData==data;
}
bool sourceAsteroidBProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const AsteroidBFields& f){
 if(f.tupleIndex<0||f.tupleIndex>=4||!row.isValid()||!row.mInfo||!owner.mArchive||!owner._A8||!owner._E0||
    owner.mZoneID!=0||f.expectedZone!=0||!f.expectedZoneName||std::strcmp(owner._A8,"IslandFleetGalaxy")||
    std::strcmp(f.expectedZoneName,owner._A8)||!f.expectedMember||
    std::strcmp(f.expectedMember,"/jmp/placement/layera/objinfo")||row.mIndex!=f.row)return false;
 bool retained=false;for(s32 i=0;i<owner._F4.size();++i)retained|=&owner._F4[i]==row.mInfo;
 const void* data=owner.mArchive->getResource(f.expectedMember);
 return retained&&data&&row.mInfo->mData==data;
}
bool sourceFollowGroupProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const StarPieceFollowGroupFields& f){
 if(f.tupleIndex>=2||!row.isValid()||!row.mInfo||!owner.mArchive||!owner._A8||!owner._E0||
    owner.mZoneID!=0||f.expectedZone!=0||!f.expectedZoneName||std::strcmp(owner._A8,"IslandFleetGalaxy")||
    std::strcmp(f.expectedZoneName,owner._A8)||!f.expectedMember||
    std::strcmp(f.expectedMember,"/jmp/placement/layera/objinfo")||row.mIndex!=f.row)return false;
 bool retained=false;for(s32 i=0;i<owner._F4.size();++i)retained|=&owner._F4[i]==row.mInfo;
 const void* data=owner.mArchive->getResource(f.expectedMember);
 return retained&&data&&row.mInfo->mData==data;
}
bool sourceSameBinding(const EarthenPipeSceneBinding& a,const EarthenPipeSceneBinding& b){
 return a.initializer==b.initializer&&a.generation==b.generation&&
  a.messages.owner==b.messages.owner&&a.messages.epoch==b.messages.epoch;
}
void sourceThreadNeed(bool value,const char* why){
 if(!value)OSPanic(__FILE__,__LINE__,"composition thread/Air authority: %s",why);
}
bool scenarioSpinDriverProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioSpinDriverProfile& profile){
    if(profile.tupleIndex<0||profile.tupleIndex>=4||!row.isValid()||!row.mInfo||
       owner.mZoneID!=0||!owner._E0||!owner._A8||!profile.zoneName||
       std::strcmp(owner._A8,"IslandFleetGalaxy")||std::strcmp(profile.zoneName,owner._A8)||
       !profile.member||std::strcmp(profile.member,"/jmp/placement/layera/objinfo")||
       profile.row!=row.mIndex||!owner.mArchive)return false;
    bool actual=false;for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(profile.member);
    return actual&&data&&row.mInfo->mData==data;
}
bool scenarioMessageProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioMessageAreaProfile& profile){
    return profile.tupleIndex<2&&owner.mZoneID==profile.expectedZone&&owner._A8&&profile.expectedZoneName&&
        !std::strcmp(owner._A8,profile.expectedZoneName)&&
        messageAreaProvenance(owner,row,true,profile.expectedMember);
}
bool claimScenarioMessage(unsigned& count,unsigned& mask,int ordinal){
    if(ordinal<0||ordinal>=2||count>=2)return false;
    const unsigned bit=1u<<static_cast<unsigned>(ordinal);if(mask&bit)return false;
    ++count;mask|=bit;return true;
}

bool scenarioSwitchProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioSwitchAreaProfile& profile){
    if(profile.tupleIndex>=6||!row.isValid()||owner.mZoneID!=profile.expectedZone||
       !owner._A8||!profile.expectedZoneName||std::strcmp(owner._A8,profile.expectedZoneName)||
       bool(owner._E0)!=profile.expectedOwnerLoadsCommon||!owner.mArchive||!profile.expectedMember)return false;
    bool actual=false;
    for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(profile.expectedMember);
    return actual&&data&&row.mInfo->mData==data;
}
bool commonSwitchProvenance(const StageDataHolder& owner,const JMapInfoIter& row){
    if(!row.isValid()||!owner._E0||!owner.mArchive||
       (owner.mZoneID!=0&&owner.mZoneID!=2&&owner.mZoneID!=4&&owner.mZoneID!=6))return false;
    bool actual=false;
    for(s32 i=0;i<owner._EC.size();++i)actual|=&owner._EC[i]==row.mInfo;
    const void* data=owner.mArchive->getResource("/jmp/placement/common/areaobjinfo");
    return actual&&data&&row.mInfo->mData==data;
}
bool claimScenarioSwitch(unsigned& count,unsigned& mask,int ordinal){
    if(ordinal<0||ordinal>=6||count>=6)return false;
    const unsigned bit=1u<<static_cast<unsigned>(ordinal);if(mask&bit)return false;
    ++count;mask|=bit;return true;
}

bool scenarioSpinGuidanceProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioSpinGuidanceAreaProfile& profile){
    if(profile.tupleIndex!=0||!row.isValid()||owner.mZoneID!=profile.expectedZone||
       !owner._A8||!profile.expectedZoneName||std::strcmp(owner._A8,profile.expectedZoneName)||
       bool(owner._E0)!=profile.expectedOwnerLoadsCommon||!owner.mArchive||!profile.expectedMember)return false;
    bool actual=false;
    for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(profile.expectedMember);
    return actual&&data&&row.mInfo->mData==data;
}
bool commonSpinGuidanceProvenance(const StageDataHolder& owner,const JMapInfoIter& row){
    if(!row.isValid()||!owner._E0||!owner.mArchive||owner.mZoneID!=0||
       !owner._A8||std::strcmp(owner._A8,"IslandFleetGalaxy")||row.mIndex!=0||
       row.mInfo->getNumFields()!=32||row.mInfo->getNumEntries()!=11)return false;
    bool actual=false;
    for(s32 i=0;i<owner._EC.size();++i)actual|=&owner._EC[i]==row.mInfo;
    const void* data=owner.mArchive->getResource("/jmp/placement/common/areaobjinfo");
    if(!actual||!data||row.mInfo->mData!=data)return false;
    struct Value{const char* name;int expected;};
    static const Value values[]={{"l_id",20}, {"Obj_arg0",-1}, {"Obj_arg1",-1}, {"Obj_arg2",-1}, {"Obj_arg3",-1}, {"Obj_arg4",-1}, {"Obj_arg5",-1}, {"Obj_arg6",-1}, {"Obj_arg7",-1}, {"SW_APPEAR",41}, {"SW_A",-1}, {"SW_B",-1}, {"CommonPath_ID",-1}, {"ClippingGroupId",-1}, {"GroupId",-1}, {"DemoGroupId",-1}, {"MapParts_ID",-1}, {"AreaShapeNo",0}, {"Priority",-1}, {"FollowId",-1}, {"SW_AWAKE",-1}};
    for(const auto& value:values){int actualValue=0;
        if(!row.getValue<s32>(value.name,&actualValue)||actualValue!=value.expected)return false;
    }
    static const char* names[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
    static const unsigned expected[]={0x459c689au, 0xc5bf5f46u, 0xc6b2b4acu, 0xc1f234d8u, 0xc2221b37u, 0x422f96c6u, 0x3e19999au, 0x3e19999au, 0x3e19999au};
    for(unsigned i=0;i<9;++i){f32 value=0;unsigned bits=0;
        if(!row.getValue<f32>(names[i],&value))return false;
        std::memcpy(&bits,&value,sizeof(bits));if(bits!=expected[i])return false;
    }
    return row.mInfo->searchItemInfo("SW_DEAD")<0&&row.mInfo->searchItemInfo("SW_PARAM")<0;
}

bool deathAreaProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioDeathAreaProfile& profile){
    if(profile.tupleIndex!=0||!row.isValid()||owner.mZoneID!=profile.expectedZone||
       !owner._A8||!profile.expectedZoneName||std::strcmp(owner._A8,profile.expectedZoneName)||
       bool(owner._E0)!=profile.expectedOwnerLoadsCommon||!owner.mArchive||!profile.expectedMember)return false;
    bool actual=false;
    for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(profile.expectedMember);
    return actual&&data&&row.mInfo->mData==data;
}
AreaObjMgr* actualDeathManager(){
    return MR::isExistSceneObj(SceneObj_AreaObjContainer)?MR::getAreaObjContainer()->getManager("DeathArea"):nullptr;
}
bool deathManagerFresh(){
    const auto* manager=actualDeathManager();
    return MR::isExistSceneObj(SceneObj_StageSwitchContainer)&&manager&&manager->mName&&
        !std::strcmp(manager->mName,"DeathArea")&&manager->_18==64&&
        manager->mArray.capacity()==0&&manager->getNumAreaObj()==0;
}
bool deathCoreQualified(const AreaObj& area){
    if(!area.mName||std::strcmp(area.mName,"DeathArea")||area.mFormType!=1||!area.mForm||!area.mSwitchCtrl||
       area.mObjArg0!=-1||area.mObjArg1!=-1||area.mObjArg2!=-1||area.mObjArg3!=-1||
       area.mObjArg4!=-1||area.mObjArg5!=-1||area.mObjArg6!=-1||area.mObjArg7!=-1)return false;
    return !area.mSwitchCtrl->isValidSwitchA()&&!area.mSwitchCtrl->isValidSwitchB()&&
        !area.mSwitchCtrl->isValidSwitchAppear()&&!area.mSwitchCtrl->isValidSwitchDead();
}

bool dreamerDeadCountAreaProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioDreamerDeadCountAreaProfile& profile){
    if(profile.tupleIndex!=0||!row.isValid()||owner.mZoneID!=profile.expectedZone||
       !owner._A8||!profile.expectedZoneName||std::strcmp(owner._A8,profile.expectedZoneName)||
       bool(owner._E0)!=profile.expectedOwnerLoadsCommon||!owner.mArchive||!profile.expectedMember)return false;
    bool actual=false;
    for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(profile.expectedMember);
    return actual&&data&&row.mInfo->mData==data;
}

bool nonSleepAreaProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioNonSleepAreaProfile& profile){
    if(profile.tupleIndex!=0||!row.isValid()||owner.mZoneID!=profile.expectedZone||
       !owner._A8||!profile.expectedZoneName||std::strcmp(owner._A8,profile.expectedZoneName)||
       bool(owner._E0)!=profile.expectedOwnerLoadsCommon||!owner.mArchive||!profile.expectedMember)return false;
    bool actual=false;
    for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(profile.expectedMember);
    return actual&&data&&row.mInfo->mData==data;
}

bool depthAreaProvenance(const StageDataHolder& owner,const JMapInfoIter& row,const ScenarioDepthOfFieldAreaProfile& profile){
    if(profile.tupleIndex!=0||!row.isValid()||owner.mZoneID!=profile.expectedZone||
       !owner._A8||!profile.expectedZoneName||std::strcmp(owner._A8,profile.expectedZoneName)||
       bool(owner._E0)!=profile.expectedOwnerLoadsCommon||!owner.mArchive||!profile.expectedMember)return false;
    bool actual=false;
    for(s32 i=0;i<owner._F4.size();++i)actual|=&owner._F4[i]==row.mInfo;
    const void* data=owner.mArchive->getResource(profile.expectedMember);
    return actual&&data&&row.mInfo->mData==data;
}
AreaObjMgr* actualDepthManager(){
    return MR::isExistSceneObj(SceneObj_AreaObjContainer)?MR::getAreaObjContainer()->getManager("ImageEffectArea"):nullptr;
}
bool depthManagerFresh(){
    const auto* manager=actualDepthManager();
    return MR::isExistSceneObj(SceneObj_StageSwitchContainer)&&manager&&manager->mName&&
        !std::strcmp(manager->mName,"ImageEffectArea")&&manager->_18==32&&
        manager->mArray.capacity()==0&&manager->getNumAreaObj()==0;
}
bool depthCoreQualified(const AreaObj& area){
    if(!area.mName||std::strcmp(area.mName,"DepthOfFieldArea")||area.mFormType!=2||!area.mForm||!area.mSwitchCtrl||
       area.mObjArg0!=1||area.mObjArg1!=-1||area.mObjArg2!=-1||area.mObjArg3!=-1||
       area.mObjArg4!=-1||area.mObjArg5!=-1||area.mObjArg6!=-1||area.mObjArg7!=-1)return false;
    const auto& depth=static_cast<const DepthOfFieldArea&>(area); // Only exact typed creator/registered identity reaches this helper.
    if(depth.mEffectType!=ImageEffectArea::IMAGE_EFFECT_TYPE_DOF||!depth.mIsPlayerSync)return false;
    return !area.mSwitchCtrl->isValidSwitchA()&&!area.mSwitchCtrl->isValidSwitchB()&&
        !area.mSwitchCtrl->isValidSwitchAppear()&&!area.mSwitchCtrl->isValidSwitchDead();
}

void requireDofAreaAuthority(const AreaObj* area,DepthOfFieldAreaStage stage) {
    const auto& record=context.depthAreaRecord;
    if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()||context.state!=Status::ScenarioAdmitted||
       context.depthAreas!=1||!depthRecordMatches(record,area,stage)||!earthenPipeSceneCurrent(record.scene))
        OSPanic(__FILE__,__LINE__,"DOF renderer lacks actual area stage/identity/thread/generation/message authority");
}
ImageEffectResource* actualDofResource() {
    if(!MR::isExistSceneObj(SceneObj_ImageEffectSystemHolder))
        OSPanic(__FILE__,__LINE__,"DOF renderer requires the actual published ImageEffectSystemHolder");
    auto* holder=MR::getImageEffectSystemHolder();
    if(!holder||!holder->mResource)
        OSPanic(__FILE__,__LINE__,"DOF renderer lacks the actual holder-owned native resource");
    return holder->mResource;
}
void requireDofRendererWitness(const AreaObj* area,SourceDofRendererStage stage) {
    const auto& r=context.dofRenderer; // Context POD only; area authority must already be fenced by the caller.
    if(!sourceDofRendererComplete(r,area,stage))
        OSPanic(__FILE__,__LINE__,"DOF renderer attachment is partial, foreign, or has an unsupported gradient profile");
    if(!MR::isExistSceneObj(SceneObj_DepthOfFieldBlur)||
       MR::getSceneObj<DepthOfFieldBlur>(SceneObj_DepthOfFieldBlur)!=r.blur)
        OSPanic(__FILE__,__LINE__,"DOF renderer slot differs from the actual completed native constructor this");
    if(actualDofResource()!=r.resource)
        OSPanic(__FILE__,__LINE__,"DOF renderer resource differs from the actual current scene holder");
    // Only after pointer/stage/scene and real slot/owner witnesses may Resource/table memory be borrowed.
    if(!r.resource->_0||!r.resource->_4||!r.resource->_C||!r.resource->_10)
        OSPanic(__FILE__,__LINE__,"DOF renderer requires the actual completed native color textures");
    for(unsigned i=0;i<r.gradientCount;++i)if(!r.gradients[i])
        OSPanic(__FILE__,__LINE__,"DOF renderer requires all actual archive-backed gradient textures");
}

bool admittedGravity(const char* name,CreatorFuncPtr creator,const JMapInfoIter& iter){
    // Only whole creators already used/qualified in this exact original scene; no generic factory equivalence.
    s32 follow=-1;iter.getValue<s32>("FollowId",&follow);if(follow!=-1)return false;
    struct Entry{const char* name;CreatorFuncPtr creator;};
    const Entry entries[]={{"GlobalPlaneGravityInBox",MR::createGlobalPlaneInBoxGravityObj},
        {"GlobalDiskGravity",MR::createGlobalDiskGravityObj},{"GlobalSegmentGravity",MR::createGlobalSegmentGravityObj},
        {"GlobalDiskTorusGravity",MR::createGlobalDiskTorusGravityObj},{"GlobalPointGravity",MR::createGlobalPointGravityObj}};
    for(const auto& e:entries)if(std::strcmp(e.name,name)==0)return creator==e.creator;
    return false;
}

void scenarioTakoboNeed(bool value,const char* why){
 if(!value){OSPanic(__FILE__,__LINE__,"source Scenario Takobo: %s",why);if(!diagPlacement())std::abort();}
}
bool scenarioTakoboLimits(const NativeScenarioTakoboLedger::Limits& p){
 return p.contextBytes&&p.contextAlign&&p.producerBytes&&p.producerAlign&&
  p.producerPointerBytes==sizeof(NativeKuriboPickups::Producer*)&&p.dynamicProducerStorage&&
  p.retainedLegacyProducers==24&&p.retainedNonPlantProducers==5&&p.retainedPlantProducers==9&&
  p.retainedSupportFlushProducers==10&&p.retainedYoshiPerRole==3&&p.retainedKickProducers==1&&
  p.coinMaximumPerInstance==1&&p.starMaximumPerInstance==3&&p.nativeCoinMembers==32&&p.nativeStarMembers==70;
}
bool scenarioTakoboProvenance(const StageDataHolder& root,const StageDataHolder& owner,
 const JMapInfoIter& row,const ScenarioTakoboFields* source=nullptr){
 if(!context.initializer||context.initializer->mDataHolder!=&root||root.mZoneID!=0||!root._E0||
    !root._A8||std::strcmp(root._A8,"IslandFleetGalaxy")||!root.mArchive||!row.mInfo||
    ownerFor(root,row.mInfo)!=&owner||!owner.mArchive||!owner._A8)return false;
 bool retained=false;for(s32 i=0;i<owner._F4.size();++i)retained|=&owner._F4[i]==row.mInfo;
 if(!retained)return false; // Owned table pointer before reading its data.
 const char* actualMember=nullptr;
 const char* members[]={"/jmp/placement/layera/objinfo","/jmp/placement/layerh/objinfo"};
 for(const char* member:members){
  const void* data=owner.mArchive->getResource(member);
  if(data&&data==row.mInfo->mData){if(actualMember)return false;actualMember=member;}
 }
 if(!actualMember||owner.mArchive->getResSize(row.mInfo->mData)<16||!row.isValid()||
    !MR::isEqualStringCase(row.mInfo->getName(),"ObjInfo"))return false;
 if(!source)return true;
 return source->variant!=TakoboFamilyVariant::Unknown&&source->expectedZone==owner.mZoneID&&
  source->expectedZoneName&&!std::strcmp(source->expectedZoneName,owner._A8)&&
  source->expectedMember&&!std::strcmp(source->expectedMember,actualMember)&&
  source->expectedLoadCommon==bool(owner._E0);
}
// Contract 35e9/capacity A: slot selection follows exact provider data qualification.
int scenarioTakoboSlot(const StageDataHolder* owner,const JMapInfo* table,int row,int placementId){
 int found=-1;
 for(std::size_t i=0;i<context.scenarioTakobo.size();++i){const auto& r=context.scenarioTakobo[i];
  if(r.owner==owner&&r.row.mInfo==table&&r.row.mIndex==row&&r.placementId==placementId){
   scenarioTakoboNeed(found<0,"ambiguous complete source placement key");found=static_cast<int>(i);
  }
 }return found;
}
int scenarioTakoboActorIndex(const Takobo* actor){
 int found=-1;if(!actor)return found;
 for(std::size_t i=0;i<context.scenarioTakobo.size();++i)if(context.scenarioTakobo[i].actor==actor){
  scenarioTakoboNeed(found<0,"ambiguous actor POD identity");found=static_cast<int>(i);
 }return found;
}
int scenarioTakoboProfileIndex(const NativeOriginalTakobo::Profile* profile){
 int found=-1;if(!profile)return found;
 for(std::size_t i=0;i<context.scenarioTakobo.size();++i)if(context.scenarioTakobo[i].profile==profile){
  scenarioTakoboNeed(found<0,"ambiguous Profile POD identity");found=static_cast<int>(i);
 }return found;
}
int scenarioTakoboRowIndex(const JMapInfoIter& row){
 int found=-1;
 for(std::size_t i=0;i<context.scenarioTakobo.size();++i){const auto& r=context.scenarioTakobo[i];
  if(r.state!=ScenarioTakoboRecordState::Empty&&r.row.mInfo==row.mInfo&&r.row.mIndex==row.mIndex){
   scenarioTakoboNeed(found<0,"ambiguous placement POD identity");found=static_cast<int>(i);
  }
 }return found;
}
bool scenarioTakoboPendingSet(bool complete){
 if(context.scenarioTakoboActors||context.scenarioTakoboBoundCount||
    context.scenarioTakoboStagedCount!=context.scenarioTakobo.size()||
    (complete&&context.scenarioTakobo.empty()))return false;
 for(std::size_t i=0;i<context.scenarioTakobo.size();++i){const auto& r=context.scenarioTakobo[i];
  if(r.state!=ScenarioTakoboRecordState::Reserved||r.slot!=static_cast<int>(i)||
     r.sceneRoot==nullptr||!r.owner||!r.row.mInfo||!r.actualCreator||
     r.pendingInitializer!=context.initializer||r.pendingGeneration!=context.generation||!r.pendingGeneration||
     r.originThread!=context.threadState.origin||!r.originThread||r.binding.initializer||r.binding.generation||
     r.source.variant==TakoboFamilyVariant::Unknown||r.source.placementId!=r.placementId||
     !NativeScenarioTakoboTokenPolicy::cancelUntokened(scenarioTakoboTokenFacts(r),r.binding.messages))return false;
  for(std::size_t j=0;j<i;++j){const auto& other=context.scenarioTakobo[j];
   if(r.sceneRoot!=other.sceneRoot||
      (r.owner==other.owner&&r.row.mInfo==other.row.mInfo&&r.row.mIndex==other.row.mIndex))return false;
  }
 }
 return true;
}
void cancelScenarioTakoboReservation(){
 if(!context.scenarioTakoboBoundCount){
  if(context.scenarioTakobo.empty())return;
  bool previouslyBound=false;for(const auto& r:context.scenarioTakobo)previouslyBound|=r.tokenBound;
  if(previouslyBound){
   // Repeated whole-refusal after all unmaterialized bound credits were released.
   // These are matching tombstones, not untokened descriptors to clear/reuse.
   for(const auto& r:context.scenarioTakobo)scenarioTakoboNeed(
    r.state==ScenarioTakoboRecordState::Retired&&r.tokenBound&&!r.ownCredit&&!r.profile&&!r.producer&&
    !r.factoryPublished&&!r.bindingProducer&&r.pendingInitializer==context.initializer&&
    r.pendingGeneration==context.generation&&r.originThread==context.threadState.origin&&
    context.ownerThread==OSGetCurrentThread()&&r.binding.messages.owner&&r.binding.messages.epoch,
    "only matching cancelled bound tombstones are idempotent, no SDK/lease");
   return;
  }
  scenarioTakoboNeed(context.initializer&&context.generation&&context.ownerThread==OSGetCurrentThread()&&
   context.threadState.origin==context.ownerThread&&scenarioTakoboPendingSet(false),
   "validate entire actual pending transaction POD before cancellation, no SDK/token");
  context.scenarioTakobo.clear();context.scenarioTakoboStagedCount=0;context.scenarioTakoboDataOnly=false;return;
 }
 std::size_t releasing=0;
 for(const auto& r:context.scenarioTakobo)if(r.state==ScenarioTakoboRecordState::Reserved){
  scenarioTakoboNeed(r.slot>=0&&static_cast<std::size_t>(r.slot)<context.scenarioTakobo.size()&&
   &r==&context.scenarioTakobo[r.slot]&&r.tokenBound&&r.ownCredit==1&&!r.actor&&!r.profile&&!r.producer&&!r.bindingProducer&&
   r.pendingInitializer==context.initializer&&r.pendingGeneration==context.generation&&r.sceneRoot&&
   r.originThread==context.threadState.origin&&context.ownerThread==OSGetCurrentThread()&&
   r.binding.messages.owner&&r.binding.messages.epoch,"exact own bound unclaimed credit before retirement");
  ++releasing;
 }
 scenarioTakoboNeed(context.scenarioTakoboActors>=releasing&&context.scenarioTakoboBoundCount>=releasing,
  "no credit underflow before cancellation writes");
 for(auto& r:context.scenarioTakobo)if(r.state==ScenarioTakoboRecordState::Reserved){
  r.state=ScenarioTakoboRecordState::Retired;r.ownCredit=0;
 }
 context.scenarioTakoboActors-=releasing;context.scenarioTakoboBoundCount-=releasing;
}
bool preflightScenarioTakobo(StageDataHolder& root,const StageDataHolder& owner,const JMapInfoIter& row,CreatorFuncPtr creator,Failure& f){
 if(context.state!=Status::CommonAdmitted||!context.initializer||!context.generation||
    !context.ownerThread||context.ownerThread!=OSGetCurrentThread()||
    context.threadState.phase!=NativeCompositionThreadPolicy::Phase::Initializing){
  f.reason=Reason::OwnerMismatch;refuse(f);return false;
 }
 if(!sourceSupportInputPhaseValid()||!scenarioTakoboProvenance(root,owner,row)){
  f.reason=Reason::OwnerMismatch;refuse(f);return false;
 }
 const auto* binding=NameObjFactory::getName2CreateFunc("Takobo",nullptr);
 if(!creator||PlanetMapCreatorFunction::isRegisteredObj("Takobo")||!binding||!binding->mName||
    std::strcmp(binding->mName,"Takobo")||binding->mCreateFunc!=creator||!binding->mArchiveName||
    std::strcmp(binding->mArchiveName,"Takobo")){
  f.reason=Reason::UnknownCreator;refuse(f);return false;
 }
 ScenarioTakoboFields fields;const auto inspected=inspectScenarioTakobo(row,fields);
 OSReport("[native-stage-composition-scenario-takobo] generation=%llu queue=%u zone=%d row=%d l_id=%d status=%u failedField=%s beforeSort=1 beforeArchiveCallbacks=1 actorNotYetCreated=1\n",
  context.generation,unsigned(f.queue),f.zone,f.row,f.placementId,unsigned(inspected),fields.failedField?fields.failedField:"(none)");
 if(inspected!=ScenarioTakoboStatus::DataQualified){
  f.reason=inspected==ScenarioTakoboStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
 }
 if(!scenarioTakoboProvenance(root,owner,row,&fields)||fields.placementId!=f.placementId||
    !scenarioTakoboLimits(NativeScenarioTakoboLedger::limits())){
  f.reason=Reason::MissingG2Binding;refuse(f);return false;
 }
 const auto life=NativeMarioFixture::observeLifecycle();
 if(!life.stable||life.generation!=context.generation||life.phase!=NativeMarioFixture::LifecyclePhase::Constructed||
    context.threadState.origin!=context.ownerThread){
  f.reason=Reason::OwnerMismatch;refuse(f);return false;
 }
 if(!scenarioTakoboPendingSet(false)||context.scenarioTakoboDataOnly||
    scenarioTakoboRowIndex(row)>=0||
    context.scenarioTakobo.size()>=static_cast<std::size_t>(std::numeric_limits<int>::max())){
  f.reason=Reason::InvalidQueue;refuse(f);return false;
 }
 ScenarioTakoboRecord staged;staged.sceneRoot=&root;staged.owner=&owner;staged.row=row;staged.source=fields;
 staged.pendingInitializer=context.initializer;staged.pendingGeneration=context.generation;
 staged.state=ScenarioTakoboRecordState::Reserved;staged.actualCreator=creator;staged.originThread=context.threadState.origin;
 staged.slot=static_cast<int>(context.scenarioTakobo.size());staged.placementId=fields.placementId;
 // The one metadata-growth point. PendingSet proved no token/credit/actor in ANY
 // record; host allocation survives sceneheap retirement, true bad_alloc retained.
 {PetariNative::HostAllocationScope allocation;context.scenarioTakobo.push_back(staged);}
 context.scenarioTakoboStagedCount=context.scenarioTakobo.size();return true;
}

bool qualifyQueue(StageDataHolder& root,PlacementInfoOrdered& queue,Queue phase){
    Failure f;f.root=&root;f.queue=phase;f.groups=queue.getUsedArrayNum();f.occurrences=queue.mIndexCount;
    OSReport("[native-stage-composition-queue] generation=%llu root=%p phase=%u groups=%d occurrences=%d capacity=%d priority=not-yet-classified nativeAttachOrder=1\n",
        context.generation,&root,unsigned(phase),f.groups,f.occurrences,queue.mCount);
    if(context.state==Status::Refused)return false;
    if(!context.initializer||!context.generation||root.mZoneID!=0||!queue.mOrderedSetArray||!queue.mSetArray||!queue.mIndexArray||
       f.groups<0||f.groups>queue.mCount||f.occurrences<0||f.occurrences>queue.mCount){f.reason=Reason::InvalidQueue;refuse(f);return false;}
    if(!MR::isExistSceneObj(SceneObj_PlanetMapCreator)){f.reason=Reason::MissingG2Binding;refuse(f);return false;}
    for(s32 i=0;i<f.groups;++i){const auto* set=queue.getSameIdSet(i);f.group=i;
        if(!set||!set->mName){f.reason=Reason::InvalidQueue;refuse(f);return false;}
        f.objectName=set->mName;f.shapeId=set->mShapeId;
        for(auto* link=set->mList.mHead;link;link=link->mNextLink){
            const auto& row=static_cast<const PlacementInfoOrdered::Index*>(link->mValue)->getInfoIter();
            const auto* owner=ownerFor(root,row.mInfo);f.owner=owner;f.table=row.mInfo;f.row=row.mIndex;f.placementId=-1;
            f.zone=owner?owner->mZoneID:-1;f.zoneName=owner?owner->_A8:nullptr;f.tableName=row.mInfo?row.mInfo->getName():nullptr;f.creator=nullptr;
            if(!owner||!row.isValid()||!f.tableName){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
            row.getValue<s32>("l_id",&f.placementId);
            if(MR::isEqualStringCase(f.tableName,"StageObjInfo")){
                if(!childMetadataConsumed(*owner,set->mName)){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                OSReport("[native-stage-composition-metadata] generation=%llu zone=%d table=%s row=%d name=%s consumedByNativeChildGraph=1\n",
                    context.generation,f.zone,f.tableName,f.row,f.objectName);continue;
            }
            if(diagPlacement()) {
                OSReport("[diag-row] queue=%u zone=%d table=%s row=%d l_id=%d name=%s shape=%d creator=%p\n",
                    unsigned(phase),f.zone,f.tableName,f.row,f.placementId,set->mName,set->mShapeId,
                    reinterpret_cast<const void*>(NameObjFactory::getCreator(set->mName)));
                continue;
            }
            if(!std::strcmp(set->mName,"PlantA")) {
                if(phase!=Queue::CommonNormal||f.zone!=6||!owner->_A8||std::strcmp(owner->_A8,"HoleSphere3Zone")||
                   !MR::isEqualStringCase(f.tableName,"ObjInfo")||!owner->mArchive||
                   (set->mShapeId!=0&&set->mShapeId!=7&&set->mShapeId!=8)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const auto sourceCreator=sourcePlantGroupCreator();
                const auto actualCreator=MR::getModelChangableObjCreator(set->mName);
                const char* archive=sourcePlantGroupArchive(set->mName,set->mShapeId);
                f.creator=reinterpret_cast<const void*>(actualCreator);
                if(!sourceCreator||actualCreator!=sourceCreator||!archive) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                bool commonTable=false;
                for(s32 n=0;n<owner->_EC.size();++n)commonTable|=&owner->_EC[n]==row.mInfo;
                const void* memberBuffer=owner->mArchive->getResource("/jmp/placement/common/objinfo");
                if(!commonTable||!memberBuffer||row.mInfo->mData!=memberBuffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                PlantGroupBindingFields fields;const auto plantStatus=inspectCommonPlantGroup(*owner,row,fields);
                OSReport("[native-stage-composition-plant-group] generation=%llu zone=%d zoneName=%s table=%s row=%d l_id=%d shape=%d creator=%p sourceCreator=%p archive=%s status=%u failedField=%s tuple=%u path=%d viewGroup=%d args=(%d,%d,%d,%d,%d,%d,%d,%d) sourceShapeFactory=1 manualActor=0 beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,f.zone,f.zoneName,f.tableName,f.row,f.placementId,f.shapeId,f.creator,
                    reinterpret_cast<const void*>(sourceCreator),archive,unsigned(plantStatus),fields.failedField?fields.failedField:"(none)",
                    fields.tupleIndex,fields.pathId,fields.viewGroup,fields.args[0],fields.args[1],fields.args[2],fields.args[3],
                    fields.args[4],fields.args[5],fields.args[6],fields.args[7]);
                if(plantStatus!=PlantGroupBindingStatus::Qualified) {
                    f.reason=plantStatus==PlantGroupBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                const s32 expectedRows[]={2,3,21,30,31,32,33,34};
                const s32 expectedIds[]={24,25,147,218,26,223,226,227};
                const s32 expectedShapes[]={0,0,0,7,0,8,8,8};
                const s32 expectedPaths[]={18,-1,15,19,-1,-1,-1,-1};
                if(fields.tupleIndex>=8||fields.expectedZone!=6||fields.placementId!=f.placementId||
                   f.row!=expectedRows[fields.tupleIndex]||f.placementId!=expectedIds[fields.tupleIndex]||
                   fields.shape!=set->mShapeId||fields.shape!=expectedShapes[fields.tupleIndex]||
                   fields.pathId!=expectedPaths[fields.tupleIndex]||fields.viewGroup!=101||
                   !fields.expectedMember||std::strcmp(fields.expectedMember,"/jmp/placement/common/objinfo")||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const unsigned bit=1u<<fields.tupleIndex;
                if(context.plantGroupActors>=8||(context.plantGroupTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.plantGroupActors;context.plantGroupTupleMask|=bit;
                continue;
            }
            if(set->mShapeId!=-1){f.reason=Reason::UnsupportedShape;refuse(f);return false;}
            const auto creator=NameObjFactory::getCreator(set->mName);f.creator=reinterpret_cast<const void*>(creator);
            if(!creator){f.reason=Reason::UnknownCreator;refuse(f);return false;}
            if(!std::strcmp(set->mName,"YoshiFruit")) {
                if(phase!=Queue::CommonNormal||f.zone!=6||!owner->_A8||
                   std::strcmp(owner->_A8,"HoleSphere3Zone")||!MR::isEqualStringCase(f.tableName,"ObjInfo")||
                   !owner->mArchive||PlanetMapCreatorFunction::isRegisteredObj(set->mName)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const char* member="/jmp/placement/common/objinfo";
                bool actualTable=false;
                for(s32 n=0;n<owner->_EC.size();++n)actualTable|=&owner->_EC[n]==row.mInfo;
                const void* buffer=owner->mArchive->getResource(member);
                if(!actualTable||!buffer||row.mInfo->mData!=buffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto sourceCreator=sourceYoshiFruitCreator();
                const char* archive=sourceYoshiFruitArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!sourceCreator||creator!=sourceCreator||!archive||std::strcmp(archive,"YoshiFruit")||
                   !binding||!binding->mName||std::strcmp(binding->mName,set->mName)||
                   binding->mCreateFunc!=creator||!binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                YoshiFruitFields fields;const auto status=inspectYoshiFruit(*owner,row,fields);
                OSReport("[native-stage-composition-yoshi-fruit] generation=%llu queue=%u zone=%d row=%d l_id=%d rawShape=%d creator=%p archive=%s status=%u failedField=%s tuple=%u beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.row,f.placementId,f.shapeId,f.creator,archive,
                    unsigned(status),fields.failedField?fields.failedField:"(none)",fields.tupleIndex);
                if(status!=YoshiFruitStatus::Qualified) {
                    f.reason=status==YoshiFruitStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                constexpr int sourceRows[3]={26,28,29},sourceIds[3]={188,191,192};
                bool argsMatch=true;for(unsigned n=0;n<8;++n)argsMatch&=fields.args[n]==-1;
                if(fields.tupleIndex>=3||fields.expectedZone!=6||fields.shape!=-1||!argsMatch||
                   fields.placementId!=sourceIds[fields.tupleIndex]||f.placementId!=sourceIds[fields.tupleIndex]||
                   f.row!=sourceRows[fields.tupleIndex]||!fields.expectedMember||std::strcmp(fields.expectedMember,member)||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const unsigned bit=1u<<fields.tupleIndex;
                if(context.yoshiFruitActors>=3||(context.yoshiFruitTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.yoshiFruitActors;context.yoshiFruitTupleMask|=bit;
                continue;
            }
            if(!std::strcmp(set->mName,"KickStone")) {
                if(phase!=Queue::CommonNormal||f.zone!=6||!owner->_A8||
                   std::strcmp(owner->_A8,"HoleSphere3Zone")||!MR::isEqualStringCase(f.tableName,"ObjInfo")||
                   !owner->mArchive||PlanetMapCreatorFunction::isRegisteredObj(set->mName)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const char* member="/jmp/placement/common/objinfo";
                bool actualTable=false;
                for(s32 n=0;n<owner->_EC.size();++n)actualTable|=&owner->_EC[n]==row.mInfo;
                const void* buffer=owner->mArchive->getResource(member);
                if(!actualTable||!buffer||row.mInfo->mData!=buffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto sourceCreator=sourceKickStoneCreator();
                const char* archive=sourceKickStoneArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!sourceCreator||creator!=sourceCreator||!archive||std::strcmp(archive,"KickStone")||
                   !binding||!binding->mName||std::strcmp(binding->mName,set->mName)||
                   binding->mCreateFunc!=creator||!binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                KickStoneFields fields;const auto status=inspectKickStone(*owner,row,fields);
                OSReport("[native-stage-composition-kick-stone] generation=%llu queue=%u zone=%d row=%d l_id=%d rawShape=%d creator=%p archive=%s status=%u failedField=%s tuple=%u beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.row,f.placementId,f.shapeId,f.creator,archive,
                    unsigned(status),fields.failedField?fields.failedField:"(none)",fields.tupleIndex);
                if(status!=KickStoneStatus::Qualified) {
                    f.reason=status==KickStoneStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                constexpr int sourceRows[1]={27},sourceIds[1]={189};
                bool argsMatch=true;for(unsigned n=0;n<8;++n)argsMatch&=fields.args[n]==-1;
                if(fields.tupleIndex>=1||fields.expectedZone!=6||fields.shape!=-1||!argsMatch||
                   fields.placementId!=sourceIds[fields.tupleIndex]||f.placementId!=sourceIds[fields.tupleIndex]||
                   f.row!=sourceRows[fields.tupleIndex]||!fields.expectedMember||std::strcmp(fields.expectedMember,member)||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const unsigned bit=1u<<fields.tupleIndex;
                if(context.kickStoneActors>=1||(context.kickStoneTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.kickStoneActors;context.kickStoneTupleMask|=bit;
                continue;
            }
            if(!std::strcmp(set->mName,"AsteroidB")){
                if(phase!=Queue::ScenarioNormal||owner!=&root||!MR::isEqualStringCase(f.tableName,"ObjInfo")){
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                AsteroidBFields fields;const int tuple=scenarioAsteroidBTupleIndex(row,fields);
                if(tuple<0||!sourceAsteroidBProvenance(*owner,row,fields)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto wanted=sourceAsteroidBCreator();
                const char* archive=sourceAsteroidBArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!wanted||creator!=wanted||PlanetMapCreatorFunction::isRegisteredObj(set->mName)||!archive||std::strcmp(archive,"AsteroidB")||
                   !binding||!binding->mName||std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=wanted||
                   !binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)){
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                const auto status=inspectAsteroidB(*owner,row,fields);
                OSReport("[native-stage-composition-asteroid-b] generation=%llu queue=%u zone=%d row=%d l_id=%d tuple=%d archive=%s status=%u failedField=%s beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.row,f.placementId,tuple,archive,unsigned(status),fields.failedField?fields.failedField:"(none)");
                if(status!=AsteroidBStatus::Qualified){
                    f.reason=status==AsteroidBStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                bool args=true;for(int arg:fields.rawArgs)args&=arg==-1;
                constexpr int rows[]={3,4,5,6},ids[]={33,38,102,103};
                if(!sourceAsteroidBProvenance(*owner,row,fields)||fields.tupleIndex!=tuple||fields.rawShape!=-1||!args||
                   f.row!=rows[tuple]||f.placementId!=ids[tuple]||fields.placementId!=ids[tuple]||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)||context.sourceAsteroidBs>=4||
                   (context.sourceAsteroidBMask&(1u<<unsigned(tuple)))){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.sourceAsteroidBs;context.sourceAsteroidBMask|=1u<<unsigned(tuple);
                continue;
            }
            if(!std::strcmp(set->mName,"StarPieceFollowGroup")){
                if(phase!=Queue::ScenarioNormal||owner!=&root||!MR::isEqualStringCase(f.tableName,"ObjInfo")){
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                StarPieceFollowGroupFields fields;
                const int tuple=scenarioStarPieceFollowGroupTupleIndex(row,fields);
                if(tuple<0||!sourceFollowGroupProvenance(*owner,row,fields)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto wanted=sourceStarPieceFollowGroupCreator();
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!wanted||creator!=wanted||!binding||!binding->mName||
                   std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=wanted||
                   binding->mArchiveName||sourceStarPieceFollowGroupArchive(set->mName,set->mShapeId)||
                   fields.expectedArchive){
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                const auto status=inspectSourceStarPieceFollowGroup(*owner,row,fields);
                OSReport("[native-stage-composition-star-follow] generation=%llu queue=%u zone=%d row=%d l_id=%d tuple=%d children=%d limit=%d lead=%.9g status=%u failedField=%s beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.row,f.placementId,tuple,fields.expectedChildren,
                    fields.timeLimit,double(fields.velocityLead),unsigned(status),fields.failedField?fields.failedField:"(none)");
                if(status!=StarPieceFollowGroupStatus::Qualified){
                    f.reason=status==StarPieceFollowGroupStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                if(!sourceFollowGroupProvenance(*owner,row,fields)||fields.tupleIndex!=unsigned(tuple)||
                   fields.placementId!=f.placementId||fields.rawShape!=-1||fields.expectedChildren!=6||
                   fields.velocityLead!=3.0f||context.sourceFollowGroups>=2||
                   (context.sourceFollowGroupMask&(1u<<unsigned(tuple)))){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.sourceFollowGroups;context.sourceFollowGroupMask|=1u<<unsigned(tuple);
                continue;
            }
            if(!std::strcmp(set->mName,"CloudTunnel")||!std::strcmp(set->mName,"DinoPackunBabyBattlePlanetAir")){
                if(phase!=Queue::ScenarioNormal||!MR::isEqualStringCase(f.tableName,"ObjInfo")){
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                SourceAirFields fields;const int tuple=scenarioAirTupleIndex(row,fields);
                if(tuple<0||!sourceAirProvenance(*owner,row,fields)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto wanted=sourceAirCreator(set->mName,set->mShapeId);
                const char* archive=sourceAirArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!wanted||creator!=wanted||!archive||!fields.expectedArchive||
                   std::strcmp(archive,fields.expectedArchive)||!binding||!binding->mName||
                   std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=wanted||
                   !binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)){
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                const auto status=inspectSourceAir(*owner,row,fields);
                OSReport("[native-stage-composition-source-air] generation=%llu queue=%u zone=%d row=%d l_id=%d tuple=%d raw=%s class=%s archive=%s status=%u failedField=%s beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.row,f.placementId,tuple,set->mName,
                    fields.productClass?fields.productClass:"(none)",archive,unsigned(status),
                    fields.failedField?fields.failedField:"(none)");
                if(status!=CloudTunnelStatus::Qualified){
                    f.reason=status==CloudTunnelStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                if(!sourceAirProvenance(*owner,row,fields)||fields.tupleIndex!=unsigned(tuple)||
                   fields.placementId!=f.placementId||fields.shape!=-1||
                   !NativeCompositionThreadPolicy::claimAirCredit(context.sourceAirCount,context.sourceAirMask,tuple)){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                continue;
            }
            if(!std::strcmp(set->mName,"UFOShapePassThroughPlanetParts")) {
                if(phase!=Queue::CommonNormal||f.zone!=6||!owner->_A8||
                   std::strcmp(owner->_A8,"HoleSphere3Zone")||!MR::isEqualStringCase(f.tableName,"ObjInfo")||
                   !owner->mArchive||PlanetMapCreatorFunction::isRegisteredObj(set->mName)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const char* member="/jmp/placement/common/objinfo";
                bool actualTable=false;
                for(s32 n=0;n<owner->_EC.size();++n)actualTable|=&owner->_EC[n]==row.mInfo;
                const void* buffer=owner->mArchive->getResource(member);
                if(!actualTable||!buffer||row.mInfo->mData!=buffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto sourceCreator=sourceUfoPassThroughCreator();
                const char* archive=sourceUfoPassThroughArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!sourceCreator||creator!=sourceCreator||!archive||std::strcmp(archive,set->mName)||
                   !binding||!binding->mName||std::strcmp(binding->mName,set->mName)||
                   binding->mCreateFunc!=creator||!binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                UfoPassThroughFields fields;const auto status=inspectUfoPassThrough(*owner,row,fields);
                OSReport("[native-stage-composition-ufo-parts] generation=%llu queue=%u zone=%d row=%d l_id=%d rawShape=%d creator=%p archive=%s status=%u failedField=%s tuple=%u beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.row,f.placementId,f.shapeId,f.creator,archive,
                    unsigned(status),fields.failedField?fields.failedField:"(none)",fields.tupleIndex);
                if(status!=UfoPassThroughStatus::Qualified) {
                    f.reason=status==UfoPassThroughStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                bool argsMatch=true;for(unsigned n=0;n<8;++n)argsMatch&=fields.args[n]==-1;
                if(fields.tupleIndex!=0||fields.expectedZone!=6||fields.placementId!=187||
                   f.placementId!=187||f.row!=25||fields.shape!=-1||!argsMatch||
                   !fields.expectedMember||std::strcmp(fields.expectedMember,member)||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                if(context.ufoPassThroughActors!=0) {f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.ufoPassThroughActors;
                continue;
            }
            if(!std::strcmp(set->mName,"EarthenPipe")) {
                if((phase!=Queue::CommonNormal&&phase!=Queue::ScenarioNormal)||f.zone!=6||!owner->_A8||
                   std::strcmp(owner->_A8,"HoleSphere3Zone")||!MR::isEqualStringCase(f.tableName,"ObjInfo")||!owner->mArchive||
                   PlanetMapCreatorFunction::isRegisteredObj(set->mName)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const bool scenario=phase==Queue::ScenarioNormal;
                const char* member=scenario?"/jmp/placement/layerc/objinfo":"/jmp/placement/common/objinfo";
                bool actualTable=false;
                if(scenario){for(s32 n=0;n<owner->_F4.size();++n)actualTable|=&owner->_F4[n]==row.mInfo;}
                else {for(s32 n=0;n<owner->_EC.size();++n)actualTable|=&owner->_EC[n]==row.mInfo;}
                const void* buffer=owner->mArchive->getResource(member);
                if(!actualTable||!buffer||row.mInfo->mData!=buffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto sourceCreator=sourceEarthenPipeCreator();
                const char* archive=sourceEarthenPipeArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!sourceCreator||creator!=sourceCreator||!archive||std::strcmp(archive,"EarthenPipe")||
                   !binding||!binding->mName||std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=creator||
                   !binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                EarthenPipeBindingFields fields;const auto status=inspectEarthenPipe(*owner,row,fields);
                OSReport("[native-stage-composition-earthen-pipe] generation=%llu queue=%u zone=%d row=%d l_id=%d rawShape=%d creator=%p archive=%s status=%u failedField=%s tuple=%u pairKey=%d camera=%d brkFrame=%d scenarioLayer=%d beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.row,f.placementId,f.shapeId,f.creator,archive,unsigned(status),
                    fields.failedField?fields.failedField:"(none)",fields.tupleIndex,fields.pairKey,fields.cameraSetId,fields.brkFrame,fields.scenarioLayer);
                if(status!=EarthenPipeBindingStatus::Qualified) {
                    f.reason=status==EarthenPipeBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                const int rows[]={18,19,19,20};const int ids[]={143,144,165,166};
                if(fields.tupleIndex>=4) {f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                const unsigned tuple=fields.tupleIndex;const bool sourceScenario=tuple>=2;
                bool argsMatch=true;for(unsigned n=0;n<8;++n)argsMatch&=fields.args[n]==(n==3?(sourceScenario?1:0):(n==7&&sourceScenario?1:-1));
                if(sourceScenario!=scenario||fields.scenarioLayer!=sourceScenario||fields.expectedZone!=6||
                   fields.placementId!=ids[tuple]||f.placementId!=fields.placementId||f.row!=rows[tuple]||fields.shape!=-1||
                   fields.pairKey!=(sourceScenario?1:0)||fields.cameraSetId!=static_cast<int>(5+tuple)||
                   fields.brkFrame!=(sourceScenario?1:0)||!argsMatch||
                   !fields.expectedMember||std::strcmp(fields.expectedMember,member)||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const unsigned bit=1u<<tuple;
                if(context.earthenPipeActors>=4||(context.earthenPipeTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                context.earthenPipeTupleMask|=bit;++context.earthenPipeActors;continue;
            }
            if(!std::strcmp(set->mName,"SupportFlushPoint")) {
                if(phase!=Queue::CommonNormal||f.zone!=6||!owner->_A8||std::strcmp(owner->_A8,"HoleSphere3Zone")||
                   !MR::isEqualStringCase(f.tableName,"ObjInfo")||!owner->mArchive||
                   PlanetMapCreatorFunction::isRegisteredObj(set->mName)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const auto sourceCreator=sourceSupportFlushPointCreator();
                const char* archive=sourceSupportFlushPointArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!sourceCreator||creator!=sourceCreator||!archive||std::strcmp(archive,"SupportFlushPoint")||
                   !binding||binding->mCreateFunc!=creator||!binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                bool commonTable=false;
                for(s32 n=0;n<owner->_EC.size();++n)commonTable|=&owner->_EC[n]==row.mInfo;
                const void* memberBuffer=owner->mArchive->getResource("/jmp/placement/common/objinfo");
                if(!commonTable||!memberBuffer||row.mInfo->mData!=memberBuffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                SupportFlushPointBindingFields fields;const auto status=inspectCommonSupportFlushPoint(*owner,row,fields);
                OSReport("[native-stage-composition-support-flush] generation=%llu zone=%d row=%d l_id=%d rawShape=%d creator=%p archive=%s status=%u failedField=%s tuple=%u sourceStaticFactory=1 declaredHostStar=6 emissionAuthority=0 beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,f.zone,f.row,f.placementId,f.shapeId,f.creator,archive,unsigned(status),fields.failedField?fields.failedField:"(none)",fields.tupleIndex);
                if(status!=SupportFlushPointBindingStatus::Qualified) {
                    f.reason=status==SupportFlushPointBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                const int rows[]={7,8,9,10,11,12,13,15,20,22};
                const int ids[]={78,79,80,81,82,83,84,140,146,148};
                bool argsMatch=true;for(unsigned n=0;n<8;++n)argsMatch&=fields.args[n]==-1;
                if(fields.tupleIndex>=10||fields.expectedZone!=6||fields.placementId!=ids[fields.tupleIndex]||
                   f.placementId!=fields.placementId||f.row!=rows[fields.tupleIndex]||fields.shape!=-1||
                   fields.pathId!=-1||fields.viewGroup!=-1||!argsMatch||
                   !fields.expectedMember||std::strcmp(fields.expectedMember,"/jmp/placement/common/objinfo")||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const unsigned bit=1u<<fields.tupleIndex;
                if(context.supportFlushPointActors>=10||(context.supportFlushPointTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                context.supportFlushPointTupleMask|=bit;++context.supportFlushPointActors;continue;
            }
            if(!std::strcmp(set->mName,"CutBushGroup")) {
                if(phase!=Queue::CommonNormal||f.zone!=6||!owner->_A8||std::strcmp(owner->_A8,"HoleSphere3Zone")||
                   !MR::isEqualStringCase(f.tableName,"ObjInfo")||!owner->mArchive||
                   PlanetMapCreatorFunction::isRegisteredObj(set->mName)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const auto sourceCreator=sourceCutBushGroupCreator();
                const char* archive=sourceCutBushGroupArchive(set->mName,set->mShapeId);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!sourceCreator||creator!=sourceCreator||!archive||std::strcmp(archive,"PlantA08")||
                   !binding||binding->mCreateFunc!=creator||!binding->mArchiveName||std::strcmp(binding->mArchiveName,archive)) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                bool commonTable=false;
                for(s32 n=0;n<owner->_EC.size();++n)commonTable|=&owner->_EC[n]==row.mInfo;
                const void* memberBuffer=owner->mArchive->getResource("/jmp/placement/common/objinfo");
                if(!commonTable||!memberBuffer||row.mInfo->mData!=memberBuffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                CutBushGroupBindingFields fields;const auto status=inspectCommonCutBushGroup(*owner,row,fields);
                OSReport("[native-stage-composition-cut-bush] generation=%llu zone=%d row=%d l_id=%d rawShape=%d creator=%p archive=%s status=%u failedField=%s tuple=%u internalModelShape=8 sourceStaticFactory=1 beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,f.zone,f.row,f.placementId,f.shapeId,f.creator,archive,unsigned(status),fields.failedField?fields.failedField:"(none)",fields.tupleIndex);
                if(status!=CutBushGroupBindingStatus::Qualified) {
                    f.reason=status==CutBushGroupBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;
                }
                const int expectedArgs[]={-1,2,-1,-1,-1,-1,-1,-1};bool argsMatch=true;
                for(unsigned n=0;n<8;++n)argsMatch&=fields.args[n]==expectedArgs[n];
                if(fields.tupleIndex!=0||fields.expectedZone!=6||fields.placementId!=39||f.placementId!=39||f.row!=4||
                   fields.shape!=-1||fields.pathId!=-1||fields.viewGroup!=101||!argsMatch||
                   !fields.expectedMember||std::strcmp(fields.expectedMember,"/jmp/placement/common/objinfo")||
                   !fields.expectedArchive||std::strcmp(fields.expectedArchive,archive)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                if(context.cutBushGroupActors){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.cutBushGroupActors;continue;
            }
            if(!std::strcmp(set->mName,"SpinSwitchArea")) {
                // Scenario preflight is pure: the lazy watcher is created only by real init.
                if(phase!=Queue::ScenarioHigh||owner!=&root||f.zone!=0||
                   !owner->_A8||std::strcmp(owner->_A8,"IslandFleetGalaxy")||
                   !MR::isEqualStringCase(f.tableName,"AreaObjInfo")||f.row!=1||f.placementId!=19||
                   !owner->mArchive||PlanetMapCreatorFunction::isRegisteredObj(set->mName)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                bool actualTable=false;
                for(s32 n=0;n<owner->_F4.size();++n)actualTable|=&owner->_F4[n]==row.mInfo;
                const char* member="/jmp/placement/layera/areaobjinfo";
                const void* buffer=owner->mArchive->getResource(member);
                if(!actualTable||!buffer||row.mInfo->mData!=buffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                SpinSwitchAreaFields fields;
                const auto status=inspectSpinSwitchArea(*owner,row,fields);
                OSReport("[native-stage-composition-spin-switch-area] generation=%llu zone=%d row=%d l_id=%d creator=%p status=%u tuple=%u rawAreaShape=%d nativeForm=%d switchA=%d switchB=%d manager=SpinSwitchArea capacity=64 sourceWatcher=lazy-shared beforeSort=1 beforeCallbacks=1\n",
                    context.generation,f.zone,f.row,f.placementId,f.creator,unsigned(status),fields.tupleIndex,
                    fields.rawForm,fields.nativeForm,fields.switchA,fields.switchB);
                if(status!=SpinSwitchAreaStatus::Qualified) {
                    f.reason=status==SpinSwitchAreaStatus::UnsupportedShape?Reason::UnsupportedShape:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                bool argsExact=true;for(int n:fields.args)argsExact&=n==-1;
                if(fields.tupleIndex!=0||fields.expectedZone!=0||fields.placementId!=19||
                   fields.rawForm!=0||fields.nativeForm!=1||!argsExact||fields.priority!=-1||
                   fields.follow!=-1||fields.awake!=-1||fields.appear!=-1||fields.switchA!=7||fields.switchB!=-1||
                   !fields.expectedMember||std::strcmp(fields.expectedMember,member)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto sourceCreator=sourceSpinSwitchAreaCreator();
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(!sourceCreator||creator!=sourceCreator||!binding||binding->mCreateFunc!=creator||
                   binding->mArchiveName||sourceSpinSwitchAreaArchive(set->mName,fields.rawForm)) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                auto* container=MR::getAreaObjContainer();
                auto* manager=container?container->getManager("SpinSwitchArea"):nullptr;
                if(!manager||!manager->mName||std::strcmp(manager->mName,"SpinSwitchArea")||
                   manager->_18!=64||manager->mArray.capacity()!=0||manager->getNumAreaObj()!=0) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                if(context.spinSwitchAreas){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.spinSwitchAreas;continue;
            }
            if(!std::strcmp(set->mName,"DreamerDeadCountArea")) {
                if(phase!=Queue::ScenarioHigh){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ScenarioDreamerDeadCountAreaProfile profile;
                if(scenarioDreamerDeadCountAreaTupleIndex(row,profile)!=0||!dreamerDeadCountAreaProvenance(*owner,row,profile)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=&createSourceDreamerDeadCountArea||!binding||binding->mCreateFunc!=creator||binding->mArchiveName){
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                int rawForm=-1,nativeForm=-1;
                if(!readAreaShape(row,rawForm,nativeForm)||rawForm!=0||nativeForm!=1||
                   profile.rawForm!=rawForm||profile.nativeForm!=nativeForm){
                    f.reason=Reason::UnsupportedShape;refuse(f);return false;
                }
                if(!dreamerDeadCountAreaManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                OSReport("[native-stage-composition-dreamer-dead-count-area] generation=%llu zone=%d row=%d l_id=%d creator=%p rawAreaShape=%d nativeForm=%d tuple=0 manager=DreamerDeadCountArea configuredCapacity=1 allocatedCapacity=0 entries=0 archiveNULL=1 plainArea=1 counterConsumer=SourceG2Required\n",
                    context.generation,f.zone,f.row,f.placementId,f.creator,rawForm,nativeForm);
                if(context.dreamerDeadCountAreas){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.dreamerDeadCountAreas;continue;
            }
            if(!std::strcmp(set->mName,"NonSleepArea")) {
                if(phase!=Queue::ScenarioHigh){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ScenarioNonSleepAreaProfile profile;
                if(scenarioNonSleepAreaTupleIndex(row,profile)!=0||!nonSleepAreaProvenance(*owner,row,profile)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=&createSourceNonSleepArea||!binding||binding->mCreateFunc!=creator||binding->mArchiveName){
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                int rawForm=-1,nativeForm=-1;
                if(!readAreaShape(row,rawForm,nativeForm)||rawForm!=0||nativeForm!=1||
                   profile.rawForm!=rawForm||profile.nativeForm!=nativeForm){
                    f.reason=Reason::UnsupportedShape;refuse(f);return false;
                }
                if(!nonSleepAreaManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                OSReport("[native-stage-composition-non-sleep-area] generation=%llu zone=%d row=%d l_id=%d creator=%p rawAreaShape=%d nativeForm=%d tuple=0 manager=NonSleep configuredCapacity=16 allocatedCapacity=0 entries=0 archiveNULL=1 plainArea=1 nativeWaitQuery=NonSleepCube\n",
                    context.generation,f.zone,f.row,f.placementId,f.creator,rawForm,nativeForm);
                if(context.nonSleepAreas){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.nonSleepAreas;continue;
            }
            if(!std::strcmp(set->mName,"DepthOfFieldArea")) {
                if(phase!=Queue::ScenarioHigh){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ScenarioDepthOfFieldAreaProfile profile;
                if(scenarioDepthOfFieldAreaTupleIndex(row,profile)!=0||!depthAreaProvenance(*owner,row,profile)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=&createSourceDepthOfFieldArea||!binding||binding->mCreateFunc!=creator||binding->mArchiveName){
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                int rawForm=-1,nativeForm=-1;
                if(!readAreaShape(row,rawForm,nativeForm)||rawForm!=2||nativeForm!=2){
                    f.reason=Reason::UnsupportedShape;refuse(f);return false;
                }
                if(!depthManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                OSReport("[native-stage-composition-depth-of-field-area] generation=%llu zone=%d row=%d l_id=%d creator=%p rawAreaShape=%d nativeForm=%d tuple=0 manager=ImageEffectArea configuredCapacity=32 allocatedCapacity=0 entries=0 sourceType=2 nativeType=3 archiveNULL=1 playerSync=1 renderer=SourceBridgeRequired positionGuard=AvatarV5\n",
                    context.generation,f.zone,f.row,f.placementId,f.creator,rawForm,nativeForm);
                if(context.depthAreas){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.depthAreas;continue;
            }
            if(!std::strcmp(set->mName,"DeathArea")) {
                if(phase!=Queue::ScenarioHigh){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ScenarioDeathAreaProfile profile;
                if(scenarioDeathAreaTupleIndex(row,profile)!=0||!deathAreaProvenance(*owner,row,profile)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=&createSourceDeathArea||!binding||binding->mCreateFunc!=creator||binding->mArchiveName){
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                int rawForm=-1,nativeForm=-1;
                if(!readAreaShape(row,rawForm,nativeForm)||rawForm!=0||nativeForm!=1){
                    f.reason=Reason::UnsupportedShape;refuse(f);return false;
                }
                if(!deathManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                OSReport("[native-stage-composition-death-area] generation=%llu zone=%d row=%d l_id=%d creator=%p rawAreaShape=%d nativeForm=%d tuple=0 manager=DeathArea configuredCapacity=64 allocatedCapacity=0 entries=0 sourceType=0 archiveNULL=1 positionGuard=AvatarV5\n",
                    context.generation,f.zone,f.row,f.placementId,f.creator,rawForm,nativeForm);
                if(context.deathAreas){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.deathAreas;continue;
            }
            if(!std::strcmp(set->mName,"SpinGuidanceArea")) {
                if(phase!=Queue::CommonHigh&&phase!=Queue::ScenarioHigh){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                if(phase==Queue::ScenarioHigh){
                    ScenarioSpinGuidanceAreaProfile profile;
                    if(scenarioSpinGuidanceAreaTupleIndex(row,profile)!=0||!scenarioSpinGuidanceProvenance(*owner,row,profile)){
                        f.reason=Reason::OwnerMismatch;refuse(f);return false;
                    }
                }else if(!commonSpinGuidanceProvenance(*owner,row)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                int rawForm=-1, nativeForm=-1;
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=spinGuidanceCreator()||!binding||binding->mCreateFunc!=creator||!binding->mArchiveName||std::strcmp(binding->mArchiveName,"SpinGuidance")){f.reason=Reason::UnknownCreator;refuse(f);return false;}
                if(!readAreaShape(row,rawForm,nativeForm)||rawForm!=(phase==Queue::ScenarioHigh?3:0)){f.reason=Reason::UnsupportedShape;refuse(f);return false;}
                OSReport("[native-stage-composition-area] generation=%llu zone=%d table=%s row=%d l_id=%d name=%s creator=%p rawAreaShape=%d nativeForm=%d manager=SpinGuidance capacity=16 rawNamePreserved=1\n",
                    context.generation,f.zone,f.tableName,f.row,f.placementId,f.objectName,f.creator,rawForm,nativeForm);
                if(!spinManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                if(!areaInitFieldsSupported(row)) {
                    OSReport("[native-stage-composition-area-dependency] name=%s dependency=Priority-FollowId-Awake-Arg0-SwitchAB\n",f.objectName);
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                if(!spinGuidanceRuntimeQualified()) {
                    OSReport("[native-stage-composition-area-dependency] name=%s dependency=Guidance-Audio-owner-speaker-path-or-SE-name beforeConstruction=1\n",f.objectName);
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                if(context.spinAreas>=16){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                if(phase==Queue::ScenarioHigh){
                    if(context.scenarioSpinAreas){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                    ++context.scenarioSpinAreas;
                }
                ++context.spinAreas;
                continue;
            }
            if(!std::strcmp(set->mName,"SwitchArea")) {
                if(phase!=Queue::CommonHigh&&phase!=Queue::ScenarioHigh){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                int scenarioTuple=-1;
                if(phase==Queue::ScenarioHigh){
                    ScenarioSwitchAreaProfile profile;scenarioTuple=scenarioSwitchAreaTupleIndex(row,profile);
                    if(scenarioTuple<0||!scenarioSwitchProvenance(*owner,row,profile)){
                        f.reason=Reason::OwnerMismatch;refuse(f);return false;
                    }
                }else if(!commonSwitchProvenance(*owner,row)){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=switchAreaCreator()||!binding||binding->mCreateFunc!=creator||binding->mArchiveName) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                SwitchAreaFields fields;
                const auto areaStatus=inspectSwitchArea(row,fields);
                const bool globalA=fields.switchA>=1000;
                const s32 bitA=globalA?fields.switchA-1000:fields.switchA;
                OSReport("[native-stage-composition-switch-area] generation=%llu zone=%d table=%s row=%d l_id=%d creator=%p status=%u rawAreaShape=%d nativeForm=%d arg0=%d arg1=%d arg2=%d arg3=%d arg4=%d arg5=%d arg6=%d arg7=%d priority=%d follow=%d awake=%d appear=%d switchA=%d namespaceA=%s sourceBitA=%d switchB=%d manager=SwitchArea capacity=64 factoryArchiveNULL=1 rawNamePreserved=1\n",
                    context.generation,f.zone,f.tableName,f.row,f.placementId,f.creator,unsigned(areaStatus),fields.rawForm,fields.nativeForm,
                    fields.args[0],fields.args[1],fields.args[2],fields.args[3],fields.args[4],fields.args[5],fields.args[6],fields.args[7],
                    fields.priority,fields.follow,fields.awake,fields.appear,fields.switchA,globalA?"global":"local",bitA,fields.switchB);
                if(areaStatus!=SwitchAreaStatus::Qualified) {
                    f.reason=areaStatus==SwitchAreaStatus::UnsupportedShape?Reason::UnsupportedShape:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                if(!switchAreaManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                if(context.switchAreas>=64){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                if(phase==Queue::ScenarioHigh&&!claimScenarioSwitch(context.scenarioSwitchAreas,context.scenarioSwitchMask,scenarioTuple)){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.switchAreas;
                continue;
            }
            if(!std::strcmp(set->mName,"MessageArea")) {
                if(phase!=Queue::CommonHigh&&phase!=Queue::ScenarioHigh){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                int scenarioTuple=-1;
                if(phase==Queue::ScenarioHigh){
                    ScenarioMessageAreaProfile profile;scenarioTuple=scenarioMessageAreaTupleIndex(row,profile);
                    if(scenarioTuple<0||!scenarioMessageProvenance(*owner,row,profile)){
                        f.reason=Reason::OwnerMismatch;refuse(f);return false;
                    }
                }else if(commonMessageProfile(*owner,row)<0){
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=messageAreaCreator()||!binding||binding->mCreateFunc!=creator||binding->mArchiveName) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                MessageAreaFields fields;
                const auto areaStatus=inspectMessageArea(row,fields);
                OSReport("[native-stage-composition-message-area] generation=%llu zone=%d table=%s row=%d l_id=%d creator=%p status=%u rawAreaShape=%d nativeForm=%d arg0=%d arg1=%d arg2=%d arg3=%d arg4=%d arg5=%d arg6=%d arg7=%d priority=%d follow=%d awake=%d appear=%d switchA=%d switchB=%d manager=MessageArea capacity=16 factoryArchiveNULL=1 rawNamePreserved=1 talkAdmission=0\n",
                    context.generation,f.zone,f.tableName,f.row,f.placementId,f.creator,unsigned(areaStatus),fields.rawForm,fields.nativeForm,
                    fields.args[0],fields.args[1],fields.args[2],fields.args[3],fields.args[4],fields.args[5],fields.args[6],fields.args[7],
                    fields.priority,fields.follow,fields.awake,fields.appear,fields.switchA,fields.switchB);
                if(areaStatus!=MessageAreaStatus::Qualified) {
                    f.reason=areaStatus==MessageAreaStatus::UnsupportedShape?Reason::UnsupportedShape:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                if(!messageAreaManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                if(context.messageAreas>=16){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                if(phase==Queue::ScenarioHigh&&!claimScenarioMessage(context.scenarioMessageAreas,context.scenarioMessageMask,scenarioTuple)){
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.messageAreas;
                continue;
            }
            if(!std::strcmp(set->mName,"ViewGroupCtrlArea")||!std::strcmp(set->mName,"ForbidSupportTicoArea")) {
                if(!genericVolumeQueueSupported(phase)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                GenericVolumeFields fields;
                const auto areaStatus=inspectGenericVolume(row,fields);
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=genericVolumeCreator(fields.kind)||!binding||binding->mCreateFunc!=creator||binding->mArchiveName) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                const bool isView=fields.kind==GenericVolumeKind::ViewGroup;
                const unsigned capacity=isView?64:32;
                OSReport("[native-stage-composition-generic-volume] generation=%llu zone=%d table=%s row=%d l_id=%d name=%s creator=%p status=%u rawAreaShape=%d nativeForm=%d arg0=%d arg1=%d arg2=%d arg3=%d arg4=%d arg5=%d arg6=%d arg7=%d priority=%d follow=%d awake=%d appear=%d switchA=%d switchB=%d manager=%s capacity=%u factoryArchiveNULL=1 rawNamePreserved=1 supportGameplayAdmission=0\n",
                    context.generation,f.zone,f.tableName,f.row,f.placementId,f.objectName,f.creator,unsigned(areaStatus),fields.rawForm,fields.nativeForm,
                    fields.args[0],fields.args[1],fields.args[2],fields.args[3],fields.args[4],fields.args[5],fields.args[6],fields.args[7],
                    fields.priority,fields.follow,fields.awake,fields.appear,fields.switchA,fields.switchB,
                    isView?"ViewGroupCtrl":"ForbidSupportTicoArea",capacity);
                if(areaStatus!=GenericVolumeStatus::Qualified) {
                    f.reason=areaStatus==GenericVolumeStatus::UnsupportedShape?Reason::UnsupportedShape:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                int scenarioViewTuple=-1;
                if(phase==Queue::ScenarioHigh) {
                    scenarioViewTuple=scenarioViewGroupTupleIndex(row);
                    const char* member="/jmp/placement/layera/areaobjinfo";
                    bool actualTable=false;
                    for(s32 n=0;n<owner->_F4.size();++n)actualTable|=&owner->_F4[n]==row.mInfo;
                    const void* buffer=owner->mArchive?owner->mArchive->getResource(member):nullptr;
                    if(!isView||scenarioViewTuple<0||scenarioViewTuple>=9||owner!=&root||f.zone!=0||
                       !owner->_A8||std::strcmp(owner->_A8,"IslandFleetGalaxy")||
                       !MR::isEqualStringCase(f.tableName,"AreaObjInfo")||!actualTable||
                       !buffer||row.mInfo->mData!=buffer) {
                        f.reason=Reason::OwnerMismatch;refuse(f);return false;
                    }
                }
                if(!genericVolumeManagerFresh(fields.kind)){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                auto& count=isView?context.viewGroupAreas:context.forbidSupportAreas;
                if(count>=capacity){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                if(phase==Queue::ScenarioHigh&&!claimScenarioViewGroupTuple(
                       context.scenarioViewGroupAreas,context.scenarioViewGroupMask,scenarioViewTuple)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++count;
                continue;
            }
            if(!std::strcmp(set->mName,"CameraArea")) {
                if((phase!=Queue::CommonHigh&&phase!=Queue::ScenarioHigh)||
                   (phase==Queue::CommonHigh&&f.zone!=0&&f.zone!=4&&f.zone!=6)||
                   !MR::isEqualStringCase(f.tableName,"CameraCubeInfo")) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                int scenarioCameraTuple=-1;
                if(phase==Queue::ScenarioHigh) {
                    ScenarioCameraAreaProfile profile;
                    scenarioCameraTuple=scenarioCameraAreaTupleIndex(row,profile);
                    const char* member=scenarioCameraTuple<7?"/jmp/placement/layera/cameracubeinfo":"/jmp/placement/common/cameracubeinfo";
                    bool actualTable=false;
                    for(s32 n=0;n<owner->_F4.size();++n)actualTable|=&owner->_F4[n]==row.mInfo;
                    const void* buffer=owner->mArchive?owner->mArchive->getResource(member):nullptr;
                    if(scenarioCameraTuple<0||scenarioCameraTuple>=13||profile.tupleIndex!=static_cast<unsigned>(scenarioCameraTuple)||
                       profile.expectedZone!=f.zone||owner->mZoneID!=profile.expectedZone||
                       !profile.expectedZoneName||!owner->_A8||std::strcmp(owner->_A8,profile.expectedZoneName)||
                       !profile.expectedMember||std::strcmp(profile.expectedMember,member)||
                       (profile.expectedZone==0&&owner!=&root)||
                       owner->_E0!=(scenarioCameraTuple<7)||!actualTable||!buffer||row.mInfo->mData!=buffer) {
                        f.reason=Reason::OwnerMismatch;refuse(f);return false;
                    }
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(creator!=cameraAreaCreator()||!binding||binding->mCreateFunc!=creator||binding->mArchiveName) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                CameraAreaFields fields;
                const auto areaStatus=inspectCameraArea(row,fields);
                OSReport("[native-stage-composition-camera-area] generation=%llu zone=%d table=%s row=%d l_id=%d creator=%p status=%u rawAreaShape=%d nativeForm=%d cameraID=%d arg1=%d cameraPriority=%d arg3=%d follow=%d awake=%d appear=%d switchA=%d switchB=%d validity=%s manager=CubeCamera capacity=160 stableEntry=1 sourceInitAfterLoadBLR=1 NormalMask=1 rawNamePreserved=1\n",
                    context.generation,f.zone,f.tableName,f.row,f.placementId,f.creator,unsigned(areaStatus),fields.rawForm,fields.nativeForm,
                    fields.args[0],fields.args[1],fields.args[2],fields.args[3],fields.follow,fields.awake,fields.appear,fields.switchA,fields.switchB,
                    fields.validity?fields.validity:"(none)");
                if(areaStatus!=CameraAreaStatus::Qualified) {
                    f.reason=areaStatus==CameraAreaStatus::UnsupportedShape?Reason::UnsupportedShape:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                // Common qualification runs inside StageDataHolder.init, before its singleton slot is published.
                // ownerFor already established exact table ownership; do not borrow MR::getStageDataHolder here.
                if(fields.appear==1127 && owner->mZoneID!=6){f.reason=Reason::MissingG2Binding;refuse(f);return false;}
                if(!cameraAreaManagerFresh()){f.reason=Reason::OwnerMismatch;refuse(f);return false;}
                if(phase==Queue::ScenarioHigh) {
                    auto* container=MR::getAreaObjContainer();
                    auto* manager=container?container->getManager("CubeCamera"):nullptr;
                    if(!manager||manager->_18!=160||manager->mArray.capacity()!=0||manager->getNumAreaObj()!=0) {
                        f.reason=Reason::OwnerMismatch;refuse(f);return false;
                    }
                }

                if(context.cameraAreas>=160){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                if(phase==Queue::ScenarioHigh&&!claimScenarioCameraTuple(
                       context.scenarioCameraAreas,context.scenarioCameraMask,scenarioCameraTuple)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.cameraAreas;
                continue;
            }
            if(!std::strcmp(set->mName,"HalfGalaxySky")) {
                if(phase!=Queue::CommonNormal || owner!=&root || owner->mZoneID!=0 ||
                    !MR::isEqualStringCase(f.tableName,"ObjInfo")) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(PlanetMapCreatorFunction::isRegisteredObj(set->mName)||!binding||binding->mCreateFunc!=creator||
                    !binding->mArchiveName||std::strcmp(binding->mArchiveName,"HalfGalaxySky")) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                SkyBindingFields fields;
                const auto skyStatus=inspectCommonSky(row,fields);
                OSReport("[native-stage-composition-sky] generation=%llu queue=%u owner=%p root=%p zone=%d table=%s row=%d l_id=%d creator=%p archive=%s status=%u failedField=%s sourceP=(%.9g,%.9g,%.9g) sourceR=(%.9g,%.9g,%.9g) sourceS=(%.9g,%.9g,%.9g) derived=ProjectionMapSky manualActor=0 beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),owner,&root,f.zone,f.tableName,f.row,f.placementId,f.creator,binding->mArchiveName,
                    unsigned(skyStatus),fields.failedField?fields.failedField:"(none)",fields.position[0],fields.position[1],fields.position[2],
                    fields.rotation[0],fields.rotation[1],fields.rotation[2],fields.scale[0],fields.scale[1],fields.scale[2]);
                if(skyStatus!=SkyBindingStatus::Qualified) {
                    f.reason=skyStatus==SkyBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                if(context.skyActors>=1){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.skyActors;
                continue;
            }
            if(!std::strcmp(set->mName,"SuperSpinDriver")) {
                if((phase!=Queue::CommonNormal&&phase!=Queue::ScenarioNormal)||owner!=&root||owner->mZoneID!=0||!MR::isEqualStringCase(f.tableName,"ObjInfo")) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                ScenarioSpinDriverProfile scenarioProfile;
                const int scenarioTuple=phase==Queue::ScenarioNormal?scenarioSpinDriverTupleIndex(row,scenarioProfile):-1;
                if(phase==Queue::ScenarioNormal&&!scenarioSpinDriverProvenance(*owner,row,scenarioProfile)) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(PlanetMapCreatorFunction::isRegisteredObj(set->mName)||creator!=MR::createSuperSpinDriverYellow||!binding||binding->mCreateFunc!=creator||
                    !binding->mArchiveName||std::strcmp(binding->mArchiveName,"SuperSpinDriver")) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                SpinBindingFields fields;const auto spinStatus=phase==Queue::ScenarioNormal?inspectScenarioSpin(row,fields):inspectCommonSpin(row,fields);
                OSReport("[native-stage-composition-spin-driver] generation=%llu zone=%d table=%s row=%d l_id=%d status=%u failedField=%s flight=%d path=%d camera=%d appear=%d message=%d beforeSort=1 beforeArchiveCallbacks=1 manualActor=0\n",
                    context.generation,f.zone,f.tableName,f.row,f.placementId,unsigned(spinStatus),fields.failedField?fields.failedField:"(none)",fields.flightTime,fields.pathId,fields.cameraId,fields.appear,fields.messageId);
                if(spinStatus!=SpinBindingStatus::Qualified){f.reason=spinStatus==SpinBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;refuse(f);return false;}
                if(phase==Queue::ScenarioNormal){
                    if(!claimScenarioSpinDriverCredit(context.scenarioSpinDrivers,context.scenarioSpinDriverMask,scenarioTuple)){
                        f.reason=Reason::InvalidQueue;refuse(f);return false;
                    }
                    OSReport("[native-stage-composition-scenario-spin-driver] generation=%llu queue=%u zone=%d row=%d l_id=%d tuple=%d sourceArray=F4 member=%s beforeSort=1 beforeArchiveCallbacks=1 manualActor=0\n",
                        context.generation,unsigned(phase),f.zone,f.row,f.placementId,scenarioTuple,scenarioProfile.member);
                }else if(context.spinDrivers>=2){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                if(context.spinDrivers>=6){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.spinDrivers;continue;
            }
            if(!std::strcmp(set->mName,"SwitchSynchronizerReverse")) {
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(PlanetMapCreatorFunction::isRegisteredObj(set->mName)||!binding||!binding->mName||
                   std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=creator||binding->mArchiveName) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                const bool rootRow=owner==&root&&f.zone==0&&f.row==2&&f.placementId==98;
                const bool holeRow=f.zone==6&&owner->_A8&&!std::strcmp(owner->_A8,"HoleSphere3Zone")&&f.row==23&&f.placementId==159;
                if(phase!=Queue::CommonNormal||!MR::isEqualStringCase(f.tableName,"ObjInfo")||(!rootRow&&!holeRow)) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                s32 switchA=-1,switchB=-1;
                bool fields=row.getValue<s32>("SW_A",&switchA)&&row.getValue<s32>("SW_B",&switchB)&&
                    switchA==(rootRow?41:13)&&switchB==(rootRow?40:12);
                const char* inactiveFields[]={"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7",
                    "SW_APPEAR","SW_DEAD","SW_AWAKE","SW_PARAM","CameraSetId","MessageId","CastId","ViewGroupId","ShapeModelNo",
                    "CommonPath_ID","ClippingGroupId","GroupId","DemoGroupId","MapParts_ID"};
                for(const char* key:inactiveFields){s32 value=0;fields=fields&&row.getValue<s32>(key,&value)&&value==-1;}
                const char* absentOrInactive[]={"FollowId","Priority","SW_SLEEP","MarioNo"};
                for(const char* key:absentOrInactive){s32 value=-1;row.getValue<s32>(key,&value);fields=fields&&value==-1;}
                const char* unitFields[]={"scale_x","scale_y","scale_z","ParamScale"};
                for(const char* key:unitFields){f32 value=0;fields=fields&&row.getValue<f32>(key,&value)&&value==1.0f;}
                if(!fields||switchA<0||switchA>=128||switchB<0||switchB>=128) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                if(context.switchSynchronizers>=2){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.switchSynchronizers;
                OSReport("[native-stage-composition-switch-synchronizer] generation=%llu zone=%d zoneName=%s table=%s row=%d l_id=%d creator=%p staticCreator=%p status=0 mode=Reverse switchA=%d switchB=%d namespace=local ownerZone=%d factoryArchiveNULL=1 nativeRegistration=DemoDirectorNameObj count=%u\n",
                    context.generation,f.zone,f.zoneName,f.tableName,f.row,f.placementId,f.creator,
                    reinterpret_cast<const void*>(binding->mCreateFunc),switchA,switchB,f.zone,context.switchSynchronizers);
                continue;
            }
            if(!std::strcmp(set->mName,"TimerSwitch")) {
                if(phase!=Queue::CommonNormal||f.zone!=6||!owner->_A8||std::strcmp(owner->_A8,"HoleSphere3Zone")||
                   !MR::isEqualStringCase(f.tableName,"ObjInfo")||!owner->mArchive) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(PlanetMapCreatorFunction::isRegisteredObj(set->mName)||!binding||!binding->mName||
                   std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=creator||binding->mArchiveName) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                bool commonTable=false;
                for(s32 n=0;n<owner->_EC.size();++n)commonTable|=&owner->_EC[n]==row.mInfo;
                const void* memberBuffer=owner->mArchive->getResource("/jmp/placement/common/objinfo");
                if(!commonTable||!memberBuffer||row.mInfo->mData!=memberBuffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                TimerSwitchBindingFields fields;const auto timerStatus=inspectTimerSwitch(*owner,row,fields);
                OSReport("[native-stage-composition-timer-switch] generation=%llu zone=%d zoneName=%s table=%s row=%d l_id=%d creator=%p staticCreator=%p status=%u failedField=%s tuple=%u timer=%d switchA=%d switchB=%d namespace=local factoryArchiveNULL=1 manualActor=0 beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,f.zone,f.zoneName,f.tableName,f.row,f.placementId,f.creator,
                    reinterpret_cast<const void*>(binding->mCreateFunc),unsigned(timerStatus),fields.failedField?fields.failedField:"(none)",
                    fields.tupleIndex,fields.timeLimit,fields.switchA,fields.switchB);
                if(timerStatus!=TimerSwitchBindingStatus::Qualified) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                if(fields.tupleIndex>=2||fields.expectedZone!=6||fields.placementId!=f.placementId||
                   fields.placementId!=(fields.tupleIndex==0?22:23)||f.row!=static_cast<s32>(fields.tupleIndex)||
                   fields.timeLimit!=90||fields.switchA!=(fields.tupleIndex==0?54:53)||fields.switchB!=(fields.tupleIndex==0?52:51)||
                   !fields.expectedMember||std::strcmp(fields.expectedMember,"/jmp/placement/common/objinfo")) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const unsigned bit=1u<<fields.tupleIndex;
                if(context.timerSwitchActors>=2||(context.timerSwitchTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.timerSwitchActors;context.timerSwitchTupleMask|=bit;
                continue;
            }
            if(!std::strcmp(set->mName,"Takobo")) {
                if(phase==Queue::ScenarioNormal){
                    if(!MR::isEqualStringCase(f.tableName,"ObjInfo")){
                        f.reason=Reason::MissingG2Binding;refuse(f);return false;
                    }
                    if(!preflightScenarioTakobo(root,*owner,row,creator,f))return false;
                    continue;
                }
                if(phase!=Queue::CommonNormal||owner!=&root||owner->mZoneID!=0||
                   !MR::isEqualStringCase(f.tableName,"ObjInfo")||f.row!=4||f.placementId!=160) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(PlanetMapCreatorFunction::isRegisteredObj(set->mName)||!binding||!binding->mName||
                   std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=creator||
                   !binding->mArchiveName||std::strcmp(binding->mArchiveName,"Takobo")) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                TakoboBindingFields fields;const auto takoboStatus=inspectCommonTakobo(row,fields);
                OSReport("[native-stage-composition-takobo] generation=%llu zone=%d table=%s row=%d l_id=%d creator=%p archive=%s status=%u failedField=%s args=(%d,%d,%d,%d,%d,%d,%d,%d) switchDead=%d manualActor=0 beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,f.zone,f.tableName,f.row,f.placementId,f.creator,binding->mArchiveName,
                    unsigned(takoboStatus),fields.failedField?fields.failedField:"(none)",
                    fields.args[0],fields.args[1],fields.args[2],fields.args[3],fields.args[4],fields.args[5],fields.args[6],fields.args[7],fields.switchDead);
                if(takoboStatus!=TakoboBindingStatus::Qualified) {
                    f.reason=takoboStatus==TakoboBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                if(context.takoboActors>=1){f.reason=Reason::InvalidQueue;refuse(f);return false;}
                ++context.takoboActors;
                continue;
            }
            if(!std::strcmp(set->mName,"Kuribo")) {
                if(phase!=Queue::ScenarioNormal||f.zone!=6||!owner->_A8||
                   std::strcmp(owner->_A8,"HoleSphere3Zone")||!MR::isEqualStringCase(f.tableName,"ObjInfo")) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                bool scenarioMember=false;
                for(s32 i=0;i<owner->_F4.size();++i)scenarioMember|=&owner->_F4[i]==row.mInfo;
                // Read this already-owned native archive only. No global StageDataHolder/ranges lookup.
                const void* layerC=owner->mArchive?owner->mArchive->getResource("/jmp/placement/layerc/objinfo"):nullptr;
                if(!scenarioMember||!layerC||row.mInfo->mData!=layerC) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(PlanetMapCreatorFunction::isRegisteredObj(set->mName)||!binding||!binding->mName||
                   std::strcmp(binding->mName,set->mName)||binding->mCreateFunc!=creator||
                   !binding->mArchiveName||std::strcmp(binding->mArchiveName,"Kuribo")) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                const int ids[]={59,90,100,102};
                const int slot=f.row-9;
                if(slot<0||slot>=4||f.placementId!=ids[slot]) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                KuriboBindingFields fields;const auto kuriboStatus=inspectScenarioKuribo(row,fields);
                OSReport("[native-stage-composition-kuribo] generation=%llu queue=%u zone=%d zoneName=%s table=%s row=%d l_id=%d returnedID=%d creator=%p archive=%s status=%u failedField=%s actualScenarioTable=1 actualLayerCBuffer=1 manualActor=0 beforeSort=1 beforeArchiveCallbacks=1\n",
                    context.generation,unsigned(phase),f.zone,f.zoneName,f.tableName,f.row,f.placementId,fields.placementId,
                    f.creator,binding->mArchiveName,unsigned(kuriboStatus),fields.failedField?fields.failedField:"(none)");
                if(kuriboStatus!=KuriboBindingStatus::Qualified) {
                    f.reason=kuriboStatus==KuriboBindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                const unsigned bit=1u<<slot;
                if(context.kuriboActors>=4||(context.kuriboTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.kuriboActors;context.kuriboTupleMask|=bit;
                continue;
            }
            if(!std::strcmp(set->mName,"Coin")) {
                if((phase!=Queue::CommonNormal&&phase!=Queue::ScenarioNormal)||
                   !MR::isEqualStringCase(f.tableName,"ObjInfo")) {
                    f.reason=Reason::MissingG2Binding;refuse(f);return false;
                }
                const auto* binding=NameObjFactory::getName2CreateFunc(set->mName,nullptr);
                if(PlanetMapCreatorFunction::isRegisteredObj(set->mName)||!binding||!binding->mName||
                   std::strcmp(binding->mName,"Coin")||binding->mCreateFunc!=MR::createDirectSetCoin||
                   binding->mCreateFunc!=creator||!binding->mArchiveName||std::strcmp(binding->mArchiveName,"Coin")) {
                    f.reason=Reason::UnknownCreator;refuse(f);return false;
                }
                NativeCompositionPlacedCoin::BindingFields fields;
                const auto coinStatus=NativeCompositionPlacedCoin::inspect(*owner,row,fields);
                OSReport("[native-stage-composition-placed-coin] generation=%llu queue=%u zone=%d zoneName=%s table=%s row=%d l_id=%d returnedID=%d tuple=%u expectedZone=%d member=%s status=%u poseArg=%d failedField=%s creator=%p beforeSort=1 beforeArchiveCallbacks=1 selfHostNotPool=1\n",
                    context.generation,unsigned(phase),f.zone,f.zoneName,f.tableName,f.row,f.placementId,
                    fields.placementId,fields.tupleIndex,fields.expectedZone,fields.expectedMember?fields.expectedMember:"(none)",
                    unsigned(coinStatus),fields.poseArgument,fields.failedField?fields.failedField:"(none)",f.creator);
                if(coinStatus!=NativeCompositionPlacedCoin::BindingStatus::Qualified) {
                    f.reason=coinStatus==NativeCompositionPlacedCoin::BindingStatus::MissingResource?Reason::MissingResource:Reason::MissingG2Binding;
                    refuse(f);return false;
                }
                if(fields.tupleIndex>=31||fields.expectedZone!=f.zone||fields.placementId!=f.placementId||
                   fields.commonInitialization!=(phase==Queue::CommonNormal)||!fields.expectedMember||!owner->mArchive) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                bool tableMember=false;
                if(fields.commonInitialization) {
                    for(s32 n=0;n<owner->_EC.size();++n)tableMember|=&owner->_EC[n]==row.mInfo;
                } else {
                    for(s32 n=0;n<owner->_F4.size();++n)tableMember|=&owner->_F4[n]==row.mInfo;
                }
                char memberPath[128];const int pathSize=std::snprintf(memberPath,sizeof(memberPath),"%s%s",
                    fields.expectedMember[0]=='/'?"":"/",fields.expectedMember);
                if(!tableMember||pathSize<=0||pathSize>=static_cast<int>(sizeof(memberPath))) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const void* memberBuffer=owner->mArchive->getResource(memberPath);
                if(!memberBuffer||row.mInfo->mData!=memberBuffer) {
                    f.reason=Reason::OwnerMismatch;refuse(f);return false;
                }
                const unsigned bit=1u<<fields.tupleIndex;
                if(context.placedCoinActors>=31||(context.placedCoinTupleMask&bit)) {
                    f.reason=Reason::InvalidQueue;refuse(f);return false;
                }
                ++context.placedCoinActors;context.placedCoinTupleMask|=bit;
                continue;
            }
            if(admittedGravity(set->mName,creator,row))continue;
            // Other existing consumers have per-actor before-init bindings. Native factory presence alone
            // does not bind Coin hosts, Kuribo Profile, G2 map/area services or resource contracts here.
            if(!std::strcmp(set->mName,"Coin")||!std::strcmp(set->mName,"Kuribo")||!std::strcmp(set->mName,"EarthenPipe")||!std::strcmp(set->mName,"Mario"))
                f.reason=Reason::MissingG2Binding;
            else f.reason=Reason::UnqualifiedG2Creator;
            refuse(f);return false;
        }
    }
    if(context.queueCount>=5){f.reason=Reason::InvalidQueue;refuse(f);return false;}
    context.queues[context.queueCount++]=&queue;return true;
}
}
bool requested(){
    if(gV1SceneOrdinaire)return false;
    const char* value=std::getenv("PETARI_NATIVE_ORIGINAL_STAGE_COMPOSITION");if(!value)return false;
    if(std::strcmp(value,"1"))OSPanic(__FILE__,__LINE__,"original stage composition opt-in must be exact1 or absent");
    return true;
}
Status begin(SceneDataInitializer& owner,unsigned long long generation){
    if(!requested())return Status::Inactive;
    if(context.initializer&&context.state!=Status::Invalidated&&std::getenv("PETARI_V1")&&generation>context.generation){
        std::fprintf(stderr,"[v1] composition perimee remplacee : etat %u, initialiseur %p, nouveau %p\n",unsigned(context.state),(void*)context.initializer,(void*)&owner);
        context.state=Status::Invalidated;}
    if(context.initializer&&context.state!=Status::Invalidated){Failure f;f.reason=Reason::OwnerMismatch;refuse(f);return Status::Refused;}
    const auto previous=context.generation;context.ownerThread=nullptr;context={};context.initializer=&owner;context.generation=generation;
    const char* manual[]={"PETARI_NATIVE_MARIO_ORIGINAL_TERRAIN","PETARI_NATIVE_MARIO_PIPE","PETARI_NATIVE_MARIO_SKY",
        "PETARI_NATIVE_MARIO_COIN","PETARI_NATIVE_MARIO_COIN_COLLECT","PETARI_NATIVE_ORIGINAL_KURIBO","PETARI_NATIVE_MARIO_RESTART_TEST"};
    bool profile=exact("PETARI_NATIVE_MARIO_FIXTURE","1")&&exact("PETARI_SMOKE_BACKGROUND","0")&&!std::getenv("PETARI_SMOKE");
    for(const char* key:manual)if(std::getenv(key))profile=false;
    if(!profile||!NativeMarioFixture::enabled()||std::strcmp(MR::getCurrentStageName(),"IslandFleetGalaxy")||MR::getCurrentScenarioNo()!=1){
        Failure f;f.reason=Reason::ProfileMismatch;refuse(f);return context.state;}
    if(!generation||generation<=previous){Failure f;f.reason=Reason::GenerationMismatch;refuse(f);return context.state;}
    if(!MR::isExistSceneObj(SceneObj_SceneDataInitializer)||MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer)!=&owner){
        Failure f;f.reason=Reason::OwnerMismatch;refuse(f);return context.state;}
    context.ownerThread=OSGetCurrentThread();
    context.threadState.origin=OSGetCurrentThread();context.threadState.phase=NativeCompositionThreadPolicy::Phase::Initializing;
    if(!context.ownerThread){Failure f;f.reason=Reason::OwnerMismatch;refuse(f);return context.state;}
    context.state=Status::Prepared;
    OSReport("[native-stage-composition-begin] generation=%llu initializer=%p stage=%s scenario=%d engineOnly=1\n",generation,&owner,MR::getCurrentStageName(),MR::getCurrentScenarioNo());
    return context.state;
}
Status status(const SceneDataInitializer& owner,unsigned long long generation){
    return context.initializer==&owner&&context.generation==generation?context.state:Status::Refused;
}
bool readFirstFailure(const SceneDataInitializer& owner,unsigned long long generation,Failure& out){
    if(context.initializer!=&owner||context.generation!=generation||context.state!=Status::Refused||!context.hasFailure)return false;
    out=context.failure;return true;
}
void invalidate(const SceneDataInitializer& owner,unsigned long long generation){
    if(context.initializer==&owner&&context.generation==generation){
        if(!sourceDofRendererEmpty(context.dofRenderer)&&(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()))
            OSPanic(__FILE__,__LINE__,"DOF renderer retirement outside actual owner thread");
        invalidateScenarioTakoboRecord(); // POD/typed Producer retirement before token or heap retirement.
        if(context.followTouch||context.pendingFollowParent!=-1)OSPanic(__FILE__,__LINE__,"Follow retirement during source operation");
        for(auto& p:context.followParents)if(p.actor){
            if(context.ownerThread!=OSGetCurrentThread())OSPanic(__FILE__,__LINE__,"Follow retirement outside owner thread");
            for(auto& c:p.children)if(!SourceFollowPolicy::retire(c.policy))OSPanic(__FILE__,__LINE__,"Follow child touch retirement");
            p.state=FollowParentState::Retired; // Keep matching pointer tombstones, no live lease or SDK borrow.
        }
        for(auto& a:context.sourceAsteroid)if(a.actor){
            if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()||a.allocatingParameters)
                OSPanic(__FILE__,__LINE__,"AsteroidB POD retirement outside actual owner thread/phase");
            a.state=AsteroidRecordState::Retired; // Identity tombstones before scene heap release, no SDK/lease/arena read.
        }
        for(auto& air:context.sourceAir)air=AirRecord{};
        context.dofRenderer=SourceDofRendererRecord{}; // Matching POD only, before area/heap/messages retirement; no active lease or SDK borrow.
        if(!depthRecordEmpty(context.depthAreaRecord)&&(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()))
            OSPanic(__FILE__,__LINE__,"DepthOfFieldArea retirement outside actual owner thread");
        context.depthAreaRecord=DepthOfFieldAreaRecord{}; // Matching POD retirement only; no live Avatar/messages lease or area borrow.
        if(!deathRecordEmpty(context.deathAreaRecord)&&(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()))
            OSPanic(__FILE__,__LINE__,"DeathArea retirement outside actual owner thread");
        context.deathAreaRecord=DeathAreaRecord{}; // Matching POD retirement only; no active lease or SDK area borrow.
        if(context.messagePriorityCount&&(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()))
            OSPanic(__FILE__,__LINE__,"MessageArea Priority retirement outside owner thread");
        for(auto& record:context.messagePriorityRecords)record={};context.messagePriorityCount=0;
        if(context.creatingSwingWatcher)OSPanic(__FILE__,__LINE__,"Swing watcher invalidation during construction");
        if(context.swingWatcher){
            if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread())OSPanic(__FILE__,__LINE__,"Swing watcher invalidation outside scene thread");
            invalidateSourceSwingActionWatcher(*context.swingWatcher);context.swingWatcher=nullptr;
        }
        if(context.coinFollow){
            if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread())OSPanic(__FILE__,__LINE__,"Follow invalidation outside its scene thread");
            invalidateSourceCoinFollowPass(*context.coinFollow);context.coinFollow=nullptr;
        }
        context.pipeMessages={};
        if(context.supportPlay){context.supportPlay->invalidate();context.supportPlay=nullptr;}
        context.supportMessages={};
        context.state=Status::Invalidated;context.hasFailure=false;context.failure={};
        for(auto& queue:context.queues)queue=nullptr;context.queueCount=0;
        if(context.threadState.phase==NativeCompositionThreadPolicy::Phase::Retiring){
            sourceThreadNeed(NativeCompositionThreadPolicy::retired(context.threadState,OSGetCurrentThread()),"retirement commit thread");
            NativeMarioFixture::publishCompositionThreadPoint(*context.threadScene,NativeCompositionThreadInternal::Point::Retired);
        }
    }
}
bool qualifyCommon(StageDataHolder& root,PlacementInfoOrdered& high,PlacementInfoOrdered& normal){
    if(context.state!=Status::Prepared){Failure f;f.reason=Reason::OwnerMismatch;refuse(f);return false;}
    if(!qualifyQueue(root,high,Queue::CommonHigh)||!qualifyQueue(root,normal,Queue::CommonNormal))return false;
    context.state=Status::CommonAdmitted;return true;
}
bool qualifyScenario(StageDataHolder& root,PlacementInfoOrdered& high,PlacementInfoOrdered& normal,PlacementInfoOrdered& deferred){
    if(context.state!=Status::CommonAdmitted){Failure f;f.reason=Reason::OwnerMismatch;refuse(f);return false;}
    if(!qualifyQueue(root,high,Queue::ScenarioHigh)||!qualifyQueue(root,normal,Queue::ScenarioNormal)||!qualifyQueue(root,deferred,Queue::Deferred))return false;
    if(diagPlacement()){context.scenarioTakoboDataOnly=true;return true;}
    if(context.scenarioTakoboDataOnly||!scenarioTakoboPendingSet(true)||!scenarioOtherDataCountsComplete()) {
        Failure f;f.reason=Reason::InvalidQueue;refuse(f);return false;
    }
    context.scenarioTakoboDataOnly=true;return true; // Global remains CommonAdmitted until real post-message binding.
}
void requireQueueEffect(const PlacementInfoOrdered& queue,bool placement){
    if(placement)requirePlacement(); // Bound actual message lifecycle before any queue placement effect.
    bool known=false;for(unsigned i=0;i<context.queueCount;++i)known|=context.queues[i]==&queue;
    const bool phase=context.state==Status::ScenarioAdmitted||(!placement&&context.state==Status::CommonAdmitted);
    if(!known||!phase)OSPanic(__FILE__,__LINE__,"composition queue effect outside its exact admitted owner/phase: queue=%p placement=%d status=%u",&queue,placement,unsigned(context.state));
}
void requireFileLoad(bool scenario){
    if(scenario&&context.state==Status::CommonAdmitted){
        if(!context.initializer||!context.generation)
            OSPanic(__FILE__,__LINE__,"scenario data-only archive request without actual SDI/generation");
        requireSourceScenarioTakoboDataOnlyPhase(*context.initializer,context.generation);return;
    }
    const bool admitted=context.state==Status::ScenarioAdmitted||(!scenario&&context.state==Status::CommonAdmitted);
    if(!admitted)OSPanic(__FILE__,__LINE__,"composition actor resource request before native phase preflight status=%u",unsigned(context.state));
}
void requirePlacement(){
    if(context.state!=Status::ScenarioAdmitted)OSPanic(__FILE__,__LINE__,"composition actor placement before native phase preflight status=%u",unsigned(context.state));
    requireScenarioTakoboBoundEffects();
}
}

namespace NativeOriginalStageComposition {
SupportPlayOwner& requireSourceSupportPlayOwner(){
    requirePlacement();
    if(!sourceSupportInputPhaseValid())OSPanic(__FILE__,__LINE__,"SupportPlay creation outside actual SDI owner thread/phase");
    if(!context.initializer||!context.generation||!MR::isExistSceneObj(SceneObj_SceneDataInitializer)||
       MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer)!=context.initializer)
        OSPanic(__FILE__,__LINE__,"SupportPlay requires actual published SDI owner/generation");
    if(!context.supportPlay){
        auto* objects=MR::getGameSystemObjHolder();auto* messages=objects?objects->mMessageHolder:nullptr;
        NativeSceneMessages::SceneToken token;
        if(!messages||NativeSceneMessages::sceneToken(*messages,token)!=NativeSceneMessages::Status::Ok||!token.epoch)
            OSPanic(__FILE__,__LINE__,"SupportPlay requires the actual initialized message lifetime");
        auto* staged=new SupportPlayOwner(*context.initializer,context.generation);
        staged->initWithoutIter(); // Entire group64 + Guidance/Icon initialization, never a reduced pseudo owner.
        context.supportMessages=token;context.supportPlay=staged;staged->publish(); // Publication only after source init returned.
    }
    return *context.supportPlay;
}
bool sourceSupportBindingMatches(const SupportPlayOwner& owner,const SceneDataInitializer& initializer,unsigned long long generation){
    // Validate this POD identity first; no borrowed group/UI/actor/File dereference on stale bindings.
    if(context.supportPlay!=&owner||context.initializer!=&initializer||context.generation!=generation||!generation||context.state!=Status::ScenarioAdmitted||!context.ownerThread||context.ownerThread!=OSGetCurrentThread())return false;
    if(!MR::isExistSceneObj(SceneObj_SceneDataInitializer)||MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer)!=&initializer)return false;
    NativeSceneMessages::SceneToken current;auto* objects=MR::getGameSystemObjHolder();
    return objects&&objects->mMessageHolder&&context.supportMessages.owner==objects->mMessageHolder&&
        NativeSceneMessages::sceneToken(*objects->mMessageHolder,current)==NativeSceneMessages::Status::Ok&&current.epoch==context.supportMessages.epoch;

}
}

namespace NativeOriginalStageComposition {
bool sourceSupportBorrowValid(const SupportPlayOwner* owner,const NativeSceneMessages::SceneToken& token){
    // No dereference of owner or a possibly freed File. Message epoch is NOT the stage generation.
    if(!owner||context.supportPlay!=owner||!context.initializer||!context.generation||context.state!=Status::ScenarioAdmitted||
       !context.ownerThread||context.ownerThread!=OSGetCurrentThread()||
       !token.owner||!token.epoch||token.owner!=context.supportMessages.owner||token.epoch!=context.supportMessages.epoch)return false;
    if(!MR::isExistSceneObj(SceneObj_SceneDataInitializer)||MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer)!=context.initializer)return false;
    auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken current;
    return objects&&objects->mMessageHolder==token.owner&&NativeSceneMessages::sceneToken(*objects->mMessageHolder,current)==NativeSceneMessages::Status::Ok&&current.epoch==token.epoch;
}
}

namespace NativeOriginalStageComposition {
bool sourceSupportInputPhaseValid(){
    if(!requested()||!context.ownerThread||context.ownerThread!=OSGetCurrentThread())return false;
    if(!context.initializer||!context.generation||!NativeCompositionThreadPolicy::live(context.threadState.phase))return false;
    if(context.state!=Status::Prepared&&context.state!=Status::CommonAdmitted&&context.state!=Status::ScenarioAdmitted)return false;
    return MR::isExistSceneObj(SceneObj_SceneDataInitializer)&&MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer)==context.initializer;
}
}

namespace NativeOriginalStageComposition {
EarthenPipeSceneBinding requireEarthenPipeScene(){
    if(!sourceSupportInputPhaseValid())OSPanic(__FILE__,__LINE__,"Pipe scene outside actual SDI owner thread/phase");
    requirePlacement();
    const auto life=NativeMarioFixture::observeLifecycle();
    if(!life.stable||!life.generation||life.generation!=context.generation)OSPanic(__FILE__,__LINE__,"Pipe scene generation mismatch before owner borrow");
    auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken token;
    if(!objects||!objects->mMessageHolder||NativeSceneMessages::sceneToken(*objects->mMessageHolder,token)!=NativeSceneMessages::Status::Ok||!token.epoch)
        OSPanic(__FILE__,__LINE__,"Pipe requires actual initialized scene-message lifetime");
    if(context.pipeMessages.owner&&(context.pipeMessages.owner!=token.owner||context.pipeMessages.epoch!=token.epoch))
        OSPanic(__FILE__,__LINE__,"Pipe scene message lifetime changed within generation");
    context.pipeMessages=token;
    return {context.initializer,context.generation,token};
}
bool earthenPipeSceneCurrent(const EarthenPipeSceneBinding& binding){
    // POD identities and phase/thread first; never dereference a stale owner/token/File/Follow.
    if(!binding.initializer||!binding.generation||!binding.messages.owner||!binding.messages.epoch||
       context.initializer!=binding.initializer||context.generation!=binding.generation||context.state!=Status::ScenarioAdmitted||
       !context.ownerThread||context.ownerThread!=OSGetCurrentThread()||
       context.pipeMessages.owner!=binding.messages.owner||context.pipeMessages.epoch!=binding.messages.epoch)return false;
    if(!sourceSupportInputPhaseValid())return false;
    const auto life=NativeMarioFixture::observeLifecycle();if(!life.stable||life.generation!=binding.generation)return false;
    auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken actual;
    return objects&&objects->mMessageHolder==binding.messages.owner&&
        NativeSceneMessages::sceneToken(*objects->mMessageHolder,actual)==NativeSceneMessages::Status::Ok&&actual.epoch==binding.messages.epoch;
}
void ensureSourceCoinFollowPass(){
    const auto binding=requireEarthenPipeScene();
    if(!context.coinFollow){auto* staged=createSourceCoinFollowPass(binding);context.coinFollow=staged;}
    // No seed/reset, Mario getter or manual Services here. Source initAfterPlacement will run once.
}
bool sourceCoinFollowPassReady(const EarthenPipeSceneBinding& binding){
    if(!earthenPipeSceneCurrent(binding)||!context.coinFollow)return false;
    return initializedSourceCoinFollowPass(*context.coinFollow);
}
void pauseSourceCoinFollowPass(const EarthenPipeSceneBinding& binding){
    if(!earthenPipeSceneCurrent(binding)||!context.coinFollow)OSPanic(__FILE__,__LINE__,"Pipe pause requires actual Follow owner/lifetime");
    pauseActualSourceCoinFollowPass(*context.coinFollow);
}
void resumeAndClearSourceCoinFollowPass(const EarthenPipeSceneBinding& binding){
    if(!earthenPipeSceneCurrent(binding)||!context.coinFollow)OSPanic(__FILE__,__LINE__,"Pipe resume/clear requires actual Follow owner/lifetime");
    resumeAndClearActualSourceCoinFollowPass(*context.coinFollow);
}
}

namespace NativeOriginalStageComposition {
void ensureSourceSwingActionWatcher(){
    const auto binding=requireEarthenPipeScene();
    if(context.creatingSwingWatcher)OSPanic(__FILE__,__LINE__,"Recursive source SwingActionWatcher creation");
    if(context.swingWatcher){
        if(!sourceSwingActionWatcherCurrent(context.swingWatcher,binding))
            OSPanic(__FILE__,__LINE__,"Swing watcher owner changed within live scene");
        return;
    }
    context.creatingSwingWatcher=true;
    auto* staged=createSourceSwingActionWatcher(binding); // Ctor connects MapObj; no Mario borrow.
    if(!staged||!earthenPipeSceneCurrent(binding))
        OSPanic(__FILE__,__LINE__,"Swing watcher construction lost actual scene lifetime");
    context.swingWatcher=staged;context.creatingSwingWatcher=false; // Publish after full ctor/initWithoutIter.
}
bool sourceSwingActionWatcherCurrent(const SourceSwingActionWatcher* owner,const EarthenPipeSceneBinding& binding){
    // Compare POD identities before any owner/SDK borrow. Message epoch is separate from generation.
    if(!owner||context.creatingSwingWatcher||context.swingWatcher!=owner)return false;
    return earthenPipeSceneCurrent(binding);
}
bool sourceSwingActionWatcherRetiring(const SourceSwingActionWatcher* owner,const EarthenPipeSceneBinding& binding){
    // Teardown identity only. Avatar/messages may already be invalidated.
    // No owner fields, SDK owners, live token API or placement/lifecycle query.
    if(!owner||context.creatingSwingWatcher||context.swingWatcher!=owner||
       !binding.initializer||!binding.generation||
       context.initializer!=binding.initializer||context.generation!=binding.generation||
       context.state!=Status::ScenarioAdmitted||
       !context.ownerThread||context.ownerThread!=OSGetCurrentThread()||
       !binding.messages.owner||!binding.messages.epoch||
       context.pipeMessages.owner!=binding.messages.owner||context.pipeMessages.epoch!=binding.messages.epoch)
        return false;
    return true;
}
bool sourceSwingActionPulse(const EarthenPipeSceneBinding& binding){
    if(!sourceSwingActionWatcherCurrent(context.swingWatcher,binding))
        OSPanic(__FILE__,__LINE__,"Swing pulse requires actual shared watcher and current scene");
    return queryActualSourceSwingActionWatcher(*context.swingWatcher); // Read only; never tick here.
}
}

namespace NativeOriginalStageComposition {
void registerSourceMessageAreaPriority(AreaObj& area,const JMapInfoIter& row,int priority){
    const auto binding=requireEarthenPipeScene(); // Real SDI/thread/generation/message fences before SDK/iter/actor.
    auto* root=context.initializer->mDataHolder;
    if(!root||root->mZoneID!=0||!root->_A8||std::strcmp(root->_A8,"IslandFleetGalaxy")||!row.isValid())
        OSPanic(__FILE__,__LINE__,"MessageArea Priority requires actual root and row");
    const auto* owner=ownerFor(*root,row.mInfo);
    if(!owner||!area.mName||std::strcmp(area.mName,"MessageArea")||
       context.messageAreas!=9||context.scenarioMessageMask!=3u)
        OSPanic(__FILE__,__LINE__,"MessageArea Priority lacks preflight/actual actor");
    unsigned profile=~0u;
    ScenarioMessageAreaProfile scenario;
    const int scenarioTuple=scenarioMessageAreaTupleIndex(row,scenario);
    if(scenarioTuple>=0&&scenarioMessageProvenance(*owner,row,scenario))profile=7u+static_cast<unsigned>(scenarioTuple);
    else {const int common=commonMessageProfile(*owner,row);if(common>=0)profile=static_cast<unsigned>(common);}
    int actualPriority=-1;
    if(profile>=9||!row.getValue<s32>("Priority",&actualPriority)||actualPriority!=priority)
        OSPanic(__FILE__,__LINE__,"MessageArea Priority mismatched original profile/value");
    MessagePriorityRecord record{&area,row.mInfo,row.mIndex,profile,actualPriority,binding};
    if(!messagePriorityCanRegister(context.messagePriorityRecords,context.messagePriorityCount,record))
        OSPanic(__FILE__,__LINE__,"MessageArea Priority duplicate actor/iter/profile or surplus");
    context.messagePriorityRecords[context.messagePriorityCount++]=record;
}
bool sourceMessageAreaPriority(const AreaObj* area,int& priority){
    priority=-1;
    if(!context.initializer||!context.generation||context.state!=Status::ScenarioAdmitted||
       !context.ownerThread||context.ownerThread!=OSGetCurrentThread())return false;
    const int index=messagePriorityRecordIndex(context.messagePriorityRecords,context.messagePriorityCount,area);
    if(index<0)return false;
    const auto& record=context.messagePriorityRecords[index]; // Context-owned POD; no actor dereference.
    if(!earthenPipeSceneCurrent(record.binding))return false;
    priority=record.priority;return true;
}
}

namespace NativeOriginalStageComposition {
void beginSourceDeathArea(AreaObj& area,const JMapInfoIter& row){
    const auto scene=requireEarthenPipeScene(); // Actual placement scene/thread/gen/epoch before all SDK/iter/area reads.
    auto* root=context.initializer->mDataHolder;
    if(context.deathAreas!=1||!root||root->mZoneID!=0||!root->_A8||std::strcmp(root->_A8,"IslandFleetGalaxy")||!row.isValid())
        OSPanic(__FILE__,__LINE__,"DeathArea begin lacks actual admitted scene/tuple credit");
    const auto* owner=ownerFor(*root,row.mInfo);ScenarioDeathAreaProfile profile;
    if(!owner||scenarioDeathAreaTupleIndex(row,profile)!=0||!deathAreaProvenance(*owner,row,profile))
        OSPanic(__FILE__,__LINE__,"DeathArea begin differs from actual original owner/member/row");
    DeathAreaRecord staged{&area,row.mInfo,row.mIndex,scene,DeathAreaStage::Initializing};
    if(!deathRecordCanBegin(context.deathAreaRecord,staged))
        OSPanic(__FILE__,__LINE__,"DeathArea duplicate/partial/foreign begin");
    if(!area.mName||std::strcmp(area.mName,"DeathArea"))
        OSPanic(__FILE__,__LINE__,"DeathArea begin actor has a foreign native name");
    context.deathAreaRecord=staged; // Before native base init/form/entry. No Avatar or Mario access here.
}
void finishSourceDeathArea(const AreaObj& area){
    auto& record=context.deathAreaRecord;
    if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()||context.state!=Status::ScenarioAdmitted||
       context.deathAreas!=1||!deathRecordMatches(record,&area,DeathAreaStage::Initializing)||
       !earthenPipeSceneCurrent(record.scene))
        OSPanic(__FILE__,__LINE__,"DeathArea finish requires actual Initializing identity and live scene");
    if(!deathCoreQualified(area))
        OSPanic(__FILE__,__LINE__,"DeathArea finish native form/args/switches not qualified");
    auto* manager=actualDeathManager();
    if(!manager||!manager->mName||std::strcmp(manager->mName,"DeathArea")||manager->_18!=64||
       manager->getNumAreaObj()!=1||manager->getAreaObj(0)!=&area)
        OSPanic(__FILE__,__LINE__,"DeathArea native manager must contain the actual single initialized actor");
    record.stage=DeathAreaStage::Ready; // Native base init and connect have returned; no volume/player query.
}
void requireSourceDeathAreaCurrent(const AreaObj* area){
    const auto& record=context.deathAreaRecord;
    if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()||context.state!=Status::ScenarioAdmitted||
       context.deathAreas!=1||!deathRecordMatches(record,area,DeathAreaStage::Ready)||
       !earthenPipeSceneCurrent(record.scene))
        OSPanic(__FILE__,__LINE__,"DeathArea runtime foreign/partial/stale scene identity");
    // Only after all POD/scene/thread/gen/epoch fences may the actual instance fields be borrowed.
    if(!deathCoreQualified(*area))
        OSPanic(__FILE__,__LINE__,"DeathArea runtime native instance profile changed");
}
}

namespace NativeOriginalStageComposition {
void beginSourceDepthOfFieldArea(AreaObj& area,const JMapInfoIter& row){
    const auto scene=requireEarthenPipeScene(); // Actual placement scene/thread/gen/epoch before all SDK/iter/area reads.
    auto* root=context.initializer->mDataHolder;
    if(context.depthAreas!=1||!root||root->mZoneID!=0||!root->_A8||std::strcmp(root->_A8,"IslandFleetGalaxy")||!row.isValid())
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea begin lacks actual admitted scene/tuple credit");
    const auto* owner=ownerFor(*root,row.mInfo);ScenarioDepthOfFieldAreaProfile profile;
    if(!owner||scenarioDepthOfFieldAreaTupleIndex(row,profile)!=0||!depthAreaProvenance(*owner,row,profile))
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea begin differs from actual original owner/member/row");
    DepthOfFieldAreaRecord staged{&area,row.mInfo,row.mIndex,scene,DepthOfFieldAreaStage::Initializing};
    if(!depthRecordCanBegin(context.depthAreaRecord,staged))
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea duplicate/partial/foreign begin");
    if(!area.mName||std::strcmp(area.mName,"DepthOfFieldArea"))
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea begin actor has a foreign native name");
    context.depthAreaRecord=staged; // Before native base init/form/entry. No Avatar or Mario access here.
}
void finishSourceDepthOfFieldArea(const AreaObj& area){
    auto& record=context.depthAreaRecord;
    if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()||context.state!=Status::ScenarioAdmitted||
       context.depthAreas!=1||!depthRecordMatches(record,&area,DepthOfFieldAreaStage::Initializing)||
       !earthenPipeSceneCurrent(record.scene))
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea finish requires actual Initializing identity and live scene");
    if(!depthCoreQualified(area))
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea finish native form/args/switches not qualified");
    auto* manager=actualDepthManager();
    if(!manager||!manager->mName||std::strcmp(manager->mName,"ImageEffectArea")||manager->_18!=32||
       manager->getNumAreaObj()!=1||manager->getAreaObj(0)!=&area)
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea native manager must contain the actual single initialized actor");
    requireDofAreaAuthority(&area,DepthOfFieldAreaStage::Initializing);
    requireDofRendererWitness(&area,SourceDofRendererStage::Ready); // Actual slot/resource/textures before Area Ready, without circular Ready-area query.
    record.stage=DepthOfFieldAreaStage::Ready; // Native base init/createBlur/sync and actual renderer publication have returned.
}
void requireSourceDepthOfFieldAreaCurrent(const AreaObj* area){
    const auto& record=context.depthAreaRecord;
    if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()||context.state!=Status::ScenarioAdmitted||
       context.depthAreas!=1||!depthRecordMatches(record,area,DepthOfFieldAreaStage::Ready)||
       !earthenPipeSceneCurrent(record.scene))
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea runtime foreign/partial/stale scene identity");
    // Only after all POD/scene/thread/gen/epoch fences may the actual instance fields be borrowed.
    if(!depthCoreQualified(*area))
        OSPanic(__FILE__,__LINE__,"DepthOfFieldArea runtime native instance profile changed");
}
}

namespace NativeOriginalStageComposition {
void beginSourceDepthOfFieldRendererCreation(const AreaObj& area) {
    requireDofAreaAuthority(&area,DepthOfFieldAreaStage::Initializing);
    if(!sourceDofRendererEmpty(context.dofRenderer)||MR::isExistSceneObj(SceneObj_DepthOfFieldBlur))
        OSPanic(__FILE__,__LINE__,"DOF renderer creation requires an empty attachment and absent genuine named slot");
    context.dofRenderer.area=&area;
    context.dofRenderer.stage=SourceDofRendererStage::Permitted;
}
SourceDofRendererRecord& requireSourceDepthOfFieldRendererConstruction(DepthOfFieldBlur& blur) {
    auto& r=context.dofRenderer;
    requireDofAreaAuthority(r.area,DepthOfFieldAreaStage::Initializing);
    if(sourceDofRendererPermitted(r,r.area)) {
        // Called from the true constructor's base initializer expression. &blur is opaque: no field/vtable/SDK access.
        r.blur=&blur;r.stage=SourceDofRendererStage::Constructing;
    } else if(!sourceDofRendererConstructing(r,r.area,&blur)) {
        OSPanic(__FILE__,__LINE__,"DOF renderer constructor is foreign, reopened, or outside its one real permit");
    }
    return r;
}
SourceDofRendererRecord& requireSourceDepthOfFieldResourceConstruction(ImageEffectResource& resource) {
    auto& r=context.dofRenderer;
    requireDofAreaAuthority(r.area,DepthOfFieldAreaStage::Initializing);
    if(!sourceDofRendererConstructing(r,r.area,r.blur))
        OSPanic(__FILE__,__LINE__,"DOF native resource construction lacks its actual captured blur constructor");
    if(actualDofResource()!=&resource||(r.resource&&r.resource!=&resource))
        OSPanic(__FILE__,__LINE__,"DOF native resource is foreign to the actual published holder");
    auto* root=context.initializer->mDataHolder; // Binding already current; exact real stage before profile-specific RGBA8.
    if(!root||root->mZoneID!=0||!root->_A8||std::strcmp(root->_A8,"IslandFleetGalaxy"))
        OSPanic(__FILE__,__LINE__,"DOF source texture format requires the actual original IslandFleetGalaxy root");
    r.resource=&resource;
    return r;
}
void finishSourceDepthOfFieldRendererCreation(const AreaObj& area) {
    requireDofAreaAuthority(&area,DepthOfFieldAreaStage::Initializing);
    requireDofRendererWitness(&area,SourceDofRendererStage::Constructing);
    context.dofRenderer.stage=SourceDofRendererStage::Ready; // Genuine MR creation has returned and published the named slot.
}
const SourceDofRendererRecord& requireSourceDepthOfFieldRendererCurrent(const DepthOfFieldBlur* blur) {
    const auto& r=context.dofRenderer;
    if(!blur||r.blur!=blur||r.stage!=SourceDofRendererStage::Ready)
        OSPanic(__FILE__,__LINE__,"DOF renderer caller is null, foreign, partial, or stale before caller borrow");
    requireDofAreaAuthority(r.area,DepthOfFieldAreaStage::Ready);
    requireSourceDepthOfFieldAreaCurrent(r.area);
    requireDofRendererWitness(r.area,SourceDofRendererStage::Ready);
    return r;
}
const SourceDofRendererRecord& currentSourceDepthOfFieldRenderer() {
    return requireSourceDepthOfFieldRendererCurrent(context.dofRenderer.blur);
}
void setSourceDepthOfFieldGradientIndex(const AreaObj& area,int index) {
    requireSourceDepthOfFieldAreaCurrent(&area);
    const auto& r=currentSourceDepthOfFieldRenderer();
    if(r.area!=&area||index!=-1||area.mObjArg4!=index)
        OSPanic(__FILE__,__LINE__,"DOF gradient argument differs from the actual qualified source area");
    context.dofRenderer.gradientIndex=index; // Only after real area and renderer witnesses; no additional profile admitted.
}
}

namespace NativeOriginalStageComposition {
void requireSourceDreamerMissScene() {
    const auto binding=requireEarthenPipeScene(); // Actual Context phase/thread/generation/message authority before SDK borrows.
    if(context.dreamerDeadCountAreas!=1||!earthenPipeSceneCurrent(binding))
        OSPanic(__FILE__,__LINE__,"Dreamer miss requires the exact current scenario area credit and scene authority");
    const auto life=NativeMarioFixture::observeLifecycle();
    if(!life.stable||life.generation!=binding.generation||!life.actorPresent||!life.init2Returned||!life.startReturned||
       (life.phase!=NativeMarioFixture::LifecyclePhase::Started&&life.phase!=NativeMarioFixture::LifecyclePhase::Controlled))
        OSPanic(__FILE__,__LINE__,"Dreamer miss requires real completed placement and started native lifecycle");
    if(NativeCompositionAvatarBoundary::isPlayerElementModeYoshi())
        OSPanic(__FILE__,__LINE__,"Dreamer miss does not admit positive Yoshi element mode");
    const auto* root=context.initializer->mDataHolder;
    const char* stage=MR::getCurrentStageName();
    if(!root||root->mZoneID!=0||!root->_A8||std::strcmp(root->_A8,"IslandFleetGalaxy")||
       !stage||std::strcmp(stage,root->_A8)||MR::getCurrentScenarioNo()!=1)
        OSPanic(__FILE__,__LINE__,"Dreamer miss keys differ from the actual qualified root stage/scenario");
    // No save data, counter, Mario position, or Avatar is owned or sampled by this scene-only seam.
}
}

namespace NativeOriginalStageComposition {
void requireScenarioSpinDriverPlacement(const JMapInfoIter& row){
    const auto binding=requireEarthenPipeScene(); // Actual Context/thread/gen/message epoch before SDK/row borrows; no Avatar.
    if(!earthenPipeSceneCurrent(binding)||context.spinDrivers!=6||context.scenarioSpinDrivers!=4||context.scenarioSpinDriverMask!=15u)
        OSPanic(__FILE__,__LINE__,"Scenario spin-driver placement outside all exact admitted credits");
    const auto* root=context.initializer->mDataHolder;
    ScenarioSpinDriverProfile profile;
    if(!root||scenarioSpinDriverTupleIndex(row,profile)<0||!scenarioSpinDriverProvenance(*root,row,profile)||
       ownerFor(*context.initializer->mDataHolder,row.mInfo)!=root)
        OSPanic(__FILE__,__LINE__,"Scenario spin-driver placement outside actual root/LayerA table identity");
}
}

namespace NativeOriginalStageComposition {
namespace {
int sourceAirRecord(const LiveActor* actor){
 sourceThreadNeed(context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&
   context.state==Status::ScenarioAdmitted&&NativeCompositionThreadPolicy::live(context.threadState.phase),
   "Air current POD phase/thread before fields");
 sourceThreadNeed(actor,"null Air actor");
 for(int i=0;i<2;++i)if(context.sourceAir[i].actor==actor)return i;
 OSPanic(__FILE__,__LINE__,"foreign/uninitialized Air actor");return -1;
}
void sourceAirRecordCurrent(int i){
 const auto& r=context.sourceAir[i];
 sourceThreadNeed(r.state!=AirRecordState::Empty&&sourceSameBinding(r.binding,
   {context.initializer,context.generation,context.pipeMessages}),"Air record generation/epoch");
 sourceThreadNeed(earthenPipeSceneCurrent(r.binding),"Air actual scene lease before SDK");
 SourceAirFields f;
 sourceThreadNeed(r.owner&&scenarioAirTupleIndex(r.row,f)==i&&
   ownerFor(*context.initializer->mDataHolder,r.row.mInfo)==r.owner&&sourceAirProvenance(*r.owner,r.row,f),
   "Air retained owner/member/buffer changed");
}
void threadBinding(const EarthenPipeSceneBinding& b){
 sourceThreadNeed(b.initializer&&b.generation&&b.messages.owner&&b.messages.epoch&&
   b.initializer==context.initializer&&b.generation==context.generation,
   "thread handoff SDI/generation POD");
}
void sealedThreadBinding(const Scene& s,const GameSystemSceneController& c,const EarthenPipeSceneBinding& b){
 threadBinding(b);
 sourceThreadNeed(context.threadScene==&s&&context.threadController==&c&&
   sourceSameBinding(b,context.sealedBinding),"sealed scene/controller/epoch POD");
}
void sourceActualBinding(const EarthenPipeSceneBinding& b){
 sourceThreadNeed(MR::isExistSceneObj(SceneObj_SceneDataInitializer)&&
   MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer)==b.initializer,
   "handoff actual named SDI owner");
 auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken actual;
 sourceThreadNeed(objects&&objects->mMessageHolder==b.messages.owner&&
   NativeSceneMessages::sceneToken(*objects->mMessageHolder,actual)==NativeSceneMessages::Status::Ok&&
   actual.epoch==b.messages.epoch,"handoff actual message owner/epoch");
}
}
void beginSourceCloudTunnel(LiveActor& actor,const JMapInfoIter& row){
 const auto scene=requireEarthenPipeScene();
 sourceThreadNeed(context.sourceAirCount==2&&context.sourceAirMask==3,"Air placement credits incomplete");
 SourceAirFields f;const int i=scenarioAirTupleIndex(row,f);
 auto* owner=context.initializer->mDataHolder?ownerFor(*context.initializer->mDataHolder,row.mInfo):nullptr;
 sourceThreadNeed(i>=0&&i<2&&owner&&sourceAirProvenance(*owner,row,f),"Air placement provenance");
 for(const auto& r:context.sourceAir)sourceThreadNeed(r.actor!=&actor,"duplicate actual Air actor");
 auto& r=context.sourceAir[i];sourceThreadNeed(r.state==AirRecordState::Empty&&!r.actor,"duplicate Air tuple");
 r.actor=&actor;r.row=row;r.owner=owner;r.binding=scene;r.state=AirRecordState::Initializing;
}
void finishSourceCloudTunnel(const LiveActor& actor){
 const int i=sourceAirRecord(&actor);sourceAirRecordCurrent(i);
 auto& r=context.sourceAir[i];sourceThreadNeed(r.state==AirRecordState::Initializing,"Air duplicate finish");
 SourceAirFields f;sourceThreadNeed(scenarioAirTupleIndex(r.row,f)==i,"Air finish tuple");
 const auto& air=static_cast<const Air&>(actor); // Genuine creator+record; no type discovered by member reads.
 const auto* holder=MR::getResourceHolder(&actor);
 sourceThreadNeed(actor.mModelManager&&actor.mSpine&&holder&&air.mDistance==float(f.distance)&&
   air._8D==unsigned(f.rawArg1+1)&&sourceAirArchive(f.rawName,f.shape)&&
   MR::isExistFileInArc(holder,"%s.bdl",f.expectedArchive),"Air actual model/archive/distance/camera/spine core");
 // The unique provider init checks its real private In/Out Nerve immediately before this call.
 r.state=AirRecordState::Ready;
}
void requireSourceCloudTunnelCurrent(const LiveActor* actor){
 const int i=sourceAirRecord(actor);sourceAirRecordCurrent(i); // Ready is not Avatar publication.
}
bool sourceCloudTunnelInitBorrowCurrent(const LiveActor* actor,const EarthenPipeSceneBinding& binding){
 if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread()||context.state!=Status::ScenarioAdmitted||
    context.threadState.phase!=NativeCompositionThreadPolicy::Phase::Initializing||!actor)return false;
 for(const auto& r:context.sourceAir)if(r.actor==actor)
  return r.state==AirRecordState::Initializing&&sourceSameBinding(r.binding,binding)&&earthenPipeSceneCurrent(binding);
 return false;
}
void requireSourceCloudTunnelPlayerPosition(const LiveActor* actor){
 const int i=sourceAirRecord(actor);sourceAirRecordCurrent(i);
 const auto& r=context.sourceAir[i];
 if(r.state==AirRecordState::Ready){NativeCompositionAvatarBoundary::requireDirectMarioPosition();return;}
 const auto& mario=NativeMarioFixture::requireSourceCloudTunnelInitMario(actor,r.binding);
 const auto* holder=MR::getMarioHolder();
 sourceThreadNeed(holder&&holder->getMarioActor()==&mario&&mario.mPlayerMode==PlayerMode_Normal&&mario.getMario(),
   "early Air actual MarioHolder/Normal identity");
 const auto* rush=MR::getCurrentRushActor();
 sourceThreadNeed(NativeCompositionAvatarBoundary::PositionPolicy::directMarioNameDomain(rush!=nullptr,rush?rush->mName:nullptr),
   "early Air source Rock-rush alternative not admitted");
}
void retireSourceCloudTunnel(const LiveActor* actor){
 if(!actor)return;
 for(auto& r:context.sourceAir)if(r.actor==actor){
  sourceThreadNeed(context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&
    r.binding.initializer==context.initializer&&r.binding.generation==context.generation,
    "Air matching retirement thread/generation before heap");
  r=AirRecord{};return;
 }
}
void sealSourceCompositionInitialization(const Scene& scene,const GameSystemSceneController& controller,const EarthenPipeSceneBinding& binding){
 sourceThreadNeed(context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&
   context.state==Status::ScenarioAdmitted,"seal init owner thread");
 threadBinding(binding);sourceThreadNeed(earthenPipeSceneCurrent(binding),"seal actual init lease");
 NativeMarioFixture::requireCompositionThreadPoint(scene,controller,binding,NativeCompositionThreadInternal::Point::Seal);
 sourceThreadNeed(context.sourceAirCount==2&&context.sourceAirMask==3&&!context.creatingSwingWatcher&&
   sourceCoinFollowPassReady(binding),"seal complete Air/Follow owners");
 for(const auto& r:context.sourceAir)sourceThreadNeed(r.state==AirRecordState::Ready&&sourceSameBinding(r.binding,binding),"seal incomplete Air record");
 followAllTailComplete();
 requireScenarioTakoboSeal(); // Every actual instance and its own two genuine Ink.
 sourceThreadNeed(context.sourceAsteroidBs==4&&context.sourceAsteroidBMask==15u,"seal exact AsteroidB preflight credits");
 for(const auto& r:context.sourceAsteroid)sourceThreadNeed(r.actor&&r.state==AsteroidRecordState::Ready&&
   sourceSameBinding(r.binding,binding)&&sourceAsteroidBActorCurrent(r.actor),"seal all four actual AsteroidB Ready witnesses");
 auto next=context.threadState;sourceThreadNeed(NativeCompositionThreadPolicy::seal(next,OSGetCurrentThread()),"duplicate/foreign init seal");
 context.threadScene=&scene;context.threadController=&controller;context.sealedBinding=binding;context.threadState=next;
 NativeMarioFixture::publishCompositionThreadPoint(scene,NativeCompositionThreadInternal::Point::Seal);
}
void adoptSourceCompositionExecution(const Scene& scene,const GameSystemSceneController& controller,const EarthenPipeSceneBinding& binding){
 NativeMarioFixture::requireCompositionThreadPoint(scene,controller,binding,NativeCompositionThreadInternal::Point::Adopt); // Acquire seal before Context fields.
 sealedThreadBinding(scene,controller,binding);
 sourceThreadNeed(context.state==Status::ScenarioAdmitted&&context.ownerThread==context.threadState.origin,"handoff old init owner");
 sourceActualBinding(binding);
 auto next=context.threadState;sourceThreadNeed(NativeCompositionThreadPolicy::adopt(next,OSGetCurrentThread()),"duplicate/invalid start adoption");
 context.ownerThread=nullptr;context.threadState=next;context.ownerThread=OSGetCurrentThread();
 NativeMarioFixture::publishCompositionThreadPoint(scene,NativeCompositionThreadInternal::Point::Adopt);
 OSReport("[native-composition-thread] phase=execution-bound generation=%llu initThread=%p executionThread=%p epoch=%llu sourceStartedNotYetSet=1\n",
  context.generation,next.origin,next.execution,binding.messages.epoch);
}
void requireSourceCompositionExecution(const Scene& scene){
 sourceThreadNeed(context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&
   context.threadState.phase==NativeCompositionThreadPolicy::Phase::ExecutionBound&&
   context.threadState.execution==OSGetCurrentThread()&&context.threadScene==&scene&&context.threadController,
   "execution phase/thread/scene POD before owner fields");
 NativeMarioFixture::requireCompositionThreadPoint(scene,*context.threadController,context.sealedBinding,NativeCompositionThreadInternal::Point::Running);
 sourceThreadNeed(earthenPipeSceneCurrent(context.sealedBinding),"execution actual owner/epoch");
}
EarthenPipeSceneBinding requireSourceAirDrawingContext(){
 sourceThreadNeed(context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&context.threadScene,"draw thread POD");
 requireSourceCompositionExecution(*context.threadScene);
 sourceThreadNeed(context.sourceAirCount==2&&context.sourceAirMask==3,"draw credits");
 for(const auto& r:context.sourceAir)sourceThreadNeed(r.state==AirRecordState::Ready&&sourceSameBinding(r.binding,context.sealedBinding),"draw Air Ready identity");
 return context.sealedBinding;
}
void beginSourceCompositionRetryRetirement(const Scene& scene,const GameSystemSceneController& controller){
 requireSourceCompositionExecution(scene);sealedThreadBinding(scene,controller,context.sealedBinding);
 NativeMarioFixture::requireCompositionThreadPoint(scene,controller,context.sealedBinding,NativeCompositionThreadInternal::Point::RetryPrepare);
 sourceThreadNeed(!context.followTouch&&context.pendingFollowParent==-1,"retry during Follow source operation");
 auto next=context.threadState;sourceThreadNeed(NativeCompositionThreadPolicy::prepareRetry(next,OSGetCurrentThread()),"retry permit duplicate/foreign");
 context.threadState=next; // Active lease preserved for genuine owner70/84 suffix.
}
void commitSourceCompositionRetryRetirement(const Scene& scene,const GameSystemSceneController& controller){
 requireSourceCompositionExecution(scene);sealedThreadBinding(scene,controller,context.sealedBinding);
 NativeMarioFixture::requireCompositionThreadPoint(scene,controller,context.sealedBinding,NativeCompositionThreadInternal::Point::RetryCommit);
 sourceThreadNeed(!context.followTouch&&context.pendingFollowParent==-1,"retry commit during Follow source operation");
 auto next=context.threadState;sourceThreadNeed(NativeCompositionThreadPolicy::commitRetry(next,OSGetCurrentThread()),"retry commit without matching permit");
 context.ownerThread=nullptr;context.threadState=next;context.ownerThread=OSGetCurrentThread();
 NativeMarioFixture::publishCompositionThreadPoint(scene,NativeCompositionThreadInternal::Point::RetryCommit);
}
void transitionSourceCompositionDestruction(const Scene& scene,const GameSystemSceneController& controller,bool acquire){
 const auto point=acquire?NativeCompositionThreadInternal::Point::DestroyAdopt:NativeCompositionThreadInternal::Point::DestroyRelease;
 NativeMarioFixture::requireCompositionThreadPoint(scene,controller,context.sealedBinding,point); // Acquire publication before Context fields on worker.
 sealedThreadBinding(scene,controller,context.sealedBinding);
 sourceThreadNeed(!context.followTouch&&context.pendingFollowParent==-1,"destroy during Follow source operation");
 auto next=context.threadState;
 sourceThreadNeed(acquire?NativeCompositionThreadPolicy::adoptDestroy(next,OSGetCurrentThread()):
   NativeCompositionThreadPolicy::releaseDestroy(next,OSGetCurrentThread()),"destruction scheduling/worker transition");
 context.ownerThread=nullptr;context.threadState=next;
 if(acquire)context.ownerThread=OSGetCurrentThread();
 NativeMarioFixture::publishCompositionThreadPoint(scene,point);
}
bool sourceCompositionRetirementCurrent(const EarthenPipeSceneBinding& binding,const OSThread* capturedInitThread){
 if(!context.ownerThread||context.ownerThread!=OSGetCurrentThread())return false;
 return NativeCompositionThreadPolicy::retirementCurrent(context.threadState,OSGetCurrentThread(),capturedInitThread)&&
   context.threadScene&&context.threadController&&sourceSameBinding(binding,context.sealedBinding)&&
   binding.initializer==context.initializer&&binding.generation==context.generation;
}
}

namespace NativeOriginalStageComposition {
namespace {
void followNeed(bool ok,const char* why){if(!ok){OSPanic(__FILE__,__LINE__,"source FollowGroup: %s",why);if(!diagPlacement())std::abort();}}
void followPod(){
 followNeed(context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&context.state==Status::ScenarioAdmitted&&
   NativeCompositionThreadPolicy::live(context.threadState.phase),"phase/thread before SDK fields");
}
int followParent(const StarPieceFollowGroup* p){
 followPod();followNeed(p,"null parent");
 for(int i=0;i<2;++i)if(context.followParents[i].actor==p)return i;
 followNeed(false,"foreign parent");return -1;
}
void followParentCurrent(int i){
 auto& p=context.followParents[i];
 followNeed(p.state!=FollowParentState::Empty&&p.state!=FollowParentState::Retired&&
   sourceSameBinding(p.binding,{context.initializer,context.generation,context.pipeMessages}),"parent POD generation/epoch");
 followNeed(earthenPipeSceneCurrent(p.binding),"parent actual scene lease");
 StarPieceFollowGroupFields f;
 followNeed(p.owner&&scenarioStarPieceFollowGroupTupleIndex(p.row,f)==i&&
   ownerFor(*context.initializer->mDataHolder,p.row.mInfo)==p.owner&&sourceFollowGroupProvenance(*p.owner,p.row,f),"parent original tuple/buffer");
 if(p.state==FollowParentState::Ready){
  const auto& a=*p.actor;
  followNeed(a.mPieces==p.pieces&&a.mPieces&&a._90&&a.mNumPiecesTotal==6&&
    a.mNumPiecesUse>=0&&a.mNumPiecesUse<=6&&a.mRadius==350.0f&&a.mTimeLimit==f.timeLimit&&
    a.mSpine&&a.mStageSwitchCtrl&&!a.mModelManager&&MR::isValidSwitchA(&a)&&!MR::isValidSwitchB(&a),"parent actual native core");
 }
}
struct FollowIndex{int parent=-1,child=-1;};
FollowIndex findFollowChild(const StarPiece* piece){
 if(!piece||!requested()||!context.ownerThread)return {};
 followNeed(context.ownerThread==OSGetCurrentThread(),"child pointer probe outside current owner thread");
 for(int i=0;i<2;++i)for(int j=0;j<6;++j)if(context.followParents[i].children[j].actor==piece)return {i,j};
 return {};
}
FollowChildRecord& followChildCurrent(FollowIndex index){
 followPod();followNeed(index.parent>=0&&index.parent<2&&index.child>=0&&index.child<6,"foreign child");
 followParentCurrent(index.parent);
 auto& p=context.followParents[index.parent];auto& c=p.children[index.child];
 followNeed(c.actor&&c.policy.phase!=SourceFollowPolicy::Phase::Empty&&c.policy.phase!=SourceFollowPolicy::Phase::Retired,"child lifecycle");
 if(c.policy.phase!=SourceFollowPolicy::Phase::Constructing){
  const auto& a=*c.actor;
  followNeed(a.mModelManager==c.model&&a.mSpine==c.spine&&c.model&&c.spine&&
    c.model->getModelResourceHolder()==c.resource&&a.mGroupType==StarPiece::groupType_noGroup&&
    !a.mHostInfo&&!a.mReceiverInfo&&!a.mFlags.isLaunched,"child actual typed core/resource role");
 }
 return c;
}
FollowChildRecord& exactFollowChild(StarPieceFollowGroup& parent,unsigned ordinal,const StarPiece& child){
 const int i=followParent(&parent);followParentCurrent(i);
 followNeed(ordinal<6&&context.followParents[i].children[ordinal].actor==&child,"child ordinal/parent identity");
 return followChildCurrent({i,static_cast<int>(ordinal)});
}
void followFrame(int parent){
 followParentCurrent(parent);
 followNeed(context.threadState.phase==NativeCompositionThreadPolicy::Phase::ExecutionBound&&context.threadScene,"frame execution binding");
 requireSourceCompositionExecution(*context.threadScene);
 NativeCompositionAvatarBoundary::requireDirectMarioPosition();
 const auto* holder=MR::getMarioHolder();const auto* mario=holder?holder->getMarioActor():nullptr;
 followNeed(mario&&mario->mPlayerMode==PlayerMode_Normal&&mario->getMario(),"actual normal Mario frame owners");
 // Keep the real native getVelocity selector (_934), not isInRush OR Status13.
 // Source set/end/getter and native typed set/end/getter were compared separately.
}
void followAllTailComplete(){
 followNeed(context.sourceFollowGroups==2&&context.sourceFollowGroupMask==3,"Follow credits");
 for(int i=0;i<2;++i){
  followNeed(context.followParents[i].state==FollowParentState::Ready,"parent not Ready at seal");
  for(const auto& c:context.followParents[i].children)
   followNeed(c.actor&&c.policy.tail==SourceFollowPolicy::Tail::Done&&
     c.policy.phase!=SourceFollowPolicy::Phase::Constructing&&c.policy.phase!=SourceFollowPolicy::Phase::Touching&&
     c.policy.phase!=SourceFollowPolicy::Phase::Activating&&c.policy.phase!=SourceFollowPolicy::Phase::Retired,"static child tail not complete");
 }
}
}
void beginSourceStarPieceFollowGroup(StarPieceFollowGroup& actor,const JMapInfoIter& row){
 const auto binding=requireEarthenPipeScene();
 followNeed(earthenPipeSceneCurrent(binding)&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing&&
   context.sourceFollowGroups==2&&context.sourceFollowGroupMask==3,"parent placement authority");
 StarPieceFollowGroupFields f;const int i=scenarioStarPieceFollowGroupTupleIndex(row,f);
 const auto* owner=ownerFor(*context.initializer->mDataHolder,row.mInfo);
 followNeed(i>=0&&i<2&&owner&&sourceFollowGroupProvenance(*owner,row,f),"parent placement provenance");
 for(const auto& p:context.followParents)followNeed(p.actor!=&actor,"duplicate actual parent");
 auto& p=context.followParents[i];followNeed(p.state==FollowParentState::Empty,"duplicate parent tuple");
 p.actor=&actor;p.row=row;p.owner=owner;p.binding=binding;p.state=FollowParentState::Initializing;
}
void finishSourceStarPieceFollowGroup(const StarPieceFollowGroup& actor){
 const int i=followParent(&actor);followParentCurrent(i);auto& p=context.followParents[i];
 StarPieceFollowGroupFields f;followNeed(scenarioStarPieceFollowGroupTupleIndex(p.row,f)==i,"finish row");
 followNeed(p.state==FollowParentState::Initializing&&context.pendingFollowParent==-1&&
   actor.mNumPiecesTotal==6&&actor.mPieces&&actor._90&&actor.mPieces==p.pieces&&actor.mRadius==350.0f&&
   actor.mTimeLimit==f.timeLimit&&actor.mSpine&&actor.mStageSwitchCtrl&&!actor.mModelManager&&
   MR::isValidSwitchA(&actor)&&!MR::isValidSwitchB(&actor),"actual completed parent native core");
 for(int j=0;j<6;++j)followNeed(p.children[j].actor==actor.mPieces[j]&&
   p.children[j].policy.phase!=SourceFollowPolicy::Phase::Empty&&
   p.children[j].policy.phase!=SourceFollowPolicy::Phase::Constructing,"all six real children initialized");
 p.state=FollowParentState::Ready;
}
void requireSourceStarPieceFollowGroupCurrent(const StarPieceFollowGroup* actor){followNeed(!context.followTouch,"parent callback during pinned child touch");const int i=followParent(actor);followParentCurrent(i);}
void requireSourceStarPieceFollowGroupPlayerFrame(const StarPieceFollowGroup* actor){
 const int i=followParent(actor);followFrame(i);followAllTailComplete();
}
void retireSourceStarPieceFollowGroup(const StarPieceFollowGroup* actor){
 if(!actor)return;
 for(auto& p:context.followParents)if(p.actor==actor){
  if(p.state==FollowParentState::Retired)return;
  followNeed(context.ownerThread==OSGetCurrentThread()&&!context.followTouch&&context.pendingFollowParent==-1,"parent retirement during active operation");
  for(auto& c:p.children)followNeed(SourceFollowPolicy::retire(c.policy),"child retirement during touch");
  p.state=FollowParentState::Retired;return; // Matching POD only, no lease or actor borrow.
 }
}
void beginSourceFollowChildConstruction(StarPieceFollowGroup& actor,unsigned ordinal){
 const int i=followParent(&actor);followParentCurrent(i);auto& p=context.followParents[i];
 followNeed(p.state==FollowParentState::Initializing&&ordinal<6&&context.pendingFollowParent==-1&&
   actor.mNumPiecesTotal==6&&actor.mPieces&&actor._90,"child construction scope");
 for(unsigned j=0;j<ordinal;++j)followNeed(p.children[j].actor&&p.children[j].policy.phase!=SourceFollowPolicy::Phase::Constructing,"source ordinal construction order");
 auto* director=MR::getStarPieceDirector();auto* resource=MR::createAndAddResourceHolder("StarPiece.arc");
 followNeed(director&&director->getObjNum()==70&&resource,"existing real Director70/StarPiece resource before ctor");
 auto& c=p.children[ordinal];followNeed(!c.actor&&SourceFollowPolicy::construct(c.policy),"duplicate child constructor");
 context.pendingFollowParent=i;context.pendingFollowChild=ordinal;p.pieces=actor.mPieces;c.resource=resource;
}
void adoptSourceFollowChild(StarPieceFollowGroup& actor,unsigned ordinal,StarPiece& child){
 const int i=followParent(&actor);followParentCurrent(i);auto& p=context.followParents[i];
 followNeed(ordinal<6&&context.pendingFollowParent==i&&context.pendingFollowChild==ordinal&&
   p.children[ordinal].policy.phase==SourceFollowPolicy::Phase::Constructing&&
   actor.mPieces==p.pieces&&actor.mPieces[ordinal]==&child,"actual ctor return and array assignment before init");
 for(const auto& parent:context.followParents)for(const auto& c:parent.children)followNeed(c.actor!=&child,"duplicate physical child");
 auto* director=MR::getStarPieceDirector();followNeed(director&&director->getObjNum()==70&&!director->hasActor(&child),"new child must not be Director pool member");
 p.children[ordinal].actor=&child;
}
bool sourceFollowChildInitializing(const StarPiece* child){
 const auto index=findFollowChild(child);if(index.parent<0)return false;
 const auto& c=followChildCurrent(index);
 followNeed(c.policy.phase==SourceFollowPolicy::Phase::Constructing&&context.pendingFollowParent==index.parent&&
   context.pendingFollowChild==unsigned(index.child)&&context.followParents[index.parent].state==FollowParentState::Initializing,"matched child reinitialization/outside constructor scope");
 return true;
}
bool sourceFollowChildCurrent(const StarPiece* child){
 const auto index=findFollowChild(child);if(index.parent<0)return false;followChildCurrent(index);return true;
}
void requireSourceFollowChildCurrent(const StarPiece* child){followNeed(!context.followTouch,"child callback during pinned touch");followChildCurrent(findFollowChild(child));}
void finishSourceFollowChildConstruction(StarPieceFollowGroup& actor,unsigned ordinal,const StarPiece& child){
 auto& c=exactFollowChild(actor,ordinal,child);const int i=followParent(&actor);
 followNeed(context.pendingFollowParent==i&&context.pendingFollowChild==ordinal&&
   c.policy.phase==SourceFollowPolicy::Phase::Constructing&&child.mModelManager&&child.mSpine&&
   child.mModelManager->getModelResourceHolder()==c.resource&&child.mGroupType==StarPiece::groupType_noGroup&&
   !child.mHostInfo&&!child.mReceiverInfo&&!child.mTargetSensor&&!child.mFlags.isLaunched&&MR::isDead(&child),"actual initialized cold child core");
 c.model=child.mModelManager;c.spine=child.mSpine;
 followNeed(SourceFollowPolicy::cold(c.policy),"child cold transition");
 context.pendingFollowParent=-1;context.pendingFollowChild=~0u;
}
void beginSourceFollowChildActivation(StarPieceFollowGroup& actor,unsigned ordinal,StarPiece& child){
 auto& c=exactFollowChild(actor,ordinal,child);
 followNeed(context.pendingFollowParent==-1&&actor.mNumPiecesUse==6,"source activation count");
 for(const auto& sibling:context.followParents[followParent(&actor)].children)
  followNeed(sibling.actor&&sibling.policy.phase!=SourceFollowPolicy::Phase::Constructing,"activation before all real child init");
 followNeed(SourceFollowPolicy::activate(c.policy,context.followTouch==nullptr),"duplicate/reentrant activation");
}
void finishSourceFollowChildActivation(StarPieceFollowGroup& actor,unsigned ordinal,const StarPiece& child){
 auto& c=exactFollowChild(actor,ordinal,child);
 followNeed(!MR::isDead(&child)&&const_cast<StarPiece&>(child).isFollowing()&&
   SourceFollowPolicy::activated(c.policy),"actual native appear/FollowPlayer Nerve witness");
}
void requireSourceFollowChildPlacementTail(const StarPiece* child){
 const auto index=findFollowChild(child);auto& c=followChildCurrent(index);
 followNeed(context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing&&
   context.pendingFollowParent==-1&&!context.followTouch&&context.sourceFollowGroups==2&&context.sourceFollowGroupMask==3,"static tail init scope");
 auto* system=SingletonHolder<GameSystem>::get();auto* controller=system?system->mSceneController:nullptr;
 const auto life=NativeMarioFixture::observeLifecycle();
 followNeed(life.stable&&life.generation==context.generation&&life.init2Returned&&
   life.phase==NativeMarioFixture::LifecyclePhase::Init2Returned&&controller&&
   controller->isSceneInitializeState(SceneInitializeState_AfterPlacement),"actual returned placement and native AfterPlacement dispatcher");
 // Exact original static roster, Factory/Product and creation closure94ce:
 // no CollectTico construction edge before this tail. Not a global owner query.
 followNeed(SourceFollowPolicy::beginTail(c.policy),"repeated/wrong child tail");
}
void finishSourceFollowChildPlacement(const StarPiece& child){
 auto& c=followChildCurrent(findFollowChild(&child));
 auto* system=SingletonHolder<GameSystem>::get();auto* controller=system?system->mSceneController:nullptr;
 const auto life=NativeMarioFixture::observeLifecycle();
 followNeed(life.stable&&life.generation==context.generation&&life.init2Returned&&
   life.phase==NativeMarioFixture::LifecyclePhase::Init2Returned&&
   context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing&&controller&&
   controller->isSceneInitializeState(SceneInitializeState_AfterPlacement)&&
   SourceFollowPolicy::finishTail(c.policy),"tail must return in same genuine phase");
}
void requireSourceFollowChildPlayerFrame(const StarPiece* child){
 const auto index=findFollowChild(child);const auto& c=followChildCurrent(index);
 followNeed(c.policy.tail==SourceFollowPolicy::Tail::Done&&
   (c.policy.phase==SourceFollowPolicy::Phase::Active||c.policy.phase==SourceFollowPolicy::Phase::Consumed),"child frame before activation/tail");
 followFrame(index.parent);followAllTailComplete();
}
bool tryBeginSourceFollowStarTouch(StarPiece& child){
 const auto index=findFollowChild(&child);if(index.parent<0)return false;
 requireSourceFollowChildPlayerFrame(&child);auto& c=followChildCurrent(index);
 followNeed(!MR::isDead(&child)&&SourceFollowPolicy::touch(c.policy,context.followTouch==nullptr),"duplicate or reentrant child touch");
 auto* objects=MR::getSceneObjHolder();
 auto* result=objects?static_cast<ScenePlayingResult*>(objects->getObj(SceneObj_ScenePlayingResult)):nullptr;
 followNeed(result,"actual scene result before source child touch");
 context.followTouch=&child;context.followTouchParent=index.parent;context.followTouchChild=index.child;
 context.followTouchActivation=c.policy.activation;context.followTouchResult=result;
 return true;
}
const StarPiece* sourceFollowStarTouchExecuting(){
 if(!context.followTouch)return nullptr;
 const auto index=findFollowChild(context.followTouch);const auto& c=followChildCurrent(index);
 followNeed(index.parent==context.followTouchParent&&index.child==context.followTouchChild&&
   c.policy.phase==SourceFollowPolicy::Phase::Touching&&c.policy.activation==context.followTouchActivation,"active child activation changed");
 return context.followTouch;
}
void markSourceFollowStarAward(const ScenePlayingResult& result,const StarPiece& child){
 followNeed(sourceFollowStarTouchExecuting()==&child&&context.followTouchResult==&result,"actual source award result/child");
 auto& c=followChildCurrent(findFollowChild(&child));followNeed(SourceFollowPolicy::award(c.policy),"duplicate actual child award");
}
void finishSourceFollowStarTouch(StarPiece& child,bool actualGot){
 followNeed(sourceFollowStarTouchExecuting()==&child,"source child touch changed before return");
 auto& c=followChildCurrent(findFollowChild(&child));
 followNeed(SourceFollowPolicy::touched(c.policy,actualGot),"native gotByPlayer/actual award witness mismatch");
 context.followTouch=nullptr;context.followTouchParent=-1;context.followTouchChild=-1;
 context.followTouchActivation=0;context.followTouchResult=nullptr;
}
}

namespace NativeOriginalStageComposition {
void requireScenarioAsteroidBPlacement(const JMapInfoIter& row){
 const auto binding=requireEarthenPipeScene(); // Existing actual scene/thread/gen/message lease, no Avatar.
 if(!earthenPipeSceneCurrent(binding)||context.threadState.phase!=NativeCompositionThreadPolicy::Phase::Initializing||
    context.sourceAsteroidBs!=4||context.sourceAsteroidBMask!=15u)
  OSPanic(__FILE__,__LINE__,"AsteroidB placement outside exact admitted scene/credits");
 const auto* root=context.initializer->mDataHolder;
 // Compare mInfo identity to actual owner tables before the pure matcher borrows its data.
 if(!root||ownerFor(*root,row.mInfo)!=root)
  OSPanic(__FILE__,__LINE__,"AsteroidB placement outside actual root table owner");
 AsteroidBFields fields;
 if(scenarioAsteroidBTupleIndex(row,fields)<0||!sourceAsteroidBProvenance(*root,row,fields))
  OSPanic(__FILE__,__LINE__,"AsteroidB placement outside exact original LayerA row/buffer");
}
}


namespace NativeOriginalStageComposition {
namespace {
void asteroidNeed(bool ok,const char* why){if(!ok)OSPanic(__FILE__,__LINE__,"source AsteroidB: %s",why);}
int asteroidIndex(const MapObjActor* actor){if(!actor)return -1;for(int i=0;i<4;++i)if(context.sourceAsteroid[i].actor==actor)return i;return -1;}
bool asteroidActualScene(){
 if(!requested()||!context.initializer||!context.generation)return false;
 return MR::isExistSceneObj(SceneObj_SceneDataInitializer)&&MR::getSceneObj<SceneDataInitializer>(SceneObj_SceneDataInitializer)==context.initializer;
}
void asteroidPOD(const AsteroidRecord& r,bool active=true){
 asteroidNeed(r.actor&&r.state!=AsteroidRecordState::Empty&&r.state!=AsteroidRecordState::Retired&&
   context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&context.state==Status::ScenarioAdmitted&&
   r.binding.initializer==context.initializer&&r.binding.generation==context.generation&&r.binding.generation&&
   r.binding.messages.owner&&r.binding.messages.epoch&&r.binding.messages.owner==context.pipeMessages.owner&&
   r.binding.messages.epoch==context.pipeMessages.epoch,"POD role/thread/generation/message epoch before SDK");
 if(active)asteroidNeed(requested()&&NativeCompositionThreadPolicy::live(context.threadState.phase)&&
   (r.state!=AsteroidRecordState::Initializing||context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing),
   "matched active role/thread phase before any SceneObj query");
}
void asteroidLease(AsteroidRecord& r){
 asteroidPOD(r);asteroidNeed(earthenPipeSceneCurrent(r.binding),"current actual scene lease before actor/table borrow");
 const auto* root=context.initializer->mDataHolder;
 asteroidNeed(root&&r.owner==root&&ownerFor(*root,r.row.mInfo)==root,"actual original root table identity");
 AsteroidBFields fields;asteroidNeed(scenarioAsteroidBTupleIndex(r.row,fields)>=0&&
   sourceAsteroidBProvenance(*root,r.row,fields)&&fields.tupleIndex==asteroidIndex(r.actor),"original exact row/member/buffer");
}
bool asteroidParams(const AsteroidRecord& r){
 return r.camera&&r.pad&&r.paramsHeap&&!r.allocatingParameters&&r.camera->i0==0&&r.camera->f1==0.0f&&r.camera->f2==0.0f&&
  r.camera->i3==0&&r.camera->f4==0.0f&&r.pad->i0==0&&r.pad->i1==0&&r.pad->i2==0&&r.pad->f3==0.0f;
}
const ResourceHolder* asteroidResource(const LiveActor& actor,const char* path,const char* model){
 asteroidNeed(actor.mModelManager&&actor.mModelManager->getJ3DModel(),"genuine initialized model manager/model");
 const auto* holder=actor.mModelManager->getModelResourceHolder();
 asteroidNeed(holder&&holder->mArchive&&holder->mModelResTable&&holder->mModelResTable->mCount==1&&
   MR::isMountedArchive(path)&&MR::receiveArchive(path)==holder->mArchive,"actual canonical RHM/archive identity");
 const char* actual=holder->getModelName();asteroidNeed(actual&&!std::strcmp(actual,model),"real normalized model resource basename");
 return holder;
}
void asteroidMaterial(const LiveActor& actor){
 auto* data=actor.mModelManager?actor.mModelManager->getJ3DModelData():nullptr;
 asteroidNeed(data&&data->getMaterialNum()==1&&data->getMaterialName(),"actual one-material model");
 const char* name=data->getMaterialName()->getName(0);
 asteroidNeed(name&&!std::strcmp(name,"Asteroid_v")&&!std::strstr(name,"Fur"),"actual source material/Fur-zero profile");
}
void asteroidArchive(const char* path,const char* file,int bytes){
 asteroidNeed(MR::isMountedArchive(path),"native archive callback completed before resource/model");
 const auto* arc=MR::receiveArchive(path);asteroidNeed(arc&&arc->countResource()==1,"exact original one-BDL archive");
 const void* data=const_cast<JKRMemArchive*>(arc)->getResource(file);
 asteroidNeed(data&&arc->getResSize(data)==bytes,"original exact BDL member and no CSV/animation/collision");
}
void asteroidNoAnimation(const ResourceHolder& h){
 const ResTable* tables[]={h.mMotionResTable,h.mBtkResTable,h.mBpkResTable,h.mBtpResTable,h.mBlkResTable,h.mBrkResTable,
  h.mBasResTable,h.mBmtResTable,h.mBvaResTable,h.mBanmtResTable};
 for(const auto* table:tables)asteroidNeed(table&&!table->mCount,"actual absent source animations");
}
bool asteroidEmptyAction(AsteroidRecord& r,bool rescan){
 if(!MR::isMountedArchive("/AudioRes/Info/ActionSound.arc"))return false;
 auto* arc=MR::receiveArchive("/AudioRes/Info/ActionSound.arc");if(!arc)return false;
 auto* bytes=static_cast<const unsigned char*>(arc->getResource("ActionSound.bcsv"));
 if(!bytes||arc->getResSize(bytes)!=528928)return false;
 // The immutable original archive buffer is shared. Every current borrow checks
 // live residency/identity; matching-entry scan is performed at capture/trigger.
 if(!rescan&&r.actionArchive==arc&&r.actionBytes==bytes)return true;
 JMapInfo table;if(!NativeCompositionUfo::Detail::attachValidated(bytes,528928,6380,table)||table.getNumFields()!=19||
   unsigned(table.mData->mEntrySize)!=60||unsigned(table.mData->mDataOffset)!=244||table.getValueType("ObjName")!=6||table.getValueType("TriggerName")!=6)return false;
 for(int i=0;i<6380;++i){const char* name=nullptr;const char* trigger=nullptr;
  if(!table.getValue(i,"ObjName",&name)||!table.getValue(i,"TriggerName",&trigger)||!name||!trigger||!std::strcmp(name,"AsteroidB"))return false;
 }
 r.actionArchive=arc;r.actionBytes=bytes;return true;
}
void asteroidSound(AsteroidRecord& r,bool rescan){
 const auto* audio=r.actor->mSoundObject;
 asteroidNeed(audio&&audio->mNumHandles==4&&(!r.audio||audio==r.audio)&&asteroidEmptyAction(r,rescan),"actual Sound4 and live original empty ActionSound group");
 if(!r.audio){asteroidNeed(r.state==AsteroidRecordState::Initializing,"Sound4 capture only during native init");r.audio=audio;}
}
bool asteroidSameScalars(const TVec3f& a,const TVec3f& b){
 return std::memcmp(&a.x,&b.x,sizeof(float))==0&&std::memcmp(&a.y,&b.y,sizeof(float))==0&&std::memcmp(&a.z,&b.z,sizeof(float))==0;
}
void asteroidWaitEffect(const MapObjActor& actor){
 // The local BDL/CSV inventory does not establish this global effect state.
 // Match the actual native wait-helper guard before any isNearPlayer path.
 if(actor.mEffectKeeper){
  asteroidNeed(actor.mObjectName&&!std::strcmp(actor.mObjectName,"AsteroidB")&&actor.mModelManager&&
    actor.mEffectKeeper->_4==actor.mModelManager->getModelResourceHolder()&&actor.mEffectKeeper->_8&&
    MR::isEqualStringCase(actor.mEffectKeeper->_8,"AsteroidB"),"actual EffectKeeper High resource/group identity");
  asteroidNeed(!MR::isRegisteredEffect(&actor,actor.mObjectName),"positive wait-effect player-distance dependency is not qualified");
 }
}
void asteroidCore(AsteroidRecord& r,bool initial){
 const auto& a=*r.actor;
 asteroidWaitEffect(a);
 asteroidNeed(a.mObjectName&&!std::strcmp(a.mObjectName,"AsteroidB")&&a.mModelManager&&
   a.mModelManager==r.highModel&&!a._B5&&asteroidParams(r),"actual primary model/private records/semantic mirror flag");
 asteroidNeed(asteroidResource(a,"/ObjectData/AsteroidB.arc","asteroidb")==r.highResource,"primary RHM remains actual model holder");
 const auto* lod=a.mPlanetLodCtrl;
 asteroidNeed(lod&&lod==r.lod&&lod->mActor==&a&&!lod->_10&&lod->_14&&lod->_14==r.low&&
   lod->_0==5000.0f&&lod->_4==10000.0f,"actual source LOD/high/Low/Middle/distances");
 asteroidNeed(r.low->mModelManager==r.lowModel&&asteroidResource(*r.low,"/ObjectData/AsteroidBLow.arc","asteroidblow")==r.lowResource&&
   r.low->mMtx==a.getBaseMtx(),"actual Low model/resource and borrowed high base matrix");
 asteroidNeed(!lod->_8||lod->_8==&a||lod->_8==r.low,"mutable selected model remains genuine high/Low/null");
 asteroidNeed(!lod->mActorLightCtrl||lod->mActorLightCtrl==a.mActorLightCtrl||lod->mActorLightCtrl==r.low->mActorLightCtrl,"mutable actual high/Low/null light owner");
 if(initial){
  asteroidNeed(!MR::isDead(&a)&&lod->_8==&a&&MR::isDead(r.low)&&lod->_18&&!lod->_19&&lod->_1A&&!lod->_1B&&
    lod->mActorLightCtrl==a.mActorLightCtrl,"source initial alive high/cold Low/flags/light witness");
  asteroidNeed(asteroidSameScalars(a.mPosition,r.low->mPosition)&&asteroidSameScalars(a.mRotation,r.low->mRotation)&&
    asteroidSameScalars(a.mScale,r.low->mScale),"genuine initial high-to-Low scalar TRS copy");
 }
 asteroidSound(r,initial);
}
}
bool sourceAsteroidBPlacement(const JMapInfoIter& row){
 if(!asteroidActualScene())return false;
 const auto binding=requireEarthenPipeScene();
 asteroidNeed(earthenPipeSceneCurrent(binding)&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing,"actual original placement phase before iter data");
 const auto* root=context.initializer->mDataHolder;
 const auto* owner=root?ownerFor(*root,row.mInfo):nullptr;
 asteroidNeed(owner&&row.mInfo&&owner->mArchive,"owned actual JMapInfo pointer before table data");
 const auto* info=row.mInfo;const s32 size=owner->mArchive->getResSize(info->mData);
 asteroidNeed(info->mData&&size>=16&&row.isValid(),"resident owned resource buffer/row");
 const std::uint64_t fields=unsigned(info->mData->mNumFields),offset=unsigned(info->mData->mDataOffset),count=unsigned(info->mData->mNumEntries),stride=unsigned(info->mData->mEntrySize);
 asteroidNeed(fields&&fields<=64&&offset>=16+fields*12&&offset<=unsigned(size)&&stride&&offset+count*stride<=unsigned(size),"actual native BCSV resource bounds before raw field lookup");
 const char* name=nullptr;asteroidNeed(row.getValue("name",&name)&&name,"actual owned raw object name");
 if(std::strcmp(name,"AsteroidB"))return false;
 requireScenarioAsteroidBPlacement(row);return true;
}
void beginSourceAsteroidB(MapObjActor& actor,const JMapInfoIter& row){
 requireScenarioAsteroidBPlacement(row);const auto binding=requireEarthenPipeScene();AsteroidBFields fields;
 const int i=scenarioAsteroidBTupleIndex(row,fields);asteroidNeed(i>=0&&i<4&&asteroidIndex(&actor)<0,"unique actual source actor before init");
 auto& r=context.sourceAsteroid[i];asteroidNeed(r.state==AsteroidRecordState::Empty&&!r.actor,"single original tuple construction");
 r.actor=&actor;r.owner=context.initializer->mDataHolder;r.row=row;r.binding=binding;r.state=AsteroidRecordState::Initializing;
 // No actor field, including native uninitialized mirror flag, is read here.
}
void requireSourceAsteroidBResourcesBeforeModel(MapObjActor& actor){
 const int i=asteroidIndex(&actor);if(i<0)return;
 auto& r=context.sourceAsteroid[i];asteroidPOD(r);
 asteroidNeed(r.state==AsteroidRecordState::Initializing&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing,
   "matched model-hook Initializing state/phase before SDK");asteroidLease(r);
 asteroidNeed(r.state==AsteroidRecordState::Initializing&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing&&
   !actor.mModelManager&&!r.highResource&&!r.camera&&!r.pad,"real model/resource initialization point");
 asteroidArchive("/ObjectData/AsteroidB.arc","asteroidb.bdl",91648);
 asteroidArchive("/ObjectData/AsteroidBLow.arc","asteroidblow.bdl",25856);
 // Real ResourceHolder creation is source's first CSV/resource access, just
 // before ModelManager. Low holder stays at the later genuine ModelObj init.
 auto* h=MR::createAndAddResourceHolder("AsteroidB.arc");
 asteroidNeed(h&&h->mArchive==MR::receiveArchive("/ObjectData/AsteroidB.arc")&&h->mModelResTable&&h->mModelResTable->mCount==1,"actual High resource owner");
 const char* name=h->getModelName();asteroidNeed(name&&!std::strcmp(name,"asteroidb"),"actual normalized High model name");
 asteroidNoAnimation(*h);asteroidNeed(asteroidEmptyAction(r,true),"live source empty matching action group before model");r.highResource=h;
}
void initializeSourceAsteroidBParametersAfterModel(MapObjActor& actor){
 const int i=asteroidIndex(&actor);if(i<0)return;
 auto& r=context.sourceAsteroid[i];asteroidPOD(r);
 asteroidNeed(r.state==AsteroidRecordState::Initializing&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing,
   "matched model-hook Initializing state/phase before SDK");asteroidLease(r);
 asteroidNeed(r.state==AsteroidRecordState::Initializing&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing&&
   r.highResource&&!r.highModel&&!r.camera&&!r.pad&&!r.allocatingParameters,"single after-model parameter construction");
 asteroidNeed(asteroidResource(actor,"/ObjectData/AsteroidB.arc","asteroidb")==r.highResource,"genuine just-initialized High model owner");asteroidMaterial(actor);
 r.allocatingParameters=true;r.paramsHeap=MR::getSceneHeapGDDR3();asteroidNeed(r.paramsHeap,"genuine current scene GDDR3 arena");
 {MR::CurrentHeapRestorer heap(r.paramsHeap);r.camera=new SourceAsteroidBCameraParameters;r.pad=new SourceAsteroidBPadParameters;}
 asteroidNeed(r.camera&&r.pad,"actual Camera20 then Pad16 constructors returned");r.allocatingParameters=false;r.highModel=actor.mModelManager;
 asteroidNeed(asteroidParams(r),"source NoCSV defaults from actual typed constructors");
}
void finishSourceAsteroidB(const MapObjActor& actor){
 const int i=asteroidIndex(&actor);asteroidNeed(i>=0,"known source actor after real initialize");auto& r=context.sourceAsteroid[i];asteroidLease(r);
 asteroidNeed(r.state==AsteroidRecordState::Initializing&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing&&
   r.highModel&&asteroidParams(r),"actual model/parameters ready before final witnesses");
 r.lod=actor.mPlanetLodCtrl;asteroidNeed(r.lod&&r.lod->_14,"actual Low created by native LOD flow");
 r.low=r.lod->_14;r.lowModel=r.low->mModelManager;r.lowResource=asteroidResource(*r.low,"/ObjectData/AsteroidBLow.arc","asteroidblow");
 asteroidNoAnimation(*r.lowResource);asteroidMaterial(*r.low);asteroidCore(r,true);r.state=AsteroidRecordState::Ready;
}
bool sourceAsteroidBActorCurrent(const MapObjActor* actor){
 const int i=asteroidIndex(actor);if(i<0)return false;
 auto& r=context.sourceAsteroid[i];asteroidLease(r);
 if(r.state==AsteroidRecordState::Initializing){
  asteroidNeed(context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing,"init callback remains on true initializing lease");
  asteroidWaitEffect(*actor);return true;
 }
 asteroidNeed(r.state==AsteroidRecordState::Ready,"ready source actor before inherited runtime fields");asteroidCore(r,false);return true;
}
void requireSourceAsteroidBLodPlayerPosition(const MapObjActor* actor){
 asteroidNeed(sourceAsteroidBActorCurrent(actor),"matched current source actor at actual LOD update");
 auto& r=context.sourceAsteroid[asteroidIndex(actor)];const auto* lod=actor->mPlanetLodCtrl;
 // These are exactly the actual branch conditions in untouched native622.
 if(!MR::isDead(actor)&&lod&&lod->_18&&(lod->_10||lod->_14)&&!lod->_1B&&MR::isExistSceneObj(SceneObj_MarioHolder)){
  asteroidNeed(r.state==AsteroidRecordState::Ready,"positive LOD player read only after whole initialize returned");
  NativeCompositionAvatarBoundary::requireDirectMarioPosition();
 }
}
void triggerSourceAsteroidBAppear(MapObjActor& actor){
 asteroidNeed(sourceAsteroidBActorCurrent(&actor),"actual current source appearance callback");
 auto& r=context.sourceAsteroid[asteroidIndex(&actor)];asteroidSound(r,true);
 // Source matching-entry ActionSound group is genuinely empty; no donor
 // system-riddle SE or fictitious positive source audio owner is substituted.
}
void retireSourceAsteroidB(const MapObjActor* actor){
 const int i=asteroidIndex(actor);if(i<0)return;auto& r=context.sourceAsteroid[i];if(r.state==AsteroidRecordState::Retired)return;
 asteroidPOD(r,false);asteroidNeed(!r.allocatingParameters,"retirement outside parameter construction");
 r.state=AsteroidRecordState::Retired; // POD tombstones only; no active lease or SDK/arena reads/delete.
}
}


namespace NativeOriginalStageComposition {
namespace {
void scenarioTakoboPOD(const ScenarioTakoboRecord& r,bool active=true){
 const auto count=context.scenarioTakobo.size();
 scenarioTakoboNeed(count&&r.tokenBound&&r.pendingInitializer==context.initializer&&r.pendingGeneration==context.generation&&
  !context.scenarioTakoboDataOnly&&context.scenarioTakoboActors==count&&
  context.scenarioTakoboStagedCount==count&&context.scenarioTakoboBoundCount==count&&r.ownCredit==1&&
  r.slot>=0&&static_cast<std::size_t>(r.slot)<count&&&r==&context.scenarioTakobo[r.slot]&&r.sceneRoot&&r.owner&&
  SourceScenarioTakoboPolicy::live(r.state)&&r.originThread&&r.originThread==context.threadState.origin&&
  r.binding.initializer==context.initializer&&r.binding.generation==context.generation&&
  r.binding.messages.owner&&r.binding.messages.epoch&&context.ownerThread&&context.ownerThread==OSGetCurrentThread(),
  "matched full record/thread/generation POD before SDK");
 if(active)scenarioTakoboNeed(context.state==Status::ScenarioAdmitted&&
  NativeCompositionThreadPolicy::live(context.threadState.phase)&&
  (r.state!=ScenarioTakoboRecordState::Initializing||context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing),
  "matched live phase before scene or Profile reads");
}
void scenarioTakoboLease(ScenarioTakoboRecord& r){
 scenarioTakoboPOD(r);
 scenarioTakoboNeed(earthenPipeSceneCurrent(r.binding),"actual SDI/message lease before table/actor");
 const auto* root=context.initializer->mDataHolder;
 scenarioTakoboNeed(root&&root==r.sceneRoot&&ownerFor(*root,r.row.mInfo)==r.owner&&
  scenarioTakoboProvenance(*root,*r.owner,r.row,&r.source),"retained true sceneRoot and distinct actual placementOwner/F4/member");
 ScenarioTakoboFields f;scenarioTakoboNeed(inspectScenarioTakobo(r.row,f)==ScenarioTakoboStatus::DataQualified&&
  f.placementId==r.placementId&&f.variant==r.source.variant&&f.viewGroup==r.source.viewGroup&&
  f.generatorId==r.source.generatorId&&f.shapeModelNo==r.source.shapeModelNo&&
  f.generatorProtocolUnproven==r.source.generatorProtocolUnproven&&
  scenarioTakoboProvenance(*root,*r.owner,r.row,&f)&&
  scenarioTakoboSlot(r.owner,r.row.mInfo,r.row.mIndex,f.placementId)==r.slot,
  "unchanged exact source signature and complete placement key");
 for(unsigned i=0;i<8;++i)scenarioTakoboNeed(f.args[i]==r.source.args[i],"raw args unchanged, default distinct from explicit");
}
void scenarioTakoboCore(ScenarioTakoboRecord& r,bool initial){
 auto& p=*r.profile;auto& a=*r.actor;
 scenarioTakoboNeed(a.mNativeG2Profile==r.profile&&&p.actor==&a&&p.generation==r.binding.generation&&
  p.root==r.sceneRoot&&p.scene.owner==r.binding.messages.owner&&p.scene.epoch==r.binding.messages.epoch&&
  p.initialized&&p.mainResource&&p.inkResource&&p.mainResource!=p.inkResource&&
  p.ink&&p.inkCount==2&&p.inkActors[0]&&p.inkActors[1]&&p.inkActors[0]!=p.inkActors[1]&&
  p.inkActors[0]!=&a&&p.inkActors[1]!=&a&&a.mModelManager&&a.mSpine&&a.mBinder&&
  a.mSensorKeeper&&a.mSoundObject&&a.mScaleController&&p.bindState&&
  p.target.host==&a&&p.target.joint&&p.target.offset.x==0.0f&&p.target.offset.y==0.0f&&p.target.offset.z==0.0f&&
  !a.mStageSwitchCtrl&&MR::getResourceHolder(&a)==p.mainResource,"real source actor/Profile/model/two Ink core");
 const auto* body=a.getSensor("Body");const auto* attack=a.getSensor("Attack");
 scenarioTakoboNeed(body&&attack&&body!=attack&&body->mHost==&a&&attack->mHost==&a,"two genuine source parent sensors");
 for(int i=0;i<2;++i){
  const auto* child=p.inkActors[i];
  for(const auto& other:context.scenarioTakobo)if(&other!=&r)
   scenarioTakoboNeed(child!=other.actor&&child!=other.ink[0]&&child!=other.ink[1],
    "own Ink identity distinct from the other exact record before child borrow");
  if(!initial)scenarioTakoboNeed(child&&child==r.ink[i],
   "Ready Ink pointer identity before any child field or SDK access");
  scenarioTakoboNeed(child->mModelManager&&child->mSpine&&child->mBinder&&child->mSensorKeeper&&child->mSoundObject&&
   MR::getResourceHolder(child)==p.inkResource&&child->getSensor("Body")&&child->getSensor("Body")->mHost==child,
   "genuine initialized per-instance Ink components");
  if(initial)scenarioTakoboNeed(MR::isDead(child),"only initial source Ink are cold/dead");
  else scenarioTakoboNeed(child->mModelManager==r.inkModel[i]&&child->mSpine==r.inkSpine[i],
   "retained distinct Ink identity; alive/motion/reuse allowed");
 }
 if(initial)scenarioTakoboNeed(!MR::isDead(&a)&&a.isNerve(NativeOriginalTakobo::nerve(NativeOriginalTakobo::State::Wait1))&&
  p.axisFront==(r.source.args[1]!=0)&&!p.direction&&!p.emitted&&
   p.speed==(r.source.args[2]==-1?5.0f:static_cast<float>(r.source.args[2]))&&
   p.range==static_cast<float>(r.source.args[3]),"actual initial source appearance/Wait1/args");
 else scenarioTakoboNeed(a.mModelManager==r.model&&a.mSpine==r.spine&&p.mainResource==r.mainResource&&p.inkResource==r.inkResource,
  "retained real model/Spine/resources, no runtime pose or dead-state freeze");
}
void retireScenarioTakoboRecord(ScenarioTakoboRecord& r){
 if(r.state==ScenarioTakoboRecordState::Empty)return;
 if(!r.tokenBound){cancelScenarioTakoboReservation();return;}
 scenarioTakoboNeed(r.slot>=0&&static_cast<std::size_t>(r.slot)<context.scenarioTakobo.size()&&
  &r==&context.scenarioTakobo[r.slot]&&context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&
  r.binding.initializer==context.initializer&&r.binding.generation==context.generation&&
  r.binding.messages.owner&&r.binding.messages.epoch&&r.sceneRoot&&r.owner&&
  r.originThread&&r.originThread==context.threadState.origin&&!r.bindingProducer,
  "retirement exact full-key generation/thread POD without active lease");
 if(r.state==ScenarioTakoboRecordState::Retired&&!r.ownCredit&&!r.actor&&!r.profile&&!r.producer&&!r.factoryPublished)return;
 const auto action=SourceScenarioTakoboPolicy::retirement(r.state,r.actor!=nullptr,r.profile!=nullptr,
  r.producer!=nullptr,r.bindingProducer,r.factoryPublished);
 using Retirement=SourceScenarioTakoboPolicy::Retirement;
 scenarioTakoboNeed(action!=Retirement::Refuse,"exact construction/retirement POD state");
 if(action==Retirement::Idempotent)return;
 if(action==Retirement::CancelReserved||action==Retirement::CancelPrebind){
  scenarioTakoboNeed(r.ownCredit==1&&context.scenarioTakoboActors&&context.scenarioTakoboBoundCount,
   "release own unmaterialized consumed credit once");
  r.state=ScenarioTakoboRecordState::Retired;r.ownCredit=0;
  --context.scenarioTakoboActors;--context.scenarioTakoboBoundCount;return;
 }
 scenarioTakoboNeed(action==Retirement::FactoryTombstone||action==Retirement::BoundTombstone,
  "only genuine constructed actor retains tombstone");
 r.state=ScenarioTakoboRecordState::Retired;
 if(action==Retirement::BoundTombstone&&r.producer)NativeScenarioTakoboLedger::retire(r.producer,r.profile);
 // Host metadata/vector remains stable after bind, through true Context reset.
}
void invalidateScenarioTakoboRecord(){
 bool pending=false;
 for(const auto& r:context.scenarioTakobo)pending|=r.state==ScenarioTakoboRecordState::Reserved&&!r.tokenBound;
 if(pending){cancelScenarioTakoboReservation();return;}
 for(auto& r:context.scenarioTakobo)retireScenarioTakoboRecord(r);
}
void requireScenarioTakoboSeal(){
 requireScenarioTakoboBoundEffects();
 for(auto& r:context.scenarioTakobo){
  scenarioTakoboNeed(r.state==ScenarioTakoboRecordState::Ready&&r.actor&&r.profile&&r.producer&&!r.bindingProducer,
   "every actual staged instance completed before seal");
  scenarioTakoboLease(r);scenarioTakoboCore(r,false);
  NativeScenarioTakoboLedger::requirePrepared(r.producer,r.profile);
 }
}

}
bool sourceScenarioTakoboPlacement(const JMapInfoIter& row){
 if(!requested())return false;
 requireScenarioTakoboBoundEffects();
 scenarioTakoboNeed(context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing,"placement only during initialization");
 const auto binding=requireEarthenPipeScene();
 scenarioTakoboNeed(earthenPipeSceneCurrent(binding)&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing,
  "actual initializing placement lease before iter");
 const auto* root=context.initializer->mDataHolder;const auto* owner=root?ownerFor(*root,row.mInfo):nullptr;
 scenarioTakoboNeed(owner&&row.mInfo&&owner->mArchive,"owned actual table pointer before buffer");
 const auto* info=row.mInfo;const s32 size=owner->mArchive->getResSize(info->mData);
 scenarioTakoboNeed(info->mData&&size>=16&&row.isValid(),"owned resident BCSV/row before names");
 const std::uint64_t fields=unsigned(info->mData->mNumFields),offset=unsigned(info->mData->mDataOffset),
  count=unsigned(info->mData->mNumEntries),stride=unsigned(info->mData->mEntrySize);
 scenarioTakoboNeed(fields&&fields<=64&&offset>=16+fields*12&&offset<=unsigned(size)&&stride&&
  offset+count*stride<=unsigned(size),"original resource bounds before field reads");
 const char* name=nullptr;scenarioTakoboNeed(row.getValue("name",&name)&&name,"authentic raw placement name");
 if(std::strcmp(name,"Takobo"))return false;
 if(owner==root&&row.mIndex==4){
  bool common=false;for(s32 i=0;i<root->_EC.size();++i)common|=&root->_EC[i]==info;
  const void* data=root->mArchive->getResource("/jmp/placement/common/objinfo");
  TakoboBindingFields commonFields;
  if(common&&data&&data==info->mData&&inspectCommonTakobo(row,commonFields)==TakoboBindingStatus::Qualified)return false;
 }
 const int slot=scenarioTakoboRowIndex(row);scenarioTakoboNeed(slot>=0,"exact staged actual placement identity");
 auto& r=context.scenarioTakobo[slot];
 scenarioTakoboNeed((r.state==ScenarioTakoboRecordState::Reserved||r.state==ScenarioTakoboRecordState::FactoryCreated)&&r.ownCredit==1&&
  r.sceneRoot==root&&r.owner==owner&&r.row.mInfo==row.mInfo&&r.row.mIndex==row.mIndex&&
  sourceSameBinding(r.binding,binding)&&scenarioTakoboProvenance(*root,*owner,row,&r.source),
  "exact reserved source placement, no alternate Takobo grant");
 ScenarioTakoboFields f;scenarioTakoboNeed(inspectScenarioTakobo(row,f)==ScenarioTakoboStatus::DataQualified&&
  f.placementId==r.placementId&&f.variant==r.source.variant,"exact original signature");
 return true;
}
void beginSourceScenarioTakobo(Takobo& actor,const JMapInfoIter& row){
 const int slot=scenarioTakoboActorIndex(&actor);scenarioTakoboNeed(slot>=0,"published actual actor POD identity");
 auto& r=context.scenarioTakobo[slot];
 scenarioTakoboNeed(SourceScenarioTakoboPolicy::canBegin(r.state,r.actor==&actor,r.actualCreator!=nullptr,
  r.factoryPublished,r.profile!=nullptr,r.producer!=nullptr,r.bindingProducer),"exact FactoryCreated actor POD before SDK");
 scenarioTakoboPOD(r);
 scenarioTakoboNeed(sourceScenarioTakoboPlacement(row),"begin only exact reserved Scenario Takobo");
 scenarioTakoboLease(r);
 scenarioTakoboNeed(SourceScenarioTakoboPolicy::canBegin(r.state,r.actor==&actor,
  r.actualCreator!=nullptr,r.factoryPublished,r.profile!=nullptr,r.producer!=nullptr,r.bindingProducer)&&
  scenarioTakoboLimits(NativeScenarioTakoboLedger::limits()),"exact FactoryCreated actor/creator before source init");
 const auto* creatorRecord=NameObjFactory::getName2CreateFunc("Takobo",nullptr);
 scenarioTakoboNeed(creatorRecord&&creatorRecord->mCreateFunc==r.actualCreator&&
  NameObjFactory::getCreator("Takobo")==r.actualCreator,"same genuine callback retained from preflight/publication");
 NativeScenarioTakoboLedger::requireAvailable(row); // No Profile/model/Ink/declarations before this real backend authority.
 r.state=ScenarioTakoboRecordState::Initializing; // Keep exact already-published actor pointer.
}
void bindSourceScenarioTakoboProfile(NativeOriginalTakobo::Profile& profile){
 scenarioTakoboNeed(scenarioTakoboProfileIndex(&profile)<0,"Profile not already attached to either record");
 int slot=-1;
 for(std::size_t i=0;i<context.scenarioTakobo.size();++i){auto& candidate=context.scenarioTakobo[i];
  if(candidate.state!=ScenarioTakoboRecordState::Initializing||!candidate.actor||candidate.profile)continue;
  scenarioTakoboLease(candidate); // POD/lease before reading the real actor assignment.
  if(candidate.actor->mNativeG2Profile==&profile){scenarioTakoboNeed(slot<0,"unique assigned actor/Profile pair");slot=static_cast<int>(i);}
 }
 scenarioTakoboNeed(slot>=0,"actual initializing actor assignment found before Profile borrow");
 auto& r=context.scenarioTakobo[slot];scenarioTakoboLease(r);
 scenarioTakoboNeed(r.state==ScenarioTakoboRecordState::Initializing&&r.actor&&!r.profile&&!r.producer&&!r.bindingProducer,
  "single claimed actor before Profile attach");
 scenarioTakoboNeed(r.actor->mNativeG2Profile==&profile,"actual actor assignment before fresh Profile borrow");
 scenarioTakoboNeed(&profile.actor==r.actor&&profile.generation==r.binding.generation&&profile.root==r.sceneRoot&&
  profile.scene.owner==r.binding.messages.owner&&profile.scene.epoch==r.binding.messages.epoch&&!profile.initialized,
  "genuine fresh Profile instance/owner/epoch");
 r.profile=&profile;r.bindingProducer=true; // Current permits real initialization; no Ready/Prepared granted.
 r.producer=NativeScenarioTakoboLedger::reserve(profile);
 scenarioTakoboNeed(r.producer,"actual typed Producer returned by genuine reservation");
 for(const auto& other:context.scenarioTakobo)if(&other!=&r)
  scenarioTakoboNeed(r.producer!=other.producer,"distinct genuine Producer per copied placement key");
 r.bindingProducer=false;
}
void finishSourceScenarioTakobo(const Takobo& actor){
 const int slot=scenarioTakoboActorIndex(&actor);scenarioTakoboNeed(slot>=0,"matched actor pointer before fields");
 auto& r=context.scenarioTakobo[slot];scenarioTakoboLease(r);
 scenarioTakoboNeed(r.state==ScenarioTakoboRecordState::Initializing&&r.profile&&r.producer&&!r.bindingProducer,
  "finish after actual binding/declarations");
 scenarioTakoboCore(r,true);NativeScenarioTakoboLedger::requirePrepared(r.producer,r.profile);
 const auto& p=*r.profile;
 r.model=actor.mModelManager;r.spine=actor.mSpine;r.mainResource=p.mainResource;r.inkResource=p.inkResource;
 for(int i=0;i<2;++i){r.ink[i]=p.inkActors[i];r.inkModel[i]=r.ink[i]->mModelManager;r.inkSpine[i]=r.ink[i]->mSpine;}
 r.state=ScenarioTakoboRecordState::Ready;
}
bool sourceScenarioTakoboProfileCurrent(const NativeOriginalTakobo::Profile* profile){
 const int slot=scenarioTakoboProfileIndex(profile);
 if(slot<0)return false; // Foreign retained Common stays on its genuine existing current path.
 auto& r=context.scenarioTakobo[slot];
 scenarioTakoboLease(r);
 scenarioTakoboNeed(r.actor&&r.actor->mNativeG2Profile==profile&&&profile->actor==r.actor&&
  profile->generation==r.binding.generation&&profile->root==r.sceneRoot&&
  profile->scene.owner==r.binding.messages.owner&&profile->scene.epoch==r.binding.messages.epoch,
  "matched real Profile identity after POD/lease");
 if(r.state==ScenarioTakoboRecordState::Initializing)return true; // No premature Avatar/model/Ink or Prepared requirement.
 scenarioTakoboNeed(r.state==ScenarioTakoboRecordState::Ready&&r.producer&&!r.bindingProducer,"actual completed instance");
 scenarioTakoboCore(r,false);return true; // No recursion into Profile::requireCurrent or backend current.
}
ScenarioTakoboPlacementKey requireSourceScenarioTakoboProfilePlacement(const NativeOriginalTakobo::Profile* profile){
 const int slot=scenarioTakoboProfileIndex(profile);
 scenarioTakoboNeed(slot>=0,"unique Profile to exact record POD before any borrow");
 auto& r=context.scenarioTakobo[slot];scenarioTakoboPOD(r);
 scenarioTakoboNeed(r.profile==profile&&r.actor&&
  (r.state==ScenarioTakoboRecordState::Initializing||r.state==ScenarioTakoboRecordState::Ready),
  "actual ProfileBound pair, no Producer/Ready requirement for reservation");
 scenarioTakoboLease(r);
 scenarioTakoboNeed(r.actor->mNativeG2Profile==profile&&&profile->actor==r.actor&&
  profile->generation==r.binding.generation&&profile->root==r.sceneRoot&&
  profile->scene.owner==r.binding.messages.owner&&profile->scene.epoch==r.binding.messages.epoch,
  "actual Profile assignment and copied placement owner after lease");
 return {r.pendingInitializer,r.pendingGeneration,r.owner,r.row.mInfo,r.row.mIndex,r.placementId};
}
void retireSourceScenarioTakoboProfile(const NativeOriginalTakobo::Profile* profile){
 const int slot=scenarioTakoboProfileIndex(profile);if(slot<0)return; // POD pointer probe only.
 retireScenarioTakoboRecord(context.scenarioTakobo[slot]); // No active message/Avatar lease and no Profile/Ink/actor dereference.
}
}


namespace NativeOriginalStageComposition {
void requireSourceScenarioTakoboPlayerPosition(const NativeOriginalTakobo::Profile* profile){
 const int slot=scenarioTakoboProfileIndex(profile);scenarioTakoboNeed(slot>=0,"position requires unique Scenario Profile POD");
 auto& r=context.scenarioTakobo[slot];
 // Pointer/POD/Ready first: no SDK, Profile or actor field is borrowed here.
 scenarioTakoboPOD(r);
 scenarioTakoboNeed(r.state==ScenarioTakoboRecordState::Ready&&r.actor&&r.producer&&!r.bindingProducer,
  "player reads require completed genuine actor/Profile/Producer, never Initializing");
 scenarioTakoboLease(r);
 scenarioTakoboNeed(sourceScenarioTakoboProfileCurrent(profile),"actual current completed Scenario90 instance");
 NativeScenarioTakoboLedger::requirePrepared(r.producer,profile);
 // Last operation before the caller's unchanged native getter. This helper reads no position.
 NativeCompositionAvatarBoundary::requireDirectMarioPosition();
}
}


namespace NativeOriginalStageComposition {
void publishSourceScenarioTakoboFactoryActor(Takobo& actor,const JMapInfoIter& row,SourceScenarioTakoboCreationFunc actualCreator){
 const int slot=scenarioTakoboRowIndex(row);scenarioTakoboNeed(slot>=0&&scenarioTakoboActorIndex(&actor)<0,
  "unique exact placement and unpublished constructor pointer before SDK");
 auto& r=context.scenarioTakobo[slot];scenarioTakoboPOD(r);
 scenarioTakoboNeed(SourceScenarioTakoboPolicy::canPublish(r.state,r.actor!=nullptr,r.profile!=nullptr,
  r.producer!=nullptr,r.bindingProducer,r.factoryPublished),"single constructor-publication POD before SDK");
 scenarioTakoboNeed(sourceScenarioTakoboPlacement(row),"exact reserved row before constructor publication");
 scenarioTakoboLease(r);
 scenarioTakoboNeed(SourceScenarioTakoboPolicy::canPublish(r.state,r.actor!=nullptr,r.profile!=nullptr,
  r.producer!=nullptr,r.bindingProducer,r.factoryPublished),"single postconstructor publication before init");
 const auto* entry=NameObjFactory::getName2CreateFunc("Takobo",nullptr);
 scenarioTakoboNeed(actualCreator&&actualCreator==r.actualCreator&&entry&&entry->mName&&
  !std::strcmp(entry->mName,"Takobo")&&entry->mCreateFunc==actualCreator&&entry->mArchiveName&&
  !std::strcmp(entry->mArchiveName,"Takobo")&&NameObjFactory::getCreator("Takobo")==actualCreator&&
  !PlanetMapCreatorFunction::isRegisteredObj("Takobo"),"genuine exact original factory callback/archive");
 // This is the real constructor return pointer; no actor/Profile/endpoint field read.
 r.actor=&actor;r.factoryPublished=true;r.state=ScenarioTakoboRecordState::FactoryCreated;
}
void requireSourceScenarioTakoboTransportCurrent(const Takobo* actor,ScenarioTakoboTransport kind){
 const int slot=scenarioTakoboActorIndex(actor);scenarioTakoboNeed(slot>=0,"matched receiver POD before any SDK access");
 auto& r=context.scenarioTakobo[slot];
 scenarioTakoboPOD(r);
 scenarioTakoboNeed(r.state==ScenarioTakoboRecordState::Ready&&r.factoryPublished&&r.actualCreator&&
  r.profile&&r.producer&&!r.bindingProducer&&context.threadState.phase==NativeCompositionThreadPolicy::Phase::ExecutionBound&&
  context.threadState.execution==OSGetCurrentThread()&&context.threadScene&&context.threadController,
  "positive transport only actual completed execution-bound receiver");
 scenarioTakoboNeed(kind==ScenarioTakoboTransport::GeneralDispatch||kind==ScenarioTakoboTransport::Apart,
  "unknown transport tag has no source domain");
 // Apart has no qualified positive source/endpoint domain. Reject before any
 // Scene/actor/Profile/endpoint SDK borrow and never substitute a false result.
 if(kind==ScenarioTakoboTransport::Apart)
  scenarioTakoboNeed(false,"Unsupported ScenarioTakobo90 APART before inherited endpoint mutation");
 requireSourceCompositionExecution(*context.threadScene);
 scenarioTakoboLease(r);
 scenarioTakoboNeed(sourceScenarioTakoboProfileCurrent(r.profile),"actual current ready receiver after POD/lease");
 const auto life=NativeMarioFixture::observeLifecycle();
 scenarioTakoboNeed(life.stable&&life.generation==r.binding.generation&&life.init2Returned&&
  life.startReturned&&life.actorPresent,"actual completed init/start runtime, no forged Ready");
 NativeScenarioTakoboLedger::requirePrepared(r.producer,r.profile);
}
void retireSourceScenarioTakoboFactoryActor(const Takobo* actor){
 const int slot=scenarioTakoboActorIndex(actor);scenarioTakoboNeed(slot>=0,"matching genuine constructed actor before retirement");
 auto& r=context.scenarioTakobo[slot];
 // Shared exact POD retirement, no actor/Profile/scene/Avatar/message lease.
 // FactoryCreated/profileNULL tombstones; Profile destructor is idempotent later.
 retireScenarioTakoboRecord(r);
}
}


namespace NativeOriginalStageComposition {
namespace {
void scenarioTakoboDataOnlyPOD(const SceneDataInitializer* owner,unsigned long long generation){
 scenarioTakoboNeed(owner&&owner==context.initializer&&generation&&generation==context.generation&&
  context.state==Status::CommonAdmitted&&context.scenarioTakoboDataOnly&&context.ownerThread&&
  context.ownerThread==OSGetCurrentThread()&&context.threadState.origin==context.ownerThread&&
  context.threadState.phase==NativeCompositionThreadPolicy::Phase::Initializing&&
  scenarioTakoboPendingSet(true)&&scenarioOtherDataCountsComplete(),
  "both complete pending data-only Context/init thread/gen before SDK");
 for(const auto& r:context.scenarioTakobo)
  scenarioTakoboNeed(NativeScenarioTakoboTokenPolicy::dataOnly(scenarioTakoboTokenFacts(r),r.binding.messages),
   "per-record zero-credit empty-token policy before actual lifecycle");
 const auto life=NativeMarioFixture::observeLifecycle();
 scenarioTakoboNeed(life.stable&&life.generation==generation&&life.phase==NativeMarioFixture::LifecyclePhase::Constructed,
  "actual Constructed fixture lifecycle during initialization");
}
void scenarioTakoboDataOnlyResources(){
 scenarioTakoboNeed(sourceSupportInputPhaseValid(),"actual init named SDI, not execute scene");
 const auto* root=context.initializer->mDataHolder;
 scenarioTakoboNeed(scenarioTakoboLimits(NativeScenarioTakoboLedger::limits()),"actual readonly dynamic layout/source plan");
 for(auto& r:context.scenarioTakobo){
  scenarioTakoboNeed(root&&r.sceneRoot==root&&ownerFor(*root,r.row.mInfo)==r.owner&&
   scenarioTakoboProvenance(*root,*r.owner,r.row,&r.source),"pending actual sceneRoot/placementOwner/F4/member buffer");
  ScenarioTakoboFields f;scenarioTakoboNeed(inspectScenarioTakobo(r.row,f)==ScenarioTakoboStatus::DataQualified&&
   f.placementId==r.placementId&&f.variant==r.source.variant&&f.viewGroup==r.source.viewGroup&&
   f.generatorId==r.source.generatorId&&f.generatorProtocolUnproven==r.source.generatorProtocolUnproven&&
   scenarioTakoboSlot(r.owner,r.row.mInfo,r.row.mIndex,f.placementId)==r.slot&&
   scenarioTakoboProvenance(*root,*r.owner,r.row,&f),"pending exact source signature, not row/id whitelist");
  for(unsigned i=0;i<8;++i)scenarioTakoboNeed(f.args[i]==r.source.args[i],"raw source args unchanged");
  const auto* e=NameObjFactory::getName2CreateFunc("Takobo",nullptr);
  scenarioTakoboNeed(r.actualCreator&&e&&e->mName&&!std::strcmp(e->mName,"Takobo")&&
   e->mCreateFunc==r.actualCreator&&e->mArchiveName&&!std::strcmp(e->mArchiveName,"Takobo")&&
   NameObjFactory::getCreator("Takobo")==r.actualCreator&&!PlanetMapCreatorFunction::isRegisteredObj("Takobo"),
   "same actual factory/archive before token");
 }
}
void requireScenarioTakoboBoundEffects(){
 if(diagPlacement())return;
 const auto count=context.scenarioTakobo.size();
 scenarioTakoboNeed(count&&context.state==Status::ScenarioAdmitted&&!context.scenarioTakoboDataOnly&&
  context.scenarioTakoboStagedCount==count&&context.scenarioTakoboBoundCount==count&&context.scenarioTakoboActors==count&&
  context.ownerThread&&context.ownerThread==OSGetCurrentThread()&&NativeCompositionThreadPolicy::live(context.threadState.phase),
  "all actual Bound record POD before placement effects");
 for(const auto& r:context.scenarioTakobo)scenarioTakoboPOD(r);
 scenarioTakoboNeed(sourceSupportInputPhaseValid(),"actual bound named SDI scene before messages");
 const auto life=NativeMarioFixture::observeLifecycle();
 scenarioTakoboNeed(life.stable&&life.generation==context.generation,"actual bound generation");
 auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken queried;
 scenarioTakoboNeed(objects&&objects->mMessageHolder&&
  objects->mMessageHolder==context.scenarioTakobo.front().binding.messages.owner&&
  NativeSceneMessages::sceneToken(*objects->mMessageHolder,queried)==NativeSceneMessages::Status::Ok,
  "actual initialized message token at placement boundary");
 for(const auto& r:context.scenarioTakobo)
  scenarioTakoboNeed(NativeScenarioTakoboTokenPolicy::boundForEffects(scenarioTakoboTokenFacts(r),r.binding.messages,queried),
   "each exact bound token/own credit");
 scenarioTakoboNeed(context.pipeMessages.owner==queried.owner&&context.pipeMessages.epoch==queried.epoch,"actual message cache");
}
}
void requireSourceScenarioTakoboDataOnlyPhase(const SceneDataInitializer& owner,unsigned long long generation){
 if(diagPlacement())return;
 scenarioTakoboDataOnlyPOD(&owner,generation);
 scenarioTakoboDataOnlyResources(); // No MessageHolder/token query or actor creation.
}
void bindSourceScenarioTakoboSceneToken(SceneDataInitializer& owner,unsigned long long generation,const NativeSceneMessages::SceneToken& actualToken){
 if(diagPlacement()){
  auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken queried;
  if(objects&&objects->mMessageHolder&&NativeSceneMessages::sceneToken(*objects->mMessageHolder,queried)==NativeSceneMessages::Status::Ok)context.pipeMessages=queried;
  context.scenarioTakoboDataOnly=false;context.state=Status::ScenarioAdmitted;
  OSReport("[diag-admit] scenario admitted without whitelist\n");
  return;
 }
 scenarioTakoboDataOnlyPOD(&owner,generation);
 scenarioTakoboDataOnlyResources();
 scenarioTakoboNeed(NativeMarioFixture::sourceScenarioTakoboSceneMessagesCurrent(owner,generation,actualToken),
  "real post-initializeSceneMessages Fixture witness before token admission");
 auto* objects=MR::getGameSystemObjHolder();NativeSceneMessages::SceneToken queried;
 scenarioTakoboNeed(objects&&objects->mMessageHolder&&actualToken.owner==objects->mMessageHolder&&actualToken.epoch&&
  NativeSceneMessages::sceneToken(*objects->mMessageHolder,queried)==NativeSceneMessages::Status::Ok,
  "actual post-init message owner/token requery");
 for(const auto& r:context.scenarioTakobo)
  scenarioTakoboNeed(NativeScenarioTakoboTokenPolicy::canCommit(scenarioTakoboTokenFacts(r),r.binding.messages,
   actualToken,queried,context.pipeMessages),"validate every pending record before the first commit write");
 // Logical one-owner-thread commit: no fallible calls/callbacks between these writes.
 for(auto& r:context.scenarioTakobo){r.binding={&owner,generation,queried};r.tokenBound=true;r.ownCredit=1;}
 context.pipeMessages=queried;context.scenarioTakoboBoundCount=context.scenarioTakobo.size();
 context.scenarioTakoboActors=context.scenarioTakobo.size();
 context.scenarioTakoboDataOnly=false;context.state=Status::ScenarioAdmitted;
 // No actor/Profile/Producer/Ink/Ready/Avatar/reward exists or is granted here.
}
}
