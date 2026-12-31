#pragma once
#include "Game/NameObj/NameObj.hpp"
class SceneDataInitializer;
class LiveActorGroup;
class LiveActor;
class NativeSourceSupportGuidance;
namespace NativeOriginalStageComposition {
class SupportPlayOwner final : public NameObj {
public:
 SupportPlayOwner(SceneDataInitializer&,unsigned long long);
 ~SupportPlayOwner() override;
 void init(const JMapInfoIter&) override;
 void movement() override;
 void publish();
 void invalidate();
 bool active() const;
 void registerActor(LiveActor&);
 bool ready() const;
private:
 void requireLive() const;
 SceneDataInitializer* mInitializer;
 unsigned long long mGeneration;
 NativeSourceSupportGuidance* mGuidance=nullptr;
 LiveActorGroup* mGroup=nullptr;
 int mActivityCounter=0;
 int mExplainCounter=0;
 bool mInitialized=false;
 bool mPublished=false;
 bool mValid=true;
};
// These functions use the existing typed SDI context, not a new registry or a Wii slot.
SupportPlayOwner& requireSourceSupportPlayOwner();
bool sourceSupportBindingMatches(const SupportPlayOwner&,const SceneDataInitializer&,unsigned long long);
enum class SupportInputStatus : unsigned { KeyboardMouseOnly, SubsystemNotInitialized, InventoryError, GamepadPresent, VirtualSecondConnected, MissingVirtualPad };
SupportInputStatus inspectSourceSupportInput();
}
