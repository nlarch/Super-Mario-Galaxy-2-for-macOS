#pragma once
#include "NativeSceneMessages.hpp"
#include <cstdint>
namespace NativeScenarioTakoboTokenPolicy {
// Internal production record facts only, never an external capability or SDK owner.
// Caller validates actual Context state/thread/gen/owner/lifecycle before these rules.
struct Facts {
 bool pendingDescriptor=false;
 bool dataOnlyComplete=false;
 unsigned ownCredit=0;
 bool tokenBound=false;
 bool storedTokenOwnerPresent=false;
 std::uint64_t storedTokenEpoch=0;
 bool actor=false;
 bool profile=false;
 bool producer=false;
 bool factoryPublished=false;
 bool bindingProducer=false;
 bool retired=false;
};
inline bool absent(const NativeSceneMessages::SceneToken& token){return token.owner==nullptr&&token.epoch==0;}
inline bool present(const NativeSceneMessages::SceneToken& token){return token.owner!=nullptr&&token.epoch!=0;}
inline bool same(const NativeSceneMessages::SceneToken& a,const NativeSceneMessages::SceneToken& b){
 return present(a)&&present(b)&&a.owner==b.owner&&a.epoch==b.epoch;
}
inline bool emptyConstruction(const Facts& f){return !f.actor&&!f.profile&&!f.producer&&!f.factoryPublished&&!f.bindingProducer;}
inline bool untokened(const Facts& f){
 return f.pendingDescriptor&&!f.retired&&!f.tokenBound&&f.ownCredit==0&&
  !f.storedTokenOwnerPresent&&f.storedTokenEpoch==0&&emptyConstruction(f);
}
inline bool dataOnly(const Facts& f,const NativeSceneMessages::SceneToken& stored){
 return untokened(f)&&f.dataOnlyComplete&&absent(stored);
}
inline bool cancelUntokened(const Facts& f,const NativeSceneMessages::SceneToken& stored){
 // A pending descriptor can be cancelled even if a later queue prevented completion.
 return untokened(f)&&absent(stored);
}
inline bool canCommit(const Facts& f,const NativeSceneMessages::SceneToken& stored,
 const NativeSceneMessages::SceneToken& fixture,const NativeSceneMessages::SceneToken& queried,
 const NativeSceneMessages::SceneToken& cache){
 // CPP must have already called the genuine Root witness and actual sceneToken query
 // with Status::Ok. This checks value consistency; no boolean caller grant is accepted.
 return dataOnly(f,stored)&&same(fixture,queried)&&(absent(cache)||same(cache,queried));
}
inline bool boundForEffects(const Facts& f,const NativeSceneMessages::SceneToken& stored,
 const NativeSceneMessages::SceneToken& queried){
 // CPP separately requires ScenarioAdmitted and current real thread/scene/lifecycle.
 // Actual construction states remain governed by the existing actor/Profile policy.
 return !f.retired&&f.tokenBound&&f.ownCredit==1&&!f.dataOnlyComplete&&
  f.storedTokenOwnerPresent&&f.storedTokenEpoch==stored.epoch&&same(stored,queried);
}
}
