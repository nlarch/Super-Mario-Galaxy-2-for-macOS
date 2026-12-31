// Port de Dreamer, d'apres 0x803486C0. Guide cosmique : isMakeAppear (0x80348E50) reste faux hors mode guide, ni interrupteur ni compte d'echecs.
// Interrompu avant les branches NPC : l'acteur est cree, son modele charge, et il reste mort.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>

class Dreamer : public LiveActor {
public:
    Dreamer(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
};

void Dreamer::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("Dreamer", nullptr, false);
    MR::connectToSceneNpc(this);
    MR::setClippingTypeSphere(this, 300.0f);
    makeActorDead();
    std::fprintf(stderr, "[diag-obj] Dreamer cree, mort %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
}

NameObj* createDiagDreamer(const char* pName) {
    return new Dreamer(pName);
}
