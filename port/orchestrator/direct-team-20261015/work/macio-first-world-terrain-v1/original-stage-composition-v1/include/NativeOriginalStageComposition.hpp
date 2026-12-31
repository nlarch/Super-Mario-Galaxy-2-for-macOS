#pragma once
// Private scene-owner seam; no new SDK class or app snapshot layout.
class SceneDataInitializer;
namespace NativeOriginalStageComposition {
enum class Status : unsigned { Inactive, Prepared, CommonAdmitted, ScenarioAdmitted, Refused, Invalidated };
enum class Reason : unsigned { None, ProfileMismatch, OwnerMismatch, GenerationMismatch, InvalidQueue,
    UnknownCreator, UnqualifiedG2Creator, UnsupportedShape, MissingG2Binding, MissingResource };
enum class Queue : unsigned { CommonHigh, CommonNormal, ScenarioHigh, ScenarioNormal, Deferred };
struct Failure {
    unsigned long long generation=0;
    Reason reason=Reason::None;
    Queue queue=Queue::CommonHigh;
    const void* initializer=nullptr;
    const void* root=nullptr;
    const void* owner=nullptr;
    const void* table=nullptr;
    const void* creator=nullptr;
    const char* zoneName=nullptr;
    const char* tableName=nullptr;
    const char* objectName=nullptr;
    int zone=-1,row=-1,placementId=-1,shapeId=-1,group=-1;
    int groups=0,occurrences=0;
};
// Exact new opt-in; engine FIXTURE remains1, manual selection flags are not required.
bool requested();
// Called on the actual scene-owned SDI, before its source startStageFileLoad().
Status begin(SceneDataInitializer&, unsigned long long generation);
// Status is a phase/capability fact, never a promise that actors/world are ready.
Status status(const SceneDataInitializer&, unsigned long long generation);
// Borrowed strings/pointers: owner thread only, before invalidation; never app dereferences.
bool readFirstFailure(const SceneDataInitializer&, unsigned long long generation, Failure&);
// Before a request or scene/base-heap teardown. No SDK dereference during invalidation.
void invalidate(const SceneDataInitializer&, unsigned long long generation);
}
