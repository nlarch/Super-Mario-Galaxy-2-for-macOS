#pragma once
namespace NativeCompositionSpinSwitchArea {
struct SwingActionState {
 bool previous=false;
 bool pulse=false;
 void tick(bool current){pulse=!previous&&current;previous=current;}
};
}
