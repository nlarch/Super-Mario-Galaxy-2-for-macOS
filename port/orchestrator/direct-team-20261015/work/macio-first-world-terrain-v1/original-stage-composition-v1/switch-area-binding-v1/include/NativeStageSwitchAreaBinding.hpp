#pragma once
#include "Game/NameObj/NameObjFactory.hpp"
class JMapInfoIter;
namespace NativeOriginalStageComposition {
enum class SwitchAreaStatus : unsigned { Qualified, WrongName, UnsupportedShape, UnsupportedFields, UnsupportedSwitch };
struct SwitchAreaFields {
    int rawForm = -1;
    int nativeForm = -1;
    int args[8] = {-1,-1,-1,-1,-1,-1,-1,-1};
    int priority = -1;
    int follow = -1;
    int awake = -1;
    int appear = -1;
    int switchA = -1;
    int switchB = -1;
};
CreatorFuncPtr switchAreaCreator();
SwitchAreaStatus inspectSwitchArea(const JMapInfoIter&, SwitchAreaFields&);
bool switchAreaManagerFresh();
}
