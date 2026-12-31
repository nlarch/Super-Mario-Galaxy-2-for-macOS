#pragma once
#include "NativeSceneMessages.hpp"
namespace NativeOriginalStageComposition {
class SupportPlayOwner;
// POD identity/epoch checks in the existing SDI context, before dereferencing an actor's borrowed owner.
bool sourceSupportBorrowValid(const SupportPlayOwner*,const NativeSceneMessages::SceneToken&);
}
