#pragma once
#include "NativeSceneMessages.hpp"
class SceneDataInitializer;
class MarioActor;
class LiveActor;
namespace NativeCompositionSupportTicoBoundary {
class Owner;
struct Token {
 const SceneDataInitializer* initializer=nullptr;
 unsigned long long generation=0;
 NativeSceneMessages::SceneToken messages;
 const Owner* owner=nullptr;
};
// Whole private G2 owner init; actual Mario already adopted/outer init2Returned.
// Required source archive is requested/received by the sole Fixture metadata seam.
Token createAfterNativePlacement(SceneDataInitializer&,unsigned long long,
 const NativeSceneMessages::SceneToken&,MarioActor& actualMario);
// Matching POD authority only; before Avatar/pool/messages/context/scene heap ends.
void invalidate(Token&) noexcept;
// Actual AttachedFruit authority must be checked before any target SDK borrow.
bool tryAttachToTarget(const LiveActor& actualAttachedFruit);
}
