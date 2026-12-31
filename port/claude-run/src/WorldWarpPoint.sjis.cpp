// Portails vers le monde suivant et le précédent, au large du vaisseau (WorldWarpPointEntrance / WorldWarpPointExit),
// d'après le comportement de 0x80296870 et des fonctions 0x804D7760, 0x804D76D0, 0x804D8250.
// Dans le jeu, l'entrée n'apparaît que si le résultat de partie signale l'arrivée d'un monde précédent, la sortie que s'il
// signale le départ vers le monde suivant (drapeaux du résultat de carte). Ces passages de monde n'existent pas dans la V1 :
// les deux portails restent morts, comme le jeu dans cet état. Modèle MiniWorldWarpPoint chargé pour garder l'acteur complet.
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/StringUtil.hpp"

class WorldWarpPoint : public LiveActor {
public:
    WorldWarpPoint(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
};

namespace {
    // Drapeaux du résultat de carte lus par le jeu (PlayResultWorldMapHolder +0x22C et +0x22D) : jamais levés dans la V1.
    bool isArrivedFromPreviousWorld() { return false; }
    bool isLeavingToNextWorld() { return false; }
}

void WorldWarpPoint::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("MiniWorldWarpPoint", nullptr, false);
    MR::connectToSceneMapObj(this);
    const char* name = nullptr;
    MR::getObjectName(&name, rIter);
    const bool entrance = name && MR::isEqualString(name, "WorldWarpPointEntrance");
    const bool shown = entrance ? isArrivedFromPreviousWorld() : isLeavingToNextWorld();
    if (shown) {
        makeActorAppeared();
    } else {
        makeActorDead();
    }
    std::fprintf(stderr, "[v1-portail] %s cree en %.0f,%.0f,%.0f, %s (passage de monde absent de la V1)\n", name ? name : "?",
                 mPosition.x, mPosition.y, mPosition.z, shown ? "visible" : "mort");
}

NameObj* createV1WorldWarpPoint(const char* pName) {
    return new WorldWarpPoint(pName);
}
