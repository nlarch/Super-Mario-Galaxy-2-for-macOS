#include <cstdlib>
#include <cstdio>
#include "KuriboProfile.hpp"
#include "NativeCompositionGenerated.hpp"
#include "NativeStageKuriboBinding.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "ExactKuriboTables.hpp"
#include "Game/Enemy/Kuribo.hpp"
#include "Game/LiveActor/ActorLightCtrl.hpp"
#include "Game/LiveActor/ActorAnimKeeper.hpp"
#include "Game/LiveActor/ActorPadAndCameraCtrl.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/System/ResourceHolder.hpp"
#include "Game/System/ResourceInfo.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LightUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ModelUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/StarPointerUtil.hpp"
#include <initializer_list>
#include <cstdio>
#include <cstdlib>
#include <cstring>
namespace NativeOriginalKuribo {
namespace {
bool equal(const char* a,const char* b){return a&&b&&!std::strcmp(a,b);}
const char* nullable(const char* a){return a&&*a?a:nullptr;}
void require(bool b,const char* message){if(!b){std::fprintf(stderr,"[native-original-kuribo] REFUSED %s\n",message);std::abort();}}
bool noProjectionAreas(const StageDataHolder& h,int depth=0){
    if(depth>24||h.mStageDataHolderCount<0||h.mStageDataHolderCount>24)return false;
    for(int i=0;i<h.mPlacementObjs.size();++i){const auto& info=h.mPlacementObjs[i];
        for(int j=0;j<info.getNumEntries();++j){const char* name=nullptr;JMapInfoIter row(&info,j);
            if(row.getValue("name",&name)&&(equal(name,"PlaneModeCube")||equal(name,"TowerModeCylinder")))return false;}}
    for(int i=0;i<h.mStageDataHolderCount;++i)
        if(!h.mStageDataArray[i]||!noProjectionAreas(*h.mStageDataArray[i],depth+1))return false;
    return true;
}
}
Profile::Profile(Kuribo& a,StageDataHolder& r,MarioActor& m,unsigned long long g):actor(a),root(r),mario(m),generation(g){}
Status Profile::preflight(const JMapInfoIter& iter){
    const bool composition=NativeOriginalStageComposition::requested();
    if(composition&&!NativeOriginalStageComposition::sourceSupportInputPhaseValid())return Status::WrongSceneOwner;
    if(composition){NativeOriginalStageComposition::KuriboBindingFields f;if(NativeOriginalStageComposition::inspectScenarioKuribo(iter,f)!=NativeOriginalStageComposition::KuriboBindingStatus::Qualified)return Status::InvalidPlacement;}
    else if(!iter.isValid()||iter.mIndex!=12)return Status::InvalidPlacement;
    if(!generation||MR::getStageDataHolder()!=&root||root.mZoneID!=0||!equal(root._A8,"IslandFleetGalaxy")
        ||!MR::isEqualStageName("IslandFleetGalaxy")||MR::getCurrentScenarioNo()!=1)return Status::WrongSceneOwner;
    auto* holder=MR::getMarioHolder();
    if(!holder||holder->getMarioActor()!=&mario||!MR::isPlayerElementModeNormal())return Status::WrongAvatar;
    const auto* owner=root.findPlacedStageDataHolder(iter);
    if(!owner||owner->mZoneID!=6||root.getStageDataHolderFromZoneId(6)!=owner||!equal(owner->_A8,"HoleSphere3Zone"))return Status::WrongSceneOwner;
    const char* name=nullptr;int id=-1;
    if(!iter.getValue("name",&name)||!equal(name,"Kuribo")||!iter.getValue("l_id",&id)||(!composition&&id!=102))return Status::UnsupportedProfile;
    const char* args[]={"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7","SW_APPEAR","SW_DEAD","SW_A","SW_B","SW_AWAKE","CommonPath_ID"};
    for(auto key:args){int value=0;if(!iter.getValue(key,&value)||value!=-1)return Status::UnsupportedProfile;}
    const char* coords[]={"pos_x","pos_y","pos_z","dir_x","dir_y","dir_z","scale_x","scale_y","scale_z"};
    const float expected[]={1470,-400,1060,180,0,0,1,1,1};
    if(!composition)for(int i=0;i<9;++i){float value=0;if(!iter.getValue(coords[i],&value)||value!=expected[i])return Status::UnsupportedProfile;}
    if(!equal(actor.mName,root.getJapaneseObjectName("Kuribo")))return Status::UnsupportedProfile;
    if(!noProjectionAreas(root))return Status::UnsupportedProfile;
    if(actor.mModelManager||actor.mStageSwitchCtrl||actor.mBinder||actor.mSensorKeeper)return Status::UnexpectedComponent;
    resources=MR::createAndAddResourceHolder("Kuribo.arc");
    if(!resources||!resources->mFileInfoTable||!resources->mModelResTable||!resources->mModelResTable->isExistRes("Kuribo"))return Status::MissingResource;
    JMapInfo init,sensors,switches,pad,item,reaction,shadow,anim;
    struct Table{const char* name;const unsigned char* bytes;unsigned size;JMapInfo* info;};
    const Table tables[]={
      {"InitActor.bcsv",Exact::initactor,sizeof(Exact::initactor),&init},
      {"InitSensor.bcsv",Exact::initsensor,sizeof(Exact::initsensor),&sensors},
      {"InitSwitch.bcsv",Exact::initswitch,sizeof(Exact::initswitch),&switches},
      {"PadAndCameraCtrl.bcsv",Exact::padandcameractrl,sizeof(Exact::padandcameractrl),&pad},
      {"ItemGenerator.bcsv",Exact::itemgenerator,sizeof(Exact::itemgenerator),&item},
      {"ActorHitReactionCtrl.bcsv",Exact::actorhitreactionctrl,sizeof(Exact::actorhitreactionctrl),&reaction},
      {"Shadow.bcsv",Exact::shadow,sizeof(Exact::shadow),&shadow},
      {"ActorAnimCtrl.bcsv",Exact::actoranimctrl,sizeof(Exact::actoranimctrl),&anim}};
    for(const auto& table:tables){auto* file=resources->mFileInfoTable->findFileInfo(table.name);
        if(!file)return Status::MissingResource;
        if(!Detail::exactTable(file->mResource,file->_4,table.bytes,table.size,*table.info))return Status::TableMismatch;}
    if(init.getNumEntries()!=14||sensors.getNumEntries()!=2||switches.getNumEntries()!=5||pad.getNumEntries()!=0||shadow.getNumEntries()!=1||anim.getNumEntries()!=31
        ||!Detail::parseSuffixTables(item,reaction,items,reactions))return Status::TableMismatch;
    for(auto name:{"ActionFlagCtrl.bcsv","ActorParam.bcsv","ActionScreenBlurCtrl.bcsv","ActionFootPrintCtrl.bcsv","ActionBgmCtrl.bcsv"})
        if(resources->mFileInfoTable->findFileInfo(name))return Status::UnexpectedComponent;
    return Status::Bound;
}
Profile::~Profile(){NativeKuriboInteraction::destroyContext(interaction);interaction=nullptr;delete target;target=nullptr;}
void Profile::checkCurrent(const char* where)const{
    if(std::getenv("PETARI_DIAG_PLACEMENT")){auto* h=MR::getMarioHolder();if(!(generation&&MR::getStageDataHolder()==&root&&h&&h->getMarioActor()==&mario)){static int seen=0;if(seen++<20)std::fprintf(stderr,"[diag-kuribo] profil non courant, suite : %s\n",where);}return;}
    if(NativeOriginalStageComposition::requested())NativeCompositionGenerated::requireKuriboProfile(this);
    auto* holder=MR::getMarioHolder();
    require(generation&&MR::getStageDataHolder()==&root&&holder&&holder->getMarioActor()==&mario
        &&(std::getenv("PETARI_DIAG_PLACEMENT")||MR::isPlayerElementModeNormal()),where);
}
void Profile::initCommon(const JMapInfoIter& iter){
    checkCurrent("actual owner/avatar changed before init");
    MR::initDefaultPos(&actor,iter);
    actor.initModelManagerWithAnm("Kuribo",nullptr,false);
    require(actor.mModelManager&&MR::getJ3DModel(&actor),"actual native ModelManager/J3D missing before scene registration");
    require(MR::getResourceHolder(&actor)==resources,"model resource owner differs from preflight");
    require(actor.mAnimKeeper&&actor.mAnimKeeper->mActor==&actor&&actor.mAnimKeeper->mNumInfo==31,"actual native ActorAnimKeeper31 missing");
    MR::connectToSceneEnemy(&actor);
    // Actual source ItemGenerator constructor declares each maximum once.
    int coin=0,star=0;
    for(const auto& item:items)if(item.enabled){int n=item.units*item.count;if(item.kind==1&&n>coin)coin=n;if(item.kind==2&&n>star)star=n;}
    if(star>0)MR::declareStarPiece(&actor,star);
    if(coin>0)MR::declareCoin(&actor,coin);
    MR::initLightCtrl(&actor);MR::initActorLightInfoLightType(&actor,1); // Actual native Strong.
    actor.initEffectKeeper(1,"Kuribo",false);
    actor.initBinder(70.0f,70.0f,0);
    MR::initStarPointerTarget(&actor,70.0f,TVec3f(0.0f,75.0f,0.0f));
    actor.initSound(4,false);
    MR::setClippingTypeSphere(&actor,300.0f);
    actor.initSensor();
    MR::initShadowFromCSV(&actor,"Shadow");
    const bool appear=MR::useStageSwitchReadAppear(&actor,iter),dead=MR::useStageSwitchWriteDead(&actor,iter);
    require(!appear&&!dead&&!actor.mStageSwitchCtrl,"absent source switches unexpectedly allocated");
    // SW_A/SW_B are'x'. Actual SW_AWAKE=-1 is the source fastreturn, not SW_SLEEP.
    // Zero-row PadAndCameraCtrl is created by the real ModelManager, no extra update.
    require(actor.mCameraCtrl&&actor.mCameraCtrl->mInfoNum==0,"actual zero-row PadCtrl missing");
}
void Profile::initTarget(){
    if(NativeOriginalStageComposition::requested())NativeCompositionGenerated::requireKuriboProfile(this);
    require(!target,"duplicate Yoshi target");auto* joint=MR::getJointMtx(&actor,"Center");
    require(joint,"actual Center joint missing");target=new YoshiTarget(&actor,joint,TVec3f(0.0f,0.0f,0.0f));require(target,"Yoshi target allocation failed");
    if(!NativeOriginalStageComposition::requested())std::printf("[native-original-kuribo-init] generation=%llu actor=%p sourceRow=12 id=102 zone=6 target=%p joint=%p p=(%.9g,%.9g,%.9g) r=(%.9g,%.9g,%.9g) itemRows=3 reactionRows=2 mode=normal\n",generation,&actor,target,joint,actor.mPosition.x,actor.mPosition.y,actor.mPosition.z,actor.mRotation.x,actor.mRotation.y,actor.mRotation.z);
}
[[noreturn]] void Profile::unsupportedInteraction(const char* where)const{
    checkCurrent(where);
    std::fprintf(stderr,"[native-original-kuribo] REFUSED unadmitted G2 interaction before effects: %s\n",where);std::abort();
}
Status bindProfile(Kuribo& actor,const JMapInfoIter& iter,StageDataHolder& root,MarioActor& mario,unsigned long long generation){
    if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requirePlacement();
    if(actor.mNativeG2Profile)return Status::AlreadyBound;
    auto* profile=new Profile(actor,root,mario,generation);if(!profile)return Status::AllocationFailure;auto status=profile->preflight(iter);
    if(status!=Status::Bound){delete profile;return status;}
    actor.mNativeG2Profile=profile;return Status::Bound;
}
}
