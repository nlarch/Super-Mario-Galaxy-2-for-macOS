// Port de LuigiIntrusively, d'apres 0x80351170. Classe LuigiTalkNpc. fn_804D7F10 exige le drapeau d'evenement 0x806FF418 (apparition de Luigi), eteint sur une sauvegarde neuve.
// Interrompu avant les branches NPC : l'acteur est cree, son modele charge, et il reste mort.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <cstdio>

class LuigiIntrusively : public LiveActor {
public:
    LuigiIntrusively(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
};

void LuigiIntrusively::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("LuigiNPC", nullptr, false);
    MR::connectToSceneNpc(this);
    MR::setClippingTypeSphere(this, 300.0f);
    makeActorDead();
    std::fprintf(stderr, "[diag-obj] LuigiIntrusively cree, mort %.0f %.0f %.0f\n", mPosition.x, mPosition.y, mPosition.z);
}

NameObj* createDiagLuigiIntrusively(const char* pName) {
    return new LuigiIntrusively(pName);
}
