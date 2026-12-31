#pragma once
#include "Game/NameObj/NameObjFactory.hpp"
class JMapInfoIter;
namespace NativeOriginalStageComposition {
enum class GenericVolumeKind : unsigned { ViewGroup, ForbidSupport, Unknown };
enum class GenericVolumeStatus : unsigned { Qualified, WrongName, UnsupportedShape, UnsupportedFields };
struct GenericVolumeFields {
    GenericVolumeKind kind = GenericVolumeKind::Unknown;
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
CreatorFuncPtr genericVolumeCreator(GenericVolumeKind);
GenericVolumeStatus inspectGenericVolume(const JMapInfoIter&, GenericVolumeFields&);
bool genericVolumeManagerFresh(GenericVolumeKind);
}
