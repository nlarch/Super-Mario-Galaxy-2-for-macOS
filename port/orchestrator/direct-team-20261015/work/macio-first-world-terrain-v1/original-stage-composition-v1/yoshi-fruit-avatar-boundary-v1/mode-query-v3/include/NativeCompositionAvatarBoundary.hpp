#pragma once
#include "NativeSceneMessages.hpp"
class SceneDataInitializer;
class MarioActor;
namespace NativeCompositionAvatarBoundary {
struct Token {
 const SceneDataInitializer* initializer=nullptr;
 unsigned long long generation=0;
 NativeSceneMessages::SceneToken messages;
 const MarioActor* actor=nullptr;
};
// Real composition outer placement return, AFTER init2Returned is set.
// Complete retained graph/masks/table hashes and actual holder/actor required.
Token adoptAfterNativePlacement(SceneDataInitializer&,unsigned long long generation,
 const NativeSceneMessages::SceneToken&,MarioActor& actualActor);
// Only matching POD identities may clear the current publication. No SDK reads.
void invalidate(Token&) noexcept;
// In this proved inactive-resource profile only: exact source false branch
// before mode80050180, target/positive Yoshi owner or Push are touched.
// Unbound/stale/foreign/changed tables/positive resource intent must refuse.
bool tryYoshiPushEat();
// Distinct source mode predicate; only qualified native Normal0 is admitted.
bool isPlayerElementModeYoshi();
}
