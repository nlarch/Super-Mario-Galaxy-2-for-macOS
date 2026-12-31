// Noyau de la planète du vaisseau (MarioFaceShipPlanetCore), 8 novembre 2026.
// Dans le DOL, l'objet est un AutoMakeMapObj : InitActor.bcsv de son archive donne « Executor MapObj » (pas « Planet »),
// le modèle du même nom et un rayon de clipping de 2267.9. Le port le créait en PlanetMap (lot étape 6) : dessiné avec les
// planètes, il couvrait d'un disque noir la cabine ChangeRoom (place à la rose des vents), capture de Nicolas sur c186.
// Ici : modèle et animations de l'archive, rattaché à la scène comme un objet de décor, sans collision (l'archive n'en a pas).
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/ObjUtil.hpp"

class V1PlanetCore : public LiveActor {
public:
    V1PlanetCore(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter) {
        MR::initDefaultPos(this, rIter);
        initModelManagerWithAnm("MarioFaceShipPlanetCore", nullptr, false);
        MR::connectToSceneMapObj(this);
        MR::setClippingTypeSphere(this, 2267.9f);
        bool anim = MR::tryStartAllAnim(this, "MarioFaceShipPlanetCore");
        makeActorAppeared();
        std::fprintf(stderr, "[v1-noyau] MarioFaceShipPlanetCore cree en objet de decor (MapObj) en %.0f,%.0f,%.0f, animations %d\n",
                     mPosition.x, mPosition.y, mPosition.z, int(anim));
    }
};

NameObj* createV1PlanetCore(const char* pName) {
    return new V1PlanetCore(pName);
}
