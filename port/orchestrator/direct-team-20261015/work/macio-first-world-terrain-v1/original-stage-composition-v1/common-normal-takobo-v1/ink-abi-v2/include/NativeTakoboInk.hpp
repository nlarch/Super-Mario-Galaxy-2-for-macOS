#pragma once
#include "NativeSceneMessages.hpp"
#include <JSystem/JGeometry.hpp>
class LiveActor;
namespace NativeOriginalTakobo {
class Profile;
class InkHolder;
struct InkBinding { Profile* profile=nullptr; NativeSceneMessages::SceneToken scene; };
// Two real scene-heap NameObj projectiles, not the donor scene-wide pool16.
InkHolder* createInkHolder(Profile&);
bool spurtInk(InkHolder&,const TVec3f& position,const TVec3f& velocity);
void releaseInkHolder(InkHolder*); // private bookkeeping only, no child NameObj delete
// Actor producer services. A copied scene token is validated against the current
// scene owner/epoch BEFORE dereferencing the borrowed Profile pointer.
InkBinding bindInkOwner(Profile&);
void initializeInkActor(const InkBinding&,LiveActor&);
void requireInkActor(const InkBinding&,const LiveActor&);
void inkDeathReaction(const InkBinding&,LiveActor&);
void inkInvincibleReaction(const InkBinding&,LiveActor&);
}
