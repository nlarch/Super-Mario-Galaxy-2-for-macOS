#include <cstdlib>
#include "NativeCompositionAvatarLickBoundary.hpp"
#include "NativeCompositionAvatarPositionBoundary.hpp"
#include "NativeDirectMarioPositionPolicy.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "NativeCompositionAvatarBoundary.hpp"
#include "AvatarExpectedTables.hpp"
#include "AvatarBoundaryPolicy.hpp"
#include "NativeCompositionPipeScene.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeMarioRestart.hpp"
#include "Game/Scene/SceneDataInitializer.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "Game/System/ScenarioDataParser.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Util/SceneUtil.hpp"
#include <JSystem/JKernel/JKRArchive.hpp>
#include <revolution/os.h>
#include <cstring>

namespace NativeCompositionAvatarBoundary {
namespace {
using NativeOriginalStageComposition::EarthenPipeSceneBinding;
struct OwnerLease {
    const StageDataHolder* owner=nullptr;
    JKRArchive* archive=nullptr;
    const JMapInfo* common=nullptr;
    int commonCount=0;
    const JMapInfo* scenario=nullptr;
    int scenarioCount=0;
};
struct TableLease {const JMapInfo* wrapper=nullptr;const JMapData* data=nullptr;};
enum class SourceWitness {Absent};
struct Publication {
    bool published=false;
    Token token;
    EarthenPipeSceneBinding scene;
    const StageDataHolder* root=nullptr;
    const MarioHolder* holder=nullptr;
    OwnerLease owners[8];
    TableLease tables[168];
    SourceWitness source=SourceWitness::Absent;
};
Publication publication;
void require(bool ok,const char* why) {
    if(!ok) OSPanic(__FILE__,__LINE__,"Avatar boundary: %s",why);
}
bool sameMessages(const NativeSceneMessages::SceneToken& a,const NativeSceneMessages::SceneToken& b) {
    return a.owner==b.owner&&a.epoch==b.epoch;
}
void requireLifecycle(unsigned long long generation) {
    const auto life=NativeMarioFixture::observeLifecycle();
    using Phase=NativeMarioFixture::LifecyclePhase;
    require(life.stable&&life.actorPresent&&life.init2Returned&&life.generation==generation,
            "actual outer init2Returned/generation required");
    require(life.phase==Phase::Init2Returned||life.phase==Phase::Started||life.phase==Phase::Controlled,
            "outside live post-placement lifecycle");
    // The source query does not require first control/start; inputReady would be too strong.
}
void requirePhase() {
    require(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),
            "outside actual SDI owner thread/phase before any borrowed SDK owner");
}
void requireScene(const EarthenPipeSceneBinding& scene) {
    requirePhase();
    require(NativeOriginalStageComposition::earthenPipeSceneCurrent(scene),
            "stale SDI/generation/message epoch");
    requireLifecycle(scene.generation);
}
const MarioHolder* requireActor(const MarioActor* actor) {
    require(actor!=nullptr,"null adopted actor");
    const auto* holder=MR::getMarioHolder();
    require(holder&&holder->getMarioActor()==actor,"actual MarioHolder/actor identity mismatch");
    require(std::getenv("PETARI_DIAG_PLACEMENT")||actor->mPlayerMode==PlayerMode_Normal,"nonNormal mode is not qualified");
    return holder;
}
void requireMask(const StageDataHolder& owner,int index) {
    const auto& expected=kAvatarOwners[index];
    require(owner.mZoneID==expected.zone&&owner._A8&&std::strcmp(owner._A8,expected.name)==0,
            "unexpected retained holder name/zone");
    require(MR::getCurrentScenarioNo()==1,"not source scenario1");
    const auto mask=ScenarioDataFunction::getCurrentCommonLayers(expected.name)|
                    ScenarioDataFunction::getCurrentScenarioLayers(expected.name,1);
    require(mask==expected.mask,"actual current layer masks changed");
}
OwnerLease captureOwner(const StageDataHolder* owner,int index) {
    require(owner!=nullptr,"missing retained owner");
    requireMask(*owner,index);
    require(owner->mArchive!=nullptr,"actual owner archive missing");
    require(owner->_EC.size()>=0&&owner->_F4.size()>=0&&
            owner->_EC.size()+owner->_F4.size()<=168,"retained array bounds");
    require((owner->_EC.size()==0||owner->_EC.mArr)&&
            (owner->_F4.size()==0||owner->_F4.mArr),"retained array backing missing");
    return {owner,owner->mArchive,owner->_EC.mArr,owner->_EC.size(),owner->_F4.mArr,owner->_F4.size()};
}
int wrapperIndex(const Publication& staged,int ownerIndex,const void* data,const JMapInfo** out) {
    const auto& o=staged.owners[ownerIndex];
    int found=0;
    for(int which=0;which<2;++which) {
        const auto* array=which?o.scenario:o.common;
        const int count=which?o.scenarioCount:o.commonCount;
        for(int i=0;i<count;++i) if(array[i].mData==data) {++found;*out=&array[i];}
    }
    return found;
}
void captureGraph(Publication& staged) {
    staged.root=staged.scene.initializer->mDataHolder;
    require(staged.root&&MR::getStageDataHolder()==staged.root,"actual published root identity");
    require(staged.root->mStageDataHolderCount==7,"unexpected root child count");
    staged.owners[0]=captureOwner(staged.root,0);
    for(int i=1;i<8;++i) {
        const auto* owner=staged.root->mStageDataArray[i-1];
        for(int j=0;j<i;++j) require(owner!=staged.owners[j].owner,"duplicate/cyclic holder identity");
        staged.owners[i]=captureOwner(owner,i);
        require(owner->mStageDataHolderCount==0,"unexpected nested holder");
    }
    int total=0;
    for(const auto& owner:staged.owners) total+=owner.commonCount+owner.scenarioCount;
    require(total==168,"actual retained table count is not complete source graph");
}
void proveAllTables(Publication& staged) {
    for(int i=0;i<168;++i) {
        const auto& expected=kAvatarTables[i];
        auto* archive=staged.owners[expected.owner].archive;
        const void* payload=archive->getResource(expected.member);
        require(payload!=nullptr,"actual owner member missing");
        const int size=archive->getResSize(payload);
        require(Policy::payloadSizeSafe(size),"member payload size outside bounded BCSV domain");
        const JMapInfo* wrapper=nullptr;
        require(wrapperIndex(staged,expected.owner,payload,&wrapper)==1,
                "member not uniquely retained by actual owner");
        for(int j=0;j<i;++j) require(wrapper!=staged.tables[j].wrapper,"duplicate retained wrapper");
        require(Policy::digestMatches(payload,size,expected.sha),"member differs from frozen source absence proof");
        require(wrapper->getNumEntries()==expected.rows,"source row count mismatch");
        // The hash is normative; this also checks actual production name reads on the same bytes.
        if(wrapper->searchItemInfo("name")>=0) for(int row=0;row<expected.rows;++row) {
            const char* name=nullptr;
            require(wrapper->getValue(row,"name",&name)&&name&&std::strcmp(name,"YoshiEgg")!=0,
                    "YoshiEgg/source resource activation is not admitted");
        }
        staged.tables[i]={wrapper,wrapper->mData};
    }
}
void validateLease(const Publication& current) {
    requireScene(current.scene); // POD context/thread/gen/epoch before any borrowed graph/actor fields.
    require(current.scene.initializer->mDataHolder==current.root&&MR::getStageDataHolder()==current.root,
            "retained root replaced");
    require(current.root->mStageDataHolderCount==7,"retained graph changed");
    for(int i=0;i<8;++i) {
        const auto& o=current.owners[i];
        if(i) require(current.root->mStageDataArray[i-1]==o.owner,"retained child identity changed");
        require(o.owner!=nullptr,"missing lease owner");
        requireMask(*o.owner,i);
        require(o.owner->mStageDataHolderCount==(i?0:7),"retained nested graph changed");
        require(o.owner->mArchive==o.archive&&o.owner->_EC.mArr==o.common&&
                o.owner->_EC.size()==o.commonCount&&o.owner->_F4.mArr==o.scenario&&
                o.owner->_F4.size()==o.scenarioCount,"retained archive/array lifetime changed");
    }
    // Const archive payload lease: pointer checks only, no callback re-hashing or replaying data parsing.
    for(const auto& table:current.tables)
        require(table.wrapper&&table.wrapper->mData==table.data,"retained wrapper re-attached");
    require(requireActor(current.token.actor)==current.holder,"MarioHolder lifetime changed");
    require(current.source==SourceWitness::Absent,"no qualified source witness");
}
const Publication& requirePublication() {
    requirePhase(); // Do not inspect a borrowed publication on a foreign owner thread.
    require(publication.published,"unbound Avatar boundary; false is not a default");
    validateLease(publication);
    return publication;
}
}
Token adoptAfterNativePlacement(SceneDataInitializer& initializer,unsigned long long generation,
        const NativeSceneMessages::SceneToken& messages,MarioActor& actor) {
    requirePhase();
    require(!publication.published,"duplicate Avatar publication");
    const auto scene=NativeOriginalStageComposition::requireEarthenPipeScene();
    require(scene.initializer==&initializer&&scene.generation==generation&&
            sameMessages(scene.messages,messages),"caller authority differs from actual SDI/message lifetime");
    requireScene(scene);
    Publication staged;
    staged.token={&initializer,generation,messages,&actor};
    staged.scene=scene;
    staged.holder=requireActor(&actor);
    captureGraph(staged);
    proveAllTables(staged);
    validateLease(staged); // No publication until all proofs and final epoch/lifecycle recheck pass.
    staged.published=true;
    publication=staged;
    return publication.token;
}
void invalidate(Token& token) noexcept {
    // Caller owner-thread lifecycle, POD comparison only; old epoch cannot clear a new publication.
    if(publication.published&&Policy::sameToken(token,publication.token)) publication=Publication{};
    token=Token{};
}
void requireDirectMarioPosition() {
    if(std::getenv("PETARI_DIAG_PLACEMENT"))return;
    (void)requirePublication(); // Actual phase/thread/SDI/gen/epoch/Holder/Normal before any rush borrow.
    const auto* actualRush=MR::getCurrentRushActor();
    // No state survives this point of use. No inference from Normal mode or Yoshi-resource absence.
    const char* actualName=actualRush?actualRush->mName:nullptr;
    require(PositionPolicy::directMarioNameDomain(actualRush!=nullptr,actualName),
            "source Rock-rush alternative or unnamed actual rush is not qualified for direct Mario position");
}
bool tryYoshiPushEat() {
    if(std::getenv("PETARI_DIAG_PLACEMENT"))return false;
    (void)requirePublication();
    // Source80421D40 returns0 at its absent-EE4 branch BEFORE mode or target access.
    return false;
}
bool isPlayerElementModeYoshi() {
    if(std::getenv("PETARI_DIAG_PLACEMENT"))return false;
    (void)requirePublication();
    // Separate source80050180 predicate: qualified actual Normal0 corresponds to source mode0!=10.
    return false;
}
bool tryYoshiLick() {
    if(std::getenv("PETARI_DIAG_PLACEMENT"))return false;
    const auto& current=requirePublication();
    // Separate source80421E40: absent owned resource returns0 atE68,
    // BEFORE modeE70, every target borrow and the LockOn flag writerE88.
    require(current.source==SourceWitness::Absent,"positive Yoshi Lick resource/target effects not admitted");
    return false;
}

}
