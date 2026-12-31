#pragma once
#include "Game/NameObj/NameObjFactory.hpp"
class JMapInfoIter;
namespace NativeOriginalStageComposition {
// Existing G2 source class binding, not permission to execute an unqualified UI state.
CreatorFuncPtr spinGuidanceCreator();
bool readAreaShape(const JMapInfoIter&, int& raw, int& nativeType);
bool areaInitFieldsSupported(const JMapInfoIter&);
bool spinManagerFresh();
bool spinGuidanceRuntimeQualified();
}
