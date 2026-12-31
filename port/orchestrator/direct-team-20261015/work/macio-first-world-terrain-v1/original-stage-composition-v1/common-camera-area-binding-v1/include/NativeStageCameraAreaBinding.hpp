#pragma once
#include "Game/NameObj/NameObjFactory.hpp"
class JMapInfoIter;
class AreaObj;
namespace NativeOriginalStageComposition {
enum class CameraAreaStatus : unsigned { Qualified, WrongName, UnsupportedShape, UnsupportedFields };
struct CameraAreaFields {
    int rawForm = -1;
    int nativeForm = -1;
    int args[8] = {-1,-1,-1,-1,-1,-1,-1,-1};
    int priority = -1;
    int follow = -1;
    int awake = -1;
    int appear = -1;
    int switchA = -1;
    int switchB = -1;
    const char* validity = nullptr;
};
CreatorFuncPtr cameraAreaCreator();
CameraAreaStatus inspectCameraArea(const JMapInfoIter&, CameraAreaFields&);
bool cameraArgumentsSupported(const int* args);
bool cameraAreaManagerFresh();
bool cameraAreaEntryPriority(const AreaObj&, int& priority);
}
