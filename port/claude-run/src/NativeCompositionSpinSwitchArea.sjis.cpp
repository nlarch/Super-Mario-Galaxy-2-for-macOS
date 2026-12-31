#include <cstdlib>
#include "NativeCompositionSpinSwitchArea.hpp"
#include "NativeStageSpinSwitchAreaBinding.hpp"
#include "NativeCompositionSwingActionWatcher.hpp"
#include "NativeCompositionSwingActionRetirement.hpp"
#include "NativeSwingActionState.hpp"
#include "NativeCompositionAvatarBoundary.hpp"
#include "NativeSourceSupportInputPhase.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/Player/Mario.hpp"
#include "Game/Player/MarioActor.hpp"
#include "Game/Player/MarioHolder.hpp"
#include "Game/Scene/StageDataHolder.hpp"
#include "NativeSourceCompositionThread.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include <revolution/os.h>
namespace {
void need(bool b,const char* why){if(std::getenv("PETARI_DIAG_PLACEMENT"))return;if(!b)OSPanic(__FILE__,__LINE__,"source SpinSwitchArea: %s",why);}
void phase(){need(NativeOriginalStageComposition::sourceSupportInputPhaseValid(),"actual SDI phase/thread before borrow");}
void currentScene(const NativeOriginalStageComposition::EarthenPipeSceneBinding& binding){
 phase();need(NativeOriginalStageComposition::earthenPipeSceneCurrent(binding),"actual SDI generation/message epoch before SDK");
}
}
namespace NativeCompositionSpinSwitchArea {void clearSourceAreaAuthority(const NativeOriginalStageComposition::EarthenPipeSceneBinding&);}
namespace NativeOriginalStageComposition {
namespace {
struct WatcherAuthority {
 SourceSwingActionWatcher* owner=nullptr;
 EarthenPipeSceneBinding binding;
 OSThread* thread=nullptr;
};
WatcherAuthority watcherAuthority; // POD authority survives message/Avatar lease retirement.
}
void watcherBeforeBorrow(const SourceSwingActionWatcher* owner){
 phase();const auto current=requireEarthenPipeScene();
 need(sourceSwingActionWatcherCurrent(owner,current),"current Context pointer/epoch before watcher fields");
}
class SourceSwingActionWatcher final:public NameObj {
public:
 explicit SourceSwingActionWatcher(const EarthenPipeSceneBinding& b):NameObj("\x83\x58\x83\x43\x83\x93\x83\x4f\x83\x41\x83\x4e\x83\x56\x83\x87\x83\x93\x8a\xc4\x8e\x8b\x8e\xd2"),binding(b){
  currentScene(binding);MR::connectToSceneMapObjMovement(this);
 }
 void movement()override{
  watcherBeforeBorrow(this);
  currentScene(binding);need(!invalid,"invalidated watcher before native avatar query");
  // Actual shared Avatar publication/init2Returned and normal-player profile before Mario borrows.
  need(!NativeCompositionAvatarBoundary::isPlayerElementModeYoshi(),"positive Yoshi swing profile unsupported");
  auto* holder=MR::getMarioHolder();auto* mario=holder?holder->getMarioActor():nullptr;
  need(mario&&mario->getMario(),"actual initialized native Mario owner");
  bool swinging=false;
  // These are typed native members/methods, never source offsets E24/584/704.
  if(!mario->_934){
   if(mario->getMovementStates()._F)swinging=true;
   else{
    swinging=mario->isPunching();
    if(!swinging&&!mario->getMario()->isAnimationTerminate(nullptr))
     swinging=mario->getMario()->isAnimationRun("\x89\x5f\x83\x58\x83\x73\x83\x93\x8b\xf3\x92\x86");
   }
  }
  state.tick(swinging); // Source same-frame MapObj callback only; Area merely reads pulse.
 }
 EarthenPipeSceneBinding binding;
 NativeCompositionSpinSwitchArea::SwingActionState state;
 bool invalid=false;
};
SourceSwingActionWatcher* createSourceSwingActionWatcher(const EarthenPipeSceneBinding& binding){
 currentScene(binding);need(!watcherAuthority.owner,"surplus source watcher before allocation");
 auto* owner=new SourceSwingActionWatcher(binding);need(owner,"actual shared watcher allocation");
 owner->initWithoutIter();
 watcherAuthority={owner,binding,OSGetCurrentThread()}; // POD authority before consumer publication, no Avatar read.
 return owner; // Consumer publishes only after this real constructor/init returns.
}
void invalidateSourceSwingActionWatcher(SourceSwingActionWatcher& owner){
 // Teardown occurs after Avatar/messages are retired. Match POD/thread/Context identities first;
 // never reacquire an active lease or read owner.binding before this dedicated authority.
 need(watcherAuthority.owner==&owner&&watcherAuthority.thread&&
  sourceCompositionRetirementCurrent(watcherAuthority.binding,watcherAuthority.thread),
  "retirement pointer/origin/current retirement authority before watcher fields");
 need(sourceSwingActionWatcherRetiring(&owner,watcherAuthority.binding),
  "retirement Context/generation/message POD before watcher fields");
 owner.invalid=true; // Authority only: source previous/pulse and switches are never reset.
 NativeCompositionSpinSwitchArea::clearSourceAreaAuthority(watcherAuthority.binding);
 watcherAuthority={}; // SDI clears its matching pointer next; repeated SDI invalidation is a no-op.
}
bool queryActualSourceSwingActionWatcher(const SourceSwingActionWatcher& owner){
 watcherBeforeBorrow(&owner);
 currentScene(owner.binding);need(!owner.invalid,"invalidated watcher query");
 return owner.state.pulse;
}
}
namespace NativeCompositionSpinSwitchArea {
namespace {
class SourceArea;
struct Record{
 SourceArea* actor=nullptr;
 NativeOriginalStageComposition::EarthenPipeSceneBinding scene;
 const StageDataHolder* owner=nullptr;
 JMapInfoIter row;
 bool initialized=false;
};
Record registered;
class SourceArea final:public AreaObj {
public:
 explicit SourceArea(const char* name):AreaObj(-1,name){}
 ~SourceArea()override{if(registered.actor==this)registered={};}
 void init(const JMapInfoIter& row)override;
 void movement()override;
};
void current(const SourceArea& actor,bool initialized){
 phase();need(registered.actor==&actor,"foreign/uninitialized SpinSwitchArea");
 currentScene(registered.scene);
 if(!initialized)return;
 need(registered.initialized&&registered.owner&&registered.row.isValid(),"source area init must finish before movement");
 NativeOriginalStageComposition::SpinSwitchAreaFields fields;
 need(NativeOriginalStageComposition::inspectSpinSwitchArea(*registered.owner,registered.row,fields)==
  NativeOriginalStageComposition::SpinSwitchAreaStatus::Qualified,"actual original row/owner changed");
}
void SourceArea::init(const JMapInfoIter& row){
 current(*this,false);need(!registered.initialized&&!registered.owner,"duplicate source area init");
 auto* root=MR::getStageDataHolder();auto* owner=root?root->findPlacedStageDataHolder(row):nullptr;
 NativeOriginalStageComposition::SpinSwitchAreaFields fields;
 need(owner&&NativeOriginalStageComposition::inspectSpinSwitchArea(*owner,row,fields)==
  NativeOriginalStageComposition::SpinSwitchAreaStatus::Qualified,"actual source placement before watcher/base init");
 registered.owner=owner;registered.row=row;
 NativeOriginalStageComposition::ensureSourceSwingActionWatcher(); // Source before base init.
 AreaObj::init(row);
 MR::connectToSceneAreaObj(this);
 registered.initialized=true;
}
void SourceArea::movement(){
 current(*this,true);
 if(!NativeOriginalStageComposition::sourceSwingActionPulse(registered.scene))return;
 if(!isValidSwitchA())return;
 if(!isInVolume(*MR::getPlayerPos()))return;
 if(isOnSwitchA())offSwitchA();else onSwitchA();
}
}
void clearSourceAreaAuthority(const NativeOriginalStageComposition::EarthenPipeSceneBinding& binding){
 // Called only after the dedicated Context/POD retirement fence, without any live SDK borrow.
 if(!registered.actor)return;
 const auto& actual=registered.scene;
 need(actual.initializer==binding.initializer&&actual.generation==binding.generation&&
  actual.messages.owner==binding.messages.owner&&actual.messages.epoch==binding.messages.epoch,
  "old watcher cannot retire new scene area authority");
 registered={}; // POD retirement before Context/messages/heap; do not borrow or delete the old Area.
}
NameObj* create(const char* name){
 phase();NativeOriginalStageComposition::requirePlacement();
 const auto binding=NativeOriginalStageComposition::requireEarthenPipeScene();currentScene(binding);
 need(!registered.actor,"surplus source SpinSwitchArea before allocation");
 auto* actor=new SourceArea(name);need(actor,"actual source area allocation");
 registered.actor=actor;registered.scene=binding;return actor;
}
}
