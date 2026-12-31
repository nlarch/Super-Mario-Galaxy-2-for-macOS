// Port de SuperDreamer, d'apres 0x80360CC0. Guide cosmique : isMakeAppear (0x80361880) reste faux hors mode guide.
// Interrompu avant les branches NPC : l'acteur est cree, son modele charge, et il reste mort.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>

class SuperDreamer : public LiveActor {
public:
    SuperDreamer(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
};

void SuperDreamer::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("HelperWitch", nullptr, false);
    MR::connectToSceneNpc(this);
    MR::setClippingTypeSphere(this, 300.0f);
    makeActorDead();
    std::fprintf(stderr, "[diag-obj] SuperDreamer cree, mort %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
}

NameObj* createDiagSuperDreamer(const char* pName) {
    return new SuperDreamer(pName);
}
