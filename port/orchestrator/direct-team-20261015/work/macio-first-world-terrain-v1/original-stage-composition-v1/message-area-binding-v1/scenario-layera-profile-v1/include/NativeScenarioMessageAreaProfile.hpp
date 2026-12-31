#pragma once
class JMapInfoIter;
class AreaObj;
namespace NativeOriginalStageComposition {
struct ScenarioMessageAreaProfile {
    unsigned tupleIndex = ~0u;
    int expectedZone = -1;
    const char* expectedZoneName = nullptr;
    const char* expectedMember = nullptr;
};
// Pure exact original tuple classification only; caller proves queue/owner/membership/buffer.
int scenarioMessageAreaTupleIndex(const JMapInfoIter&, ScenarioMessageAreaProfile&);
// Existing SDI Context owns source Priority of the actual whole MessageArea instance.
// Fences and exact Common7/Scenario2 provenance precede record/actor/iter borrows.
// Called at source AreaObj.init Priority point after eight args, before StageSwitch/manager entry.
void registerSourceMessageAreaPriority(AreaObj&, const JMapInfoIter&, int priority);
// Reset output on failure; current POD instance/thread/generation/messages before any actor borrow.
// Active registration/entry only; teardown clears Context POD without an active-lease query.
bool sourceMessageAreaPriority(const AreaObj*, int& priority);
}
