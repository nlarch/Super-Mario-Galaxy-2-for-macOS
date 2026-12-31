#pragma once
class SceneDataInitializer;
namespace NativeSceneMessages { struct SceneToken; }
namespace NativeOriginalStageComposition {
// Data-only guard: existing global CommonAdmitted plus complete unique pending row,
// zero Scenario90 credit/token/actor/producer. Never an actor/Ready capability.
void requireSourceScenarioTakoboDataOnlyPhase(const SceneDataInitializer&,unsigned long long generation);
// Actual post-initializeSceneMessages witness, then atomic token+owncredit+admission.
void bindSourceScenarioTakoboSceneToken(SceneDataInitializer&,unsigned long long generation,const NativeSceneMessages::SceneToken& actualToken);
}
namespace NativeMarioFixture {
// Root implementation reads the genuine current Fixture's existing init result,
// initializer/generation and private mSceneMessagesAcquired/mSceneMessageToken.
// False until real initializeSceneMessages returned; passed token alone grants none.
bool sourceScenarioTakoboSceneMessagesCurrent(const SceneDataInitializer&,unsigned long long generation,const NativeSceneMessages::SceneToken& actualToken);
}
