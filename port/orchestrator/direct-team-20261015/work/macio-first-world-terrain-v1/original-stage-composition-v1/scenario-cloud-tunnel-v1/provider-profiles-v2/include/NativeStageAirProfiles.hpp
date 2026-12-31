#pragma once
#include "NativeStageCloudTunnelBinding.hpp"

namespace NativeOriginalStageComposition {
enum class SourceAirKind { Unknown, AfterMapObjDrawAir, Air };
struct SourceAirFields : CloudTunnelFields {
    SourceAirKind kind=SourceAirKind::Unknown;
    const char* rawName=nullptr;
    const char* productClass=nullptr;
    unsigned productRow=~0u;
    int rawArg1=-1;
    int rawArg2=-1;
};
// Exact two profiles only. A match confers no scene or placement authority.
int scenarioAirTupleIndex(const JMapInfoIter&,SourceAirFields&);
CloudTunnelStatus inspectSourceAir(const StageDataHolder&,const JMapInfoIter&,SourceAirFields&);
CloudTunnelCreator sourceAirCreator(const char* rawName,int rawShape);
const char* sourceAirArchive(const char* rawName,int rawShape);
// The five LiveActor lifecycle routes of NativeStageCloudTunnelBinding.hpp
// remain shared. Their Context records are distinguished by the exact tuple,
// owner, resident member and current actor, never by a diagnostic actor name.
}
