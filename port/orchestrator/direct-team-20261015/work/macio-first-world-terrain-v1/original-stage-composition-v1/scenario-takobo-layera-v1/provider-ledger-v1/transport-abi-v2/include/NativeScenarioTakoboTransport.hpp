#pragma once
class NameObj;
class Takobo;
class JMapInfoIter;
namespace NativeOriginalStageComposition {
// Exact SDK CreationFuncPtr/CreatorFuncPtr shape; no function-pointer conversion.
using SourceScenarioTakoboCreationFunc=NameObj* (*)(const char*);
enum class ScenarioTakoboTransport : unsigned { GeneralDispatch, Apart };
// Implemented by the private genuine-Takobo subtype TU; only the exact row8 bridge.
NameObj* createSourceScenarioTakoboGuarded(const char* actualJapaneseName,const JMapInfoIter&,SourceScenarioTakoboCreationFunc actualCreator);
// Implemented by SDI; actual constructor return pointer, once, before placement init.
void publishSourceScenarioTakoboFactoryActor(Takobo&,const JMapInfoIter&,SourceScenarioTakoboCreationFunc actualCreator);
// Implemented by SDI; pointer/POD then runtime Ready/lease before ordinary dispatch.
// Apart is explicitly Unsupported and refuses before any endpoint read or write.
void requireSourceScenarioTakoboTransportCurrent(const Takobo*,ScenarioTakoboTransport);
}
