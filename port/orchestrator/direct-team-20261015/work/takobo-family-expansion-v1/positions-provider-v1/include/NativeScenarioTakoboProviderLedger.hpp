#pragma once
#include <cstddef>
// Additive HOST contract only. No implementation or runtime admission in this freeze.
class JMapInfoIter;
class Takobo;
namespace NativeOriginalTakobo { class Profile; }
namespace NativeKuriboPickups { class Producer; }
namespace NativeOriginalStageComposition {
enum class ScenarioTakoboStatus : unsigned {
    DataQualified, WrongName, UnsupportedFields, MissingResource, MissingRuntimeDependency
};
enum class TakoboFamilyVariant : unsigned { Unknown, R1, R2, R3, R4, R5, R6 };
struct ScenarioTakoboFields {
    int placementId=-1;
    int args[8]={-1,-1,-1,-1,-1,-1,-1,-1};
    int viewGroup=-1;
    int generatorId=-1;
    int shapeModelNo=-1;
    TakoboFamilyVariant variant=TakoboFamilyVariant::Unknown;
    int expectedZone=-1;
    const char* expectedZoneName=nullptr;
    const char* expectedMember=nullptr;
    bool expectedLoadCommon=false;
    // Source metadata only. R4's generator protocol is not emulated or granted.
    bool generatorProtocolUnproven=false;
    const char* failedField=nullptr;
};
// Pure 38-field/schema/source-variant qualification. SDI separately authenticates the
// frozen source table/member and complete record identity; no row/id mechanism whitelist.
// DataQualified grants no owner, credit, actor, generator protocol or capacity.
ScenarioTakoboStatus inspectScenarioTakobo(const JMapInfoIter&,ScenarioTakoboFields&);
// Exact current placement lease/provenance before data. False only for authentic foreign
// placement (including retained Common); matched stale/duplicate/foreign scene must refuse.
bool sourceScenarioTakoboPlacement(const JMapInfoIter&);
// Uses the preflight reservation in the existing SDI Context. No new registry.
void beginSourceScenarioTakobo(Takobo&,const JMapInfoIter&);
// After actual Profile construction+actor assignment, before model/Ink/declarations.
void bindSourceScenarioTakoboProfile(NativeOriginalTakobo::Profile&);
// After real source model/2 Ink/nerve/appear and actual host declarations are complete.
void finishSourceScenarioTakobo(const Takobo&);
// POD pointer match first; foreign Common=false, matched current Initializing/Ready=true.
// Matched retired/stale/wrong thread/phase refuses before SDK/Profile borrow.
bool sourceScenarioTakoboProfileCurrent(const NativeOriginalTakobo::Profile*);
// Matching thread/gen/epoch POD retirement before Profile/Ink/heap teardown; no active lease.
void retireSourceScenarioTakoboProfile(const NativeOriginalTakobo::Profile*);
}
namespace NativeScenarioTakoboLedger {
struct Limits {
    // Compiled layout facts; dynamic buffers/resources are NOT included in these sizes.
    std::size_t contextBytes=0,contextAlign=0,producerBytes=0,producerAlign=0;
    std::size_t producerPointerBytes=0;
    bool dynamicProducerStorage=false;
    // Scoped retained-profile partitions, not G2/game/family capacity limits.
    unsigned retainedLegacyProducers=0,retainedNonPlantProducers=0;
    unsigned retainedPlantProducers=0,retainedSupportFlushProducers=0;
    unsigned retainedYoshiPerRole=0,retainedKickProducers=0;
    // Source per-instance maxima and unchanged native member pools, not admission.
    unsigned coinMaximumPerInstance=0,starMaximumPerInstance=0;
    unsigned nativeCoinMembers=0,nativeStarMembers=0;
};
// Read actual compiled layout/storage policy only; no scene/actor/token/pool query.
// No fixed Scenario producer extent or count18 capacity is exposed. SDI uses these
// facts before descriptive staging; actual allocator/pool checks occur later.
Limits limits();
// Runtime, before Profile allocation: actual idle registry/pools and unique typed slot.
// Called only after SDI has fenced the exact reserved placement and current scene.
void requireAvailable(const JMapInfoIter&);
// Real Producer in existing SceneResult.normalPickups.context; no pool ticket imitation.
// SDI bind stores this typed pointer in its record, no Profile layout change.
NativeKuriboPickups::Producer* reserve(NativeOriginalTakobo::Profile&);
void requirePrepared(const NativeKuriboPickups::Producer*,const NativeOriginalTakobo::Profile*);
// Invoked only by matching SDI record retirement before scene heap reclamation.
void retire(NativeKuriboPickups::Producer*,const NativeOriginalTakobo::Profile*);
}
