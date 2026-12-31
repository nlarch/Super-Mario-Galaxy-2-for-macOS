#pragma once
namespace NativeOriginalTakobo { class Profile; }
namespace NativeOriginalStageComposition {
// Matched POD/scene/gen/epoch, exact actor/Profile/provider Ready, then real AvatarV5.
// No player-position read or early init/afterPlacement gate in this function.
void requireSourceScenarioTakoboPlayerPosition(const NativeOriginalTakobo::Profile*);
}
