#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/common-normal-spin-driver-v1/cpu-v2-owner/src/NativeSuperSpinDriverState.cpp"
#include "NativeSourceSupportBorrow.hpp"
#include "NativeSourceSupportPlay.hpp"
#include "NativeSuperSpinDriverState.hpp"
#include "NativeStageSpinBinding.hpp"
#include "NativeScenarioSpinDriverProfile.hpp"
#include "NativeScenarioSpinDriverRows.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "Game/MapObj/SuperSpinDriver.hpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/NPC/TalkNodeCtrl.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include "Game/AudioLib/CSSoundNameConverter.hpp"
#include "Game/AudioLib/AudSpeakerWrap.hpp"
#include "Game/AudioLib/AudSystem.hpp"
#include "Game/Speaker/SpkSystem.hpp"
#include "Game/Player/MarioAccess.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include "Game/Util/FileUtil.hpp"
#include "Game/Util/JMapInfo.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/GamePadUtil.hpp"
#include "Game/Util/SystemUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/TalkUtil.hpp"
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <JSystem/JAudio2/JASGlobal.hpp>
#include <revolution/os.h>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>

void nativeSpinRequire(bool condition,const char* why) {
 if(!condition) OSPanic(__FILE__,__LINE__,"original SuperSpinDriver: %s",why);
}
namespace {
struct Profile {int row,id,flight,path,camera,appear,message;float p[3],r[3],s[3];};
const Profile profiles[] = {
 {1,88,400,18,11,1040,2,{6066.9990234375f,-7328.6103515625f,-52268.3125f},{8.9122295379638672f,-54.62493896484375f,-5.3888440132141113f},{1.0f,1.0f,1.0f}},
 {3,86,240,8,14,1060,-1,{11620.0f,-4232.0f,-39960.0f},{80.793190002441406f,50.8553466796875f,-124.450439453125f},{1.0f,1.0f,1.0f}},
};
struct ExpectedSound {const char* object;const char* trigger;const char* label;int row,type;};
const ExpectedSound expectedSounds[] = {
 {"Mario","JumpObj","SE_PV_JUMP_JOY",20,0},
 {"Mario","JumpSV","SE_PV_JUMP_S",53,0},
 {"Mario","SpinAttack","SE_PM_SPIN_ATTACK",55,0},
 {"Mario","SpinDrvCoolDown","SE_PM_S_SPIN_DRV_COOL_DOWN",56,0},
 {"Mario","StarRingStart","SE_PV_S_SPIN_DRIVER",66,0},
 {"Mario","SupportTicoSpinDriverShoot","SE_SV_SUPPORTTICO_SPINDRV",79,0},
 {"SuperSpinDriver","OjSSpinDrvAppear","SE_OJ_S_SPIN_DRV_APPEAR",3368,0},
 {"SuperSpinDriver","OjLvSSpinDrvShine","SE_OJ_LV_S_SPIN_DRV_SHINE",3369,1},
 {"SuperSpinDriver","OjLvSpinDrvCapture","SE_OJ_LV_SPIN_DRV_CAPTURE",3370,1},
 {"SuperSpinDriver","OjSSpinDrvPrepJump","SE_OJ_S_SPIN_DRV_PREP_JUMP",3371,0},
 {"SuperSpinDriver","PmSpinDrvInWater1","SE_PM_SPIN_DRV_IN_WATER_1",3372,0},
 {"SuperSpinDriver","OjSSpinDrvJump","SE_OJ_S_SPIN_DRV_JUMP",3373,0},
 {"SuperSpinDriver","PmSpinDivInWater2","SE_PM_SPIN_DIV_IN_WATER_2",3374,0},
 {"SuperSpinDriver","SySpinDriverAppear","SE_SY_SPIN_DRIVER_APPEAR",3375,2},
 {"SuperSpinDriver","SySSpinDrvMeAlt","SE_SY_S_SPIN_DRV_ME_ALT",3376,2},
};
bool integer(const JMapInfoIter& row,const char* key,int expected) {s32 actual=0;return row.getValue<s32>(key,&actual)&&actual==expected;}
void requireResources() {
 auto* main=MR::receiveArchive("/ObjectData/SuperSpinDriver.arc");
 auto* shadow=MR::receiveArchive("/ObjectData/SuperSpinDriverShadow.arc");
 auto* path=MR::receiveArchive("/ObjectData/SpinDriverPath.arc");
 nativeSpinRequire(main&&shadow&&path,"native queue requests for main/shadow/path must exist before model/CSV init");
 struct Resource{JKRArchive* archive;const char* member;int bytes;};
 const Resource resources[]={
 {main,"appear.bck",448},
 {main,"freeze.bck",384},
 {main,"green.brk",320},
 {main,"nonactive.bck",512},
 {main,"pink.brk",320},
 {main,"start.bck",1312},
 {main,"superspindriver.bdl",16768},
 {main,"superspindriver.brk",320},
 {main,"superspindriver.btp",160},
 {main,"wait.bck",480},
 {main,"yellow.brk",320},
 {main,"actorinfo/superspindriver.banmt",128},
 {main,"actorinfo/shadow.bcsv",384},
 {shadow,"superspindrivershadow.bdl",6240},
 {path,"green.bti",16416},
 {path,"mask.bti",8224},
 {path,"normalcolor.bti",32800},
 {path,"pink.bti",16416},
 };
 for(const auto& r:resources){void* member=r.archive->getResource(r.member);nativeSpinRequire(member&&r.archive->getResSize(member)==r.bytes,"original member/size changed");}
 // These source assets select the real no-ActorInfo model fallback, not a generic InitActor approximation.
 for(const char* table:{"InitActor.bcsv","ActorInfo.bcsv","InitSensor.bcsv","InitCollision.bcsv","InitSwitch.bcsv","InitScale.bcsv"})
  nativeSpinRequire(!main->getResource(table),"unqualified InitActor suffix table");
 JMapInfo csv;nativeSpinRequire(csv.attach(main->getResource("actorinfo/shadow.bcsv")),"native ShadowCSV attach");
 nativeSpinRequire(csv.getNumEntries()==1,"ShadowCSV row count");JMapInfoIter row(&csv,0);
 const char* keys[]={"Name","GroupName","Joint","Type","Model"};
 const char* values[]={"\203{\203\212\203\205\201[\203\200\211e(\224\302\203\202\203f\203\213)","","Outside","VolumeFlatModel","SuperSpinDriverShadow"};
 for(unsigned i=0;i<5;++i){const char* value=nullptr;nativeSpinRequire(row.getValue<const char*>(keys[i],&value)&&value&&!std::strcmp(value,values[i]),"ShadowCSV strings changed");}
 const char* numeric[]={"DropLength","DropStart","FollowScale","SyncShow","Collision","Gravity","VolumeStart","VolumeEnd","VolumeCut"};
 const float expected[]={1000,50,0,1,0,0,0,0,0};
 for(unsigned i=0;i<9;++i){
  if(i==2||i==3||i==4||i==5||i==8){s32 value=123;nativeSpinRequire(row.getValue<s32>(numeric[i],&value)&&float(value)==expected[i],"ShadowCSV integer parameter changed");}
  else{float value=123;nativeSpinRequire(row.getValue<float>(numeric[i],&value)&&value==expected[i],"ShadowCSV float parameter changed");}
 }
}
}
namespace NativeOriginalStageComposition {
SpinBindingStatus inspectCommonSpin(const JMapInfoIter& row,SpinBindingFields& out) {
 out={};const char* name=nullptr;
 if(!row.isValid()||!row.getValue<const char*>("name",&name)||!name||std::strcmp(name,"SuperSpinDriver"))return SpinBindingStatus::WrongName;
 if(!row.getValue<s32>("l_id",&out.placementId)){out.failedField="l_id";return SpinBindingStatus::UnsupportedFields;}
 const Profile* profile=nullptr;for(const auto& p:profiles)if(row.mIndex==p.row&&out.placementId==p.id)profile=&p;
 if(!profile){out.failedField="row/l_id";return SpinBindingStatus::UnsupportedFields;}
 struct Field {const char* key;int value;};
 const Field fields[]={{"Obj_arg0",profile->flight},{"Obj_arg1",500},{"Obj_arg2",-1},{"Obj_arg3",3},{"Obj_arg4",-1},{"Obj_arg5",0},{"Obj_arg6",-1},{"Obj_arg7",0},
  {"CommonPath_ID",profile->path},{"CameraSetId",profile->camera},{"SW_APPEAR",profile->appear},{"MessageId",profile->message},
  {"SW_A",-1},{"SW_B",-1},{"SW_DEAD",-1},{"SW_AWAKE",-1},{"SW_PARAM",-1},{"CastId",-1},{"ViewGroupId",-1},{"ClippingGroupId",-1},{"DemoGroupId",-1},{"MapParts_ID",-1},{"ShapeModelNo",-1},{"GroupId",-1}};
 for(const auto& f:fields)if(!integer(row,f.key,f.value)){out.failedField=f.key;return SpinBindingStatus::UnsupportedFields;}
 const char* coords[][3]={{"pos_x","pos_y","pos_z"},{"dir_x","dir_y","dir_z"},{"scale_x","scale_y","scale_z"}};
 float* actual[]={out.position,out.rotation,out.scale};const float* expected[]={profile->p,profile->r,profile->s};
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)if(!row.getValue<float>(coords[i][j],&actual[i][j])||!std::isfinite(actual[i][j])||actual[i][j]!=expected[i][j]){
  out.failedField=coords[i][j];return SpinBindingStatus::UnsupportedFields;}
 s32 follow=-1;row.getValue<s32>("FollowId",&follow);if(follow!=-1){out.failedField="FollowId";return SpinBindingStatus::UnsupportedFields;}
 out.flightTime=profile->flight;out.pathId=profile->path;out.cameraId=profile->camera;out.appear=profile->appear;out.messageId=profile->message;
 // Host profile is stricter than virtual WPAD. Only the already-published SDI owner/input is queried; no actor or row-zone singleton.
 const auto input=inspectSourceSupportInput();
 if(input!=SupportInputStatus::KeyboardMouseOnly){
  switch(input){
   case SupportInputStatus::SubsystemNotInitialized:out.failedField="SDL-GAMEPAD-not-initialized";break;
   case SupportInputStatus::InventoryError:out.failedField="SDL-gamepad-inventory-error";break;
   case SupportInputStatus::GamepadPresent:out.failedField="SDL-recognized-gamepad-present";break;
   case SupportInputStatus::VirtualSecondConnected:out.failedField="native-virtual-pad1-connected";break;
   default:out.failedField="native-virtual-pad1-owner-missing";break;
  }return SpinBindingStatus::MissingRuntimeDependency;
 }
 if(!MR::isFileExist("/LayoutData/SupportPlayGuidance.arc",false)||!MR::isFileExist("/LayoutData/IconAButton.arc",false)){
  out.failedField="SupportPlayGuidance/IconAButton-original-layout";return SpinBindingStatus::MissingResource;
 }
 return SpinBindingStatus::Qualified;
}
int scenarioSpinDriverTupleIndex(const JMapInfoIter& row,ScenarioSpinDriverProfile& out) {
 out={};const int tuple=NativeScenarioSpinDriverRows::match(row);
 if(tuple<0)return -1;
 out.tupleIndex=tuple;out.row=row.mIndex;out.placementId=NativeScenarioSpinDriverRows::rows[tuple].id;
 out.zoneName="IslandFleetGalaxy";out.member="/jmp/placement/layera/objinfo";
 return tuple;
}
SpinBindingStatus inspectScenarioSpin(const JMapInfoIter& row,SpinBindingFields& out) {
 out={};ScenarioSpinDriverProfile profile;
 if(scenarioSpinDriverTupleIndex(row,profile)<0){out.failedField="Scenario-row/schema/fields";return SpinBindingStatus::UnsupportedFields;}
 out.placementId=profile.placementId;
 row.getValue<s32>("Obj_arg0",&out.flightTime);row.getValue<s32>("CommonPath_ID",&out.pathId);
 row.getValue<s32>("CameraSetId",&out.cameraId);row.getValue<s32>("SW_APPEAR",&out.appear);row.getValue<s32>("MessageId",&out.messageId);
 const char* coords[][3]={{"pos_x","pos_y","pos_z"},{"dir_x","dir_y","dir_z"},{"scale_x","scale_y","scale_z"}};
 float* actual[]={out.position,out.rotation,out.scale};
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j)row.getValue<float>(coords[i][j],&actual[i][j]);
 // Host profile is stricter than virtual WPAD. Only the already-published SDI owner/input is queried; no actor or row-zone singleton.
 const auto input=inspectSourceSupportInput();
 if(input!=SupportInputStatus::KeyboardMouseOnly){
  switch(input){
   case SupportInputStatus::SubsystemNotInitialized:out.failedField="SDL-GAMEPAD-not-initialized";break;
   case SupportInputStatus::InventoryError:out.failedField="SDL-gamepad-inventory-error";break;
   case SupportInputStatus::GamepadPresent:out.failedField="SDL-recognized-gamepad-present";break;
   case SupportInputStatus::VirtualSecondConnected:out.failedField="native-virtual-pad1-connected";break;
   default:out.failedField="native-virtual-pad1-owner-missing";break;
  }return SpinBindingStatus::MissingRuntimeDependency;
 }
 if(!MR::isFileExist("/LayoutData/SupportPlayGuidance.arc",false)||!MR::isFileExist("/LayoutData/IconAButton.arc",false)){
  out.failedField="SupportPlayGuidance/IconAButton-original-layout";return SpinBindingStatus::MissingResource;
 }
 return SpinBindingStatus::Qualified;
}
}
NativeSuperSpinDriverState::NativeSuperSpinDriverState(SuperSpinDriver& actor,const JMapInfoIter& row) {
 NativeOriginalStageComposition::requirePlacement();
 NativeOriginalStageComposition::SpinBindingFields fields;
 NativeOriginalStageComposition::ScenarioSpinDriverProfile scenarioProfile;
 if(NativeOriginalStageComposition::scenarioSpinDriverTupleIndex(row,scenarioProfile)>=0){
  NativeOriginalStageComposition::requireScenarioSpinDriverPlacement(row);
  nativeSpinRequire(NativeOriginalStageComposition::inspectScenarioSpin(row,fields)==NativeOriginalStageComposition::SpinBindingStatus::Qualified,"unqualified source Scenario row");
 }else nativeSpinRequire(NativeOriginalStageComposition::inspectCommonSpin(row,fields)==NativeOriginalStageComposition::SpinBindingStatus::Qualified,"unqualified source row");
 nativeSpinRequire(actor.mColor==0&&MR::getPlacedZoneId(row)==0,"source yellow/root placement owner");
 auto* objects=MR::getGameSystemObjHolder();auto* holder=objects?objects->mMessageHolder:nullptr;
 nativeSpinRequire(holder&&NativeSceneMessages::sceneToken(*holder,messages)==NativeSceneMessages::Status::Ok&&messages.owner==holder&&messages.epoch,"scene messages not initialized before actor placement");
 supportPlay=&NativeOriginalStageComposition::requireSourceSupportPlayOwner();
 nativeSpinRequire(NativeOriginalStageComposition::sourceSupportBorrowValid(supportPlay,messages)&&!supportPlay->active(),"actual SupportPlay owner not inactive");
 followMatrix.identity();
 const char* stage=MR::getCurrentStageName();nativeSpinRequire(stage&&!std::strcmp(stage,"IslandFleetGalaxy")&&MR::getCurrentScenarioNo()==1,"unsupported stage/scenario");
 shortMotion=!std::strcmp(stage,"PeachCastleGalaxy")&&(MR::getCurrentScenarioNo()==1||MR::getCurrentScenarioNo()==3);
 requireResources();
 actionArchive=MR::mountArchive("/AudioRes/Info/ActionSound.arc",nullptr);nativeSpinRequire(actionArchive,"original ActionSound archive missing");
 JMapInfo table;nativeSpinRequire(table.attach(actionArchive->getResource("ActionSound.bcsv")),"actual ActionSound member missing");
 converter=AudSingletonHolder<AudSoundNameConverter>::get();nativeSpinRequire(converter,"real sound converter unavailable");
 for(unsigned e=0;e<15;++e){const auto& expected=expectedSounds[e];unsigned matches=0;
  for(int i=0;i<table.getNumEntries();++i){JMapInfoIter r(&table,i);const char* object=nullptr;const char* trigger=nullptr;
   nativeSpinRequire(r.getValue<const char*>("ObjName",&object)&&object,"ActionSound object unavailable");if(std::strcmp(object,expected.object))continue;
   nativeSpinRequire(r.getValue<const char*>("TriggerName",&trigger)&&trigger,"ActionSound trigger unavailable");if(std::strcmp(trigger,expected.trigger))continue;++matches;
   const char* label=nullptr;const char* joint=nullptr;
   nativeSpinRequire(i==expected.row&&r.getValue<const char*>("SoundLabel",&label)&&label&&!std::strcmp(label,expected.label)&&r.getValue<const char*>("JointName",&joint)&&joint&&!*joint,"ActionSound row/label/joint changed");
   const char* keys[]={"TriggerType","SoundType","StartFrame","EndFrame","PitchChangeType","VolumeChangeType"};const int values[]={-1,expected.type,0,-1,-1,-1};
   for(unsigned k=0;k<6;++k)nativeSpinRequire(integer(r,keys[k],values[k]),"ActionSound dispatch parameters changed");
   for(unsigned k=1;k<=4;++k){char key[40];float value=1;std::snprintf(key,sizeof(key),"PitchChangeArg%u",k);nativeSpinRequire(r.getValue<float>(key,&value)&&value==0,"ActionSound pitch changed");
    std::snprintf(key,sizeof(key),"VolumeChangeArg%u",k);nativeSpinRequire(r.getValue<float>(key,&value)&&value==0,"ActionSound volume changed");}
   sounds[e]={object,trigger,label,expected.type,converter->getSoundID(label)};nativeSpinRequire(!sounds[e].id.isAnonymous(),"real ActionSound label unresolved");
  }nativeSpinRequire(matches==1,"ActionSound row missing or ambiguous");
 }
}
NativeSuperSpinDriverState::~NativeSuperSpinDriverState(){delete followValidator;followValidator=nullptr;talk=nullptr;messages={};}
void NativeSuperSpinDriverState::validate() const {
 nativeSpinRequire(NativeOriginalStageComposition::requested(),"stale original profile");
 auto* objects=MR::getGameSystemObjHolder();auto* holder=objects?objects->mMessageHolder:nullptr;
 NativeSceneMessages::SceneToken now;
 nativeSpinRequire(holder&&holder==messages.owner&&NativeSceneMessages::sceneToken(*holder,now)==NativeSceneMessages::Status::Ok&&now.epoch==messages.epoch,"scene message lifetime invalidated");
 nativeSpinRequire(converter&&converter==AudSingletonHolder<AudSoundNameConverter>::get(),"sound converter lifetime changed");
 nativeSpinRequire(NativeOriginalStageComposition::sourceSupportBorrowValid(supportPlay,messages),"stale SupportPlay borrowed owner before dereference");
 nativeSpinRequire(!supportPlay->active(),"actual SupportPlay activity outside inactive profile");
}
void NativeSuperSpinDriverState::requireNormalPlayer(const LiveActor* candidate) const {
 validate();auto* player=MarioAccess::getPlayerActor();
 nativeSpinRequire(player&&(!candidate||candidate==player)&&MR::isPlayerElementModeNormal(),"unsupported actor/avatar before bind effects");
 nativeSpinRequire(!MR::isConnectedWPad(WPAD_CHAN1),"2P outside exact normal-player profile");
}
void NativeSuperSpinDriverState::sound(SuperSpinDriver& actor,const char* object,const char* trigger) const {
 validate();const Sound* match=nullptr;
 for(const auto& s:sounds)if(!std::strcmp(s.object,object)&&!std::strcmp(s.trigger,trigger))match=&s;
 nativeSpinRequire(match&&!match->id.isAnonymous()&&u32(converter->getSoundID(match->label))==u32(match->id),"unqualified ActionSound or converter identity");
 LiveActor* owner=&actor;
 if(!std::strcmp(object,"Mario")){requireNormalPlayer();owner=MarioAccess::getPlayerActor();nativeSpinRequire(owner&&owner->mSoundObject,"actual Mario sound owner missing");}
 nativeSpinRequire(owner->mSoundObject,"actor sound owner missing");
 if(match->type==0)MR::startSound(owner,match->id,-1,-1);
 else if(match->type==1)MR::startLevelSound(owner,match->id,-1,-1,-1);
 else if(match->type==2){auto* system=AudSystem::get();nativeSpinRequire(system&&system->mSystemSeObject,"actual SystemSE owner missing");MR::startSystemSE(match->id,-1,-1);}
 else nativeSpinRequire(false,"unsupported ActionSound type");
}
void NativeSuperSpinDriverState::csSound(const char* cue,const char* fallback) const {
 validate();auto* system=AudSystem::get();nativeSpinRequire(system,"actual AudSystem missing");
 if(system->isHomeButtonMenuActive())return; // Actual G2 wrapper guard, not a forced Home/mute state.
 if(AudSpeakerWrap::isPlayable(-1)){
  auto* speaker=JASGlobalInstance<SpkSystem>::getInstance();auto* names=AudSingletonHolder<CSSoundNameConverter>::get();
  nativeSpinRequire(speaker&&system->mSpkSystem==speaker&&speaker->mData&&speaker->mData->isValid()&&names,"actual speaker/converter owner missing");
  const int id=s32(names->getSoundID(cue));const auto& table=speaker->mData->mTable;
  nativeSpinRequire(names->mNumSounds==41&&names->mSoundHashes&&table.mInitialized&&table.mResourceCount==41&&table.mParameters&&table.mNames&&id>=0&&id<41&&table.mNames[id]&&!std::strcmp(table.mNames[id],cue)&&names->mSoundHashes[id].mName==table.mNames[id]&&names->mSoundHashes[id].mSoundID==u32(id),"actual CS cue/table provenance invalid");
  const bool isBind=cue&&!std::strcmp(cue,"CS_SPIN_BIND");
  const bool isDrive=cue&&!std::strcmp(cue,"CS_SPIN_DRIVE_LONG");
  nativeSpinRequire(isBind||isDrive,"CS cue outside the two source Spin calls");
  const int expectedId=isBind?19:8;const unsigned expectedOffset=isBind?126528:37152;const int expectedBytes=isBind?8894:13022;
  const auto& parameter=table.mParameters[id];const int waveId=u16(parameter.mWaveID);const auto& wave=speaker->mData->mWave;
  nativeSpinRequire(id==expectedId&&waveId==expectedId&&parameter._2==120&&parameter.mVolume==(isBind?19:122)&&u16(parameter.mReleaseTime)==(isBind?250:200),"original CS parameters changed");
  nativeSpinRequire(wave.mResource&&speaker->mData->mArchive&&speaker->mData->mArchive->getResSize(wave.mResource)==311072,"actual CS wave resource missing");
  const auto* header=wave.getWaveData(waveId);
  const auto base=reinterpret_cast<std::uintptr_t>(wave.mResource),address=reinterpret_cast<std::uintptr_t>(header);
  nativeSpinRequire(address>=base&&address-base==expectedOffset&&wave.getWaveSize(waveId)==expectedBytes&&wave.getLoopStartPos(waveId)==0xffffffffu&&wave.getLoopEndPos(waveId)==0xffffffffu&&wave.getWave(waveId)&&expectedOffset+sizeof(WaveData)+unsigned(expectedBytes)<=311072,"actual CS source wave/header bounds");
  // Source extras (channel0,delay0,gain1) select the native two-argument default path, proved for these parameters.
  AudSpeakerWrap::start(id,0);
 }else if(fallback){auto id=converter->getSoundID(fallback);nativeSpinRequire(!id.isAnonymous()&&system->mSystemSeObject,"CS real fallback SystemSE missing");MR::startSystemSE(id,-1,-1);}
}
