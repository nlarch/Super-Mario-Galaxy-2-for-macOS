#include <cstdlib>
#include "NativeCompositionPipeRuntime.hpp"
#include "NativeCompositionPipeScene.hpp"
#include "NativeStageEarthenPipeBinding.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeSourceSupportPlay.hpp"
#include "ExactPipeTables.hpp"
#include "Game/MapObj/EarthenPipe.hpp"
#include "Game/Scene/SceneDataInitializer.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/System/ResourceInfo.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include "Game/AudioLib/AudWrap.hpp"
#include "Game/Util.hpp"
#include <JSystem/JKernel/JKRArchive.hpp>
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <cmath>
#include <cstring>
#include <cstdio>
namespace NativeCompositionPipe {
using namespace NativeOriginalStageComposition;
namespace {
void require(bool yes,const char* what){if(!yes)OSPanic(__FILE__,__LINE__,"composition EarthenPipe: %s",what);}
struct Record {
 EarthenPipe* actor=nullptr;
 const StageDataHolder* owner=nullptr;
 JMapInfoIter row;
 EarthenPipeBindingFields fields;
 bool initialized=false;
 const char* savedBgmName=nullptr;int savedBgmState=-1;
};
struct Cue {const char* label=nullptr;unsigned id=~0u;int type=-1;};
struct State {
 EarthenPipeSceneBinding scene;
 Record records[4];
 unsigned mask=0;
 EarthenPipe* bound=nullptr;
 const MarioActor* mario=nullptr;
 unsigned silhouette=0;
 bool followPaused=false;
 JKRArchive* actionArchive=nullptr;
 JMapInfo actionTable;
 Cue cues[3];
 bool soundsReady=false;
 AudAnmSoundObject* soundOwner=nullptr;
};
State state;
bool same(const EarthenPipeSceneBinding& a,const EarthenPipeSceneBinding& b){
 return a.initializer==b.initializer&&a.generation==b.generation&&a.messages.owner==b.messages.owner&&a.messages.epoch==b.messages.epoch;
}
State& current(){
 const auto scene=requireEarthenPipeScene(); // Owner phase/thread before any cached resource/actor borrow.
 if(!state.scene.generation||!earthenPipeSceneCurrent(state.scene)){state=State{};state.scene=scene;}
 require(same(state.scene,scene),"actual SDI/generation/message epoch changed");
 return state;
}
Record& record(State& s,const EarthenPipe* actor){
 require(actor!=nullptr,"NULL Pipe identity is not an initialized source actor");
 for(auto& r:s.records)if(r.actor==actor)return r;
 require(false,"foreign/uninitialized Pipe identity");return s.records[0];
}
bool finite(MtxPtr m){
 if(!m)return false;
 for(int r=0;r<3;++r)for(int c=0;c<4;++c)if(!std::isfinite(m[r][c]))return false;
 return true;
}
MarioActor& player(State& s){
 auto* holder=MR::getMarioHolder();auto* mario=holder?holder->getMarioActor():nullptr;
 require(mario&&mario->getSensor("body")&&mario->getSensor("body")->mHost==mario,"actual normal Mario owner/body missing");
 require(!s.mario||s.mario==mario,"Mario owner changed within source scene");
 s.mario=mario;
 require(!requireSourceSupportPlayOwner().active(),"active support player is outside this Pipe profile");
 return *mario;
}
void mediator(State& s,bool complete){
 require(MR::isExistSceneObj(SceneObj_EarthenPipeMediator),"native mediator not created");
 auto* m=MR::getSceneObj<EarthenPipeMediator>(SceneObj_EarthenPipeMediator);
 require(m&&m->mPipeEntries&&m->mNumEntries>=1&&m->mNumEntries<=2,"actual native mediator count/storage");
 unsigned seen=0;
 for(int i=0;i<m->mNumEntries;++i){
  const auto& e=m->mPipeEntries[i];
  require(e.mPipeID==0||e.mPipeID==1,"foreign native mediator key");
  require(!(seen&(1u<<e.mPipeID)),"duplicate native mediator key");seen|=1u<<e.mPipeID;
  require(e._0,"native mediator first actor missing");
  auto& first=record(s,e._0);require(first.fields.pairKey==e.mPipeID,"mediator first source key");
  if(e._4){auto& second=record(s,e._4);require(&first!=&second&&second.fields.pairKey==e.mPipeID&&e._0->_B0==e._4&&e._4->_B0==e._0,"native reciprocal pair differs");}
  if(complete)require(e._4&&first.initialized&&record(s,e._4).initialized,"native pair incomplete");
 }
 if(complete)require(s.mask==15&&m->mNumEntries==2&&seen==3,"four actual source actors not fully initialized");
}
void bgmCurrent(State& s){
 require(std::getenv("PETARI_DIAG_PLACEMENT")||!AudWrap::getStageBgm(),"present stage BGM needs typed G2 capture/restore before bind");
 for(const auto& r:s.records)require(!r.savedBgmName&&r.savedBgmState==-1,"nonfresh source BGM capture context");
}
void mate(State& s,EarthenPipe& pipe){
 mediator(s,true);auto& r=record(s,&pipe);
 require(r.initialized&&pipe._B0&&pipe._B0->_B0==&pipe&&pipe.mPipeMode==0&&pipe._B0->mPipeMode==0,"actual source mate/mode");
 auto& other=record(s,pipe._B0);require(other.fields.pairKey==r.fields.pairKey,"source pair key differs");
}
void archive(JKRArchive& a){
 struct Item{const char* name;unsigned bytes;};
 const Item items[]={{"/earthenpipe.bdl",17696},{"/earthenpipe.brk",576},{"/earthenpipe.kcl",2684},{"/earthenpipe.pa",288},{"/collisionversion",7},{"/earthenpipes.kcl",8978},{"/earthenpipes.pa",416},{"/demofromearthenpipe.bck",480},{"/actorinfo/initswitch.bcsv",160},{"/actorinfo/padandcameractrl.bcsv",352}};
 for(const auto& i:items){auto* p=a.getResource(i.name);require(p&&a.getResSize(p)==i.bytes,"actual original EarthenPipe member size");}
}
void prepareSounds(State& s){
 auto& mario=player(s);require(mario.mSoundObject,"real Mario sound owner missing");
 if(s.soundsReady)return;
 s.actionArchive=MR::receiveArchive("/AudioRes/Info/ActionSound.arc");
 require(s.actionArchive,"native-requested ActionSound archive unavailable");
 void* data=s.actionArchive->getResource("ActionSound.bcsv");require(data,"ActionSound native member missing");s.actionTable.attach(data);
 struct Expected{const char* object;const char* trigger;const char* label;int row;int type;};
 const Expected expected[]={{"Mario","JumpMM","SE_PM_JUMP_M",54,0},{"Mario","JumpObj","SE_PV_JUMP_JOY",20,0},{"EarthenPipe","DmDokanWarp","SE_DM_DOKAN_WARP",3043,2}};
 auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();require(converter,"actual JAS converter missing");
 for(unsigned e=0;e<3;++e){
  unsigned matches=0;
  for(int i=0;i<s.actionTable.getNumEntries();++i){
   JMapInfoIter row(&s.actionTable,i);const char* object=nullptr;const char* trigger=nullptr;
   require(row.getValue<const char*>("ObjName",&object)&&object,"ActionSound object missing");
   if(std::strcmp(object,expected[e].object))continue;
   require(row.getValue<const char*>("TriggerName",&trigger)&&trigger,"ActionSound trigger missing");
   if(std::strcmp(trigger,expected[e].trigger))continue;
   ++matches;require(i==expected[e].row,"original ActionSound source index");
   const char* label=nullptr;const char* joint=nullptr;
   require(row.getValue<const char*>("SoundLabel",&label)&&label&&!std::strcmp(label,expected[e].label)&&row.getValue<const char*>("JointName",&joint)&&joint&&!*joint,"ActionSound label/joint");
   const char* keys[]={"TriggerType","SoundType","StartFrame","EndFrame","PitchChangeType","VolumeChangeType"};
   const int values[]={-1,expected[e].type,0,-1,-1,-1};
   for(unsigned k=0;k<6;++k){int v=99;require(row.getValue<int>(keys[k],&v)&&v==values[k],"ActionSound source type/parameters");}
   for(unsigned k=1;k<=4;++k){char key[40];float v=1;std::snprintf(key,sizeof(key),"PitchChangeArg%u",k);require(row.getValue<float>(key,&v)&&v==0,"ActionSound pitch");std::snprintf(key,sizeof(key),"VolumeChangeArg%u",k);require(row.getValue<float>(key,&v)&&v==0,"ActionSound volume");}
   s.cues[e]={label,static_cast<unsigned>(converter->getSoundID(label)),expected[e].type};require(s.cues[e].id!=~0u,"real JAS source label unresolved");
  }
  require(matches==1,"ActionSound source row missing/ambiguous");
 }
 s.soundOwner=mario.mSoundObject;s.soundsReady=true;
}
void soundCurrent(State& s){
 prepareSounds(s);require(s.mario&&s.soundOwner&&s.mario->mSoundObject==s.soundOwner,"actual Mario sound owner changed");auto* converter=AudSingletonHolder<AudSoundNameConverter>::get();require(converter,"actual converter disappeared");
 for(const auto& c:s.cues)require(c.label&&c.id!=~0u&&static_cast<unsigned>(converter->getSoundID(c.label))==c.id,"actual sound converter identity changed");
}
}
void begin(EarthenPipe& pipe,const JMapInfoIter& row){
 auto& s=current();auto* root=s.scene.initializer->mDataHolder;
 require(root&&root->mZoneID==0,"actual published source StageDataHolder");
 auto* owner=root->findPlacedStageDataHolder(row);require(owner,"actual placed owner/ranges unavailable");
 EarthenPipeBindingFields fields;
 require(inspectEarthenPipe(*owner,row,fields)==EarthenPipeBindingStatus::Qualified&&fields.tupleIndex<4,"source placement is not one of four exact active Pipe rows");
 const unsigned bit=1u<<fields.tupleIndex;require(!(s.mask&bit),"duplicate native Pipe tuple");
 for(const auto& r:s.records)require(r.actor!=&pipe,"actor identity reused within generation");
 require(!pipe.mModelManager&&!pipe.mSpine&&!pipe.mStageSwitchCtrl,"Pipe init called after effects");
 auto* native=MR::receiveArchive("/ObjectData/EarthenPipe.arc");require(native,"native-requested EarthenPipe archive unavailable before model");archive(*native);
 auto& r=s.records[fields.tupleIndex];r.actor=&pipe;r.owner=owner;r.row=row;r.fields=fields;s.mask|=bit;
}
void requireActor(const EarthenPipe* pipe){auto& s=current();record(s,pipe);}
void prepareInitProfile(EarthenPipe& pipe,const JMapInfoIter& row){
 auto& s=current();auto& r=record(s,&pipe);
 require(r.row.mInfo==row.mInfo&&r.row.mIndex==row.mIndex,"source init row changed");
 const char* jp=MR::getJapaneseObjectName("EarthenPipe");
 require(NativeOriginalPipeInit::Detail::equalText(jp,"\x93\x79\x8a\xc7")&&NativeOriginalPipeInit::Detail::equalText(pipe.mName,jp),"native Japanese Pipe identity");
 require(pipe.mModelManager&&!pipe.mStageSwitchCtrl,"actual model/init switch order");
 auto* h=MR::getResourceHolder(&pipe);
 require(h&&h->mFileInfoTable&&h->mModelResTable&&h->mModelResTable->mCount&&NativeOriginalPipeInit::Detail::equalText(h->getModelName(),"EarthenPipe")&&h->mBrkResTable&&h->mBrkResTable->isExistRes("EarthenPipe")&&h->mMotionResTable&&h->mMotionResTable->isExistRes("DemoFromEarthenPipe"),"native model/BRK/motion resource profile");
 auto* sw=h->mFileInfoTable->findFileInfo("InitSwitch.bcsv");auto* pad=h->mFileInfoTable->findFileInfo("PadAndCameraCtrl.bcsv");require(sw&&pad,"actual ActorInfo suffixes missing");
 JMapInfo swTable,padTable;
 require(NativeOriginalPipeInit::Detail::switchTable(sw->mResource,sw->_4,swTable)&&NativeOriginalPipeInit::Detail::padTable(pad->mResource,pad->_4,padTable),"actual source InitSwitch/Pad table bytes");
 auto* ctrl=pipe.mCameraCtrl;
 require(ctrl&&ctrl->_0==pipe.mModelManager&&ctrl->_4==&pipe.mPosition&&ctrl->_8==h&&!ctrl->_C&&NativeOriginalPipeInit::Detail::padInfo(padTable,ctrl->mInfo,ctrl->mInfoNum),"native Pad controller provenance");
 const bool a=MR::useStageSwitchReadA(&pipe,row),b=MR::useStageSwitchWriteB(&pipe,row);
 require(!a&&!b&&!pipe.mStageSwitchCtrl,"absent source A/B branch changed");
}
void finish(EarthenPipe& pipe){
 auto& s=current();auto& r=record(s,&pipe);require(!r.initialized,"duplicate native init finish");
 require(pipe.mScale.x==1&&pipe.mScale.y==1&&pipe.mScale.z==1&&pipe.mCameraInfo&&finite(pipe.getBaseMtx())&&pipe.getSensor("binder")&&pipe.mCollisionParts&&MR::getJ3DModel(&pipe)&&MR::getBrkFrame(&pipe)==r.fields.brkFrame,"actual native Pipe model/camera/BRK/physics");
 require(pipe.mPipeMode==0&&!pipe.mIsIgnoreGravity&&pipe.mHorizExitForce==5&&pipe.mVertExitForce==20&&pipe.mMusicChangeIdx==-1&&pipe.mMusicState==-1&&!pipe.mPipeStreamModel,"unqualified source argument branch");
 r.initialized=true;mediator(s,false);
 OSReport("[native-composition-pipe-init] generation=%llu tuple=%u id=%d pairKey=%d camera=%d rawArg7=%d brkFrame=%d actor=%p mate=%p sourceOwner=%p nativeQueue=1\n",s.scene.generation,r.fields.tupleIndex,r.fields.placementId,r.fields.pairKey,r.fields.cameraSetId,r.fields.args[7],r.fields.brkFrame,&pipe,pipe._B0,r.owner);
}
void requireBeforeBind(EarthenPipe& pipe,HitSensor* sender,HitSensor* receiver){
 auto& s=current();mate(s,pipe);bgmCurrent(s);auto& mario=player(s);
 require(!s.bound,"another source Pipe owns the current bind");
 require(sourceCoinFollowPassReady(s.scene),"source Coin FollowPass not seeded by native initAfterPlacement");
 soundCurrent(s);
 require(sender&&sender==mario.getSensor("body")&&sender->mHost==&mario&&sender->mType==ATYPE_PLAYER&&receiver&&receiver==pipe.getSensor("binder")&&receiver->mHost==&pipe&&receiver->mType==ATYPE_BINDER&&receiver->isValid(),"normal Mario body/native Pipe binder provenance");
 require(!MR::isDead(&pipe)&&!MR::isDead(pipe._B0),"native paired Pipe dead at entry");s.bound=&pipe;
}
void requireBound(EarthenPipe& pipe){
 auto& s=current();mate(s,pipe);bgmCurrent(s);auto& mario=player(s);
 require(s.bound==&pipe&&pipe.mHostActor==&mario&&pipe.getSensor("binder")&&pipe.getSensor("binder")->mHost==&pipe,"actual bound Mario/source Pipe");soundCurrent(s);
}
void noteInFirstStep(EarthenPipe& pipe){requireBound(pipe);}
void noteOutFirstStep(EarthenPipe& pipe){requireBound(pipe);}
void cancelBound(EarthenPipe& pipe){requireBound(pipe);current().bound=nullptr;}
void requireNullBgmDecision(EarthenPipe& pipe,const char*){requireBound(pipe);require(pipe._B0->mMusicChangeIdx==-1&&pipe._B0->mMusicState==-1,"source negative BGM early-return profile");}
void pauseFollowBeforeOut(EarthenPipe& pipe){requireBound(pipe);auto& s=current();pauseSourceCoinFollowPass(s.scene);s.followPaused=true;}
void prepareRelease(EarthenPipe& pipe){requireBound(pipe);auto& s=current();require(s.followPaused&&finite(pipe._B0->getBaseMtx()),"source release without native pause/target");resumeAndClearSourceCoinFollowPass(s.scene);s.followPaused=false;}
void logReleaseGeometry(EarthenPipe& pipe,float x,float y,float z){requireBound(pipe);require(std::isfinite(x)&&std::isfinite(y)&&std::isfinite(z),"source launch velocity not finite");}
void startWarpSound(EarthenPipe& pipe){requireBound(pipe);auto& s=current();require(s.cues[2].type==2,"source warp type");MR::startSystemSE(JAISoundID(s.cues[2].id),-1,-1);}
void startReleaseSounds(EarthenPipe& pipe){requireBound(pipe);auto& s=current();auto& mario=player(s);for(unsigned i=0;i<2;++i){require(s.cues[i].type==0,"source jump sound type");MR::startSound(&mario,JAISoundID(s.cues[i].id),-1,-1);}}
void armSilhouetteTimer(EarthenPipe& pipe,std::uint32_t n){requireBound(pipe);require(n==5,"source silhouette timer count");auto& s=current();s.silhouette=n;s.bound=nullptr;}
void tickSilhouetteTimer(const MarioActor* actor){auto& s=current();if(s.mask!=15)return;for(const auto& r:s.records)if(!r.initialized)return;require(&player(s)==actor,"timer on foreign Mario");if(s.silhouette)--s.silhouette;}
bool suppressSilhouette(const MarioActor* actor){auto& s=current();if(s.mask!=15)return false;for(const auto& r:s.records)if(!r.initialized)return false;require(&player(s)==actor,"silhouette on foreign Mario");return s.silhouette!=0;}
void rejectCollectTicoConstruction(const CollectTico*){requireEarthenPipeScene();require(false,"CollectTico owner/construction is outside admitted composition profile");}
}
