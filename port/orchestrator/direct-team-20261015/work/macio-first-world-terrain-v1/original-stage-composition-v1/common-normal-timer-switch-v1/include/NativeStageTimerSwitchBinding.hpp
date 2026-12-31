#pragma once
class StageDataHolder;class JMapInfoIter;
namespace NativeOriginalStageComposition {
enum class TimerSwitchBindingStatus {Qualified,WrongName,UnsupportedFields};
struct TimerSwitchBindingFields {
 unsigned tupleIndex=~0u;
 int expectedZone=-1,placementId=-1,timeLimit=-1,switchA=-1,switchB=-1;
 const char* expectedMember=nullptr;
 const char* failedField=nullptr;
};
// Pure preflight on actual ownerFor/row: no singleton, actor/resource/request effects or switch read.
TimerSwitchBindingStatus inspectTimerSwitch(const StageDataHolder&,const JMapInfoIter&,TimerSwitchBindingFields&);
}
