#pragma once
class Takobo;
namespace NativeOriginalStageComposition {
// Private subtype destructor, BEFORE genuine Takobo/Profile/base destruction.
// Matching actor POD only; supports FactoryCreated/profileNULL, no active SDK lease.
void retireSourceScenarioTakoboFactoryActor(const Takobo*);
}
