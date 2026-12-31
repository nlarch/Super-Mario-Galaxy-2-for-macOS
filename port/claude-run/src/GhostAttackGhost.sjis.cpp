// Port de GhostAttackGhost, d'apres 0x80349360. Fantome de Luigi : mort tant que isGhostLuigiOpenInCurrentStage est faux.
// Interrompu avant les branches NPC : l'acteur est cree, son modele charge, et il reste mort.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>

class GhostAttackGhost : public LiveActor {
public:
    GhostAttackGhost(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
};

void GhostAttackGhost::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("GhostAttackGhost", nullptr, false);
    MR::connectToSceneNpc(this);
    MR::setClippingTypeSphere(this, 300.0f);
    makeActorDead();
    std::fprintf(stderr, "[diag-obj] GhostAttackGhost cree, mort %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
}

NameObj* createDiagGhostAttackGhost(const char* pName) {
    return new GhostAttackGhost(pName);
}
