#pragma once
class JMapInfoIter;
namespace NativeOriginalStageComposition {
// Pure exact original root LayerA AreaObjInfo profile; no owner/singleton/SDK effects.
// Returns the ordinal 0..8 of rows0,2..9, otherwise -1. Caller proves actual owner/member/queue.
int scenarioViewGroupTupleIndex(const JMapInfoIter&);
}
