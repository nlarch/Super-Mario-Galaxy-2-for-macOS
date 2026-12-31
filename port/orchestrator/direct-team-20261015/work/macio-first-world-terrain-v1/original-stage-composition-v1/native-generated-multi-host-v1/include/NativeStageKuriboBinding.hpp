#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
enum class KuriboBindingStatus { Qualified, WrongName, UnsupportedFields, MissingResource, MissingRuntimeDependency };
struct KuriboBindingFields { int placementId=-1; const char* failedField=nullptr; };
// Pure capacity inspection: caller supplies actual ownerFor/queue/table/zone provenance.
KuriboBindingStatus inspectScenarioKuribo(const JMapInfoIter&,KuriboBindingFields&);
}
