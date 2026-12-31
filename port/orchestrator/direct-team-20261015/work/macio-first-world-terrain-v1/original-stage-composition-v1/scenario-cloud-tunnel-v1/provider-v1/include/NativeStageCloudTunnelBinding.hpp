#pragma once
class StageDataHolder;class JMapInfoIter;class NameObj;class LiveActor;
namespace NativeOriginalStageComposition {
using CloudTunnelCreator=NameObj*(*)(const char*);
enum class CloudTunnelStatus {Qualified,WrongName,UnsupportedFields,MissingResource,MissingRuntimeDependency};
struct CloudTunnelFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,row=-1,placementId=-1,shape=-1,distance=-1;
 const char* expectedZoneName=nullptr;
 const char* expectedMember=nullptr;
 const char* expectedArchive=nullptr;
 const char* failedField=nullptr;
};
// Pure row match, no phase/owner/scene authority.
int scenarioCloudTunnelTupleIndex(const JMapInfoIter&,CloudTunnelFields&);
CloudTunnelStatus inspectCloudTunnel(const StageDataHolder&,const JMapInfoIter&,CloudTunnelFields&);
CloudTunnelCreator sourceCloudTunnelCreator();
const char* sourceCloudTunnelArchive(const char* rawName,int rawShape);
// Real SDI Context owns this unique instance; no new registry.
void beginSourceCloudTunnel(LiveActor&,const JMapInfoIter&);
void finishSourceCloudTunnel(const LiveActor&);
void requireSourceCloudTunnelCurrent(const LiveActor*);
void requireSourceCloudTunnelPlayerPosition(const LiveActor*);
// POD-only matching retirement, idempotent after scene invalidation.
void retireSourceCloudTunnel(const LiveActor*);
}
