// Planète-visage « avant » du vaisseau, d'après MarioFacePlanetPrevious du DOL (0x802C78B0-0x802C7CC0) :
// vivante, elle allume son interrupteur A (5 Tico et 2 caméras de la couche A l'attendent) ; morte, elle l'éteint
// et allume son interrupteur de mort (0 au scénario 1), qui fait apparaître MarioFaceShipPlanet, la porte, les mouettes et les rails de Tico.
// Elle meurt quand le vaisseau joue « マリオ顔惑星変化 » : GameSequenceMarioFaceShipEvent (0x804B4D60) met cet événement en file
// si le résultat de niveau est IslandFleetGalaxy, étoile 1 (isClearedPowerStar, 0x804D5C80). La démo elle-même n'est pas portée :
// la mort a lieu à la première image du vaisseau, au lieu de l'action 2 « 変化開始 » de la feuille de démo.
#include <cstdio>
#include "Game/Map/PlanetMap.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"

namespace NativeMarioFixture { bool v1PrendreResultatEtoile(const char* galaxie, int scenario); }

bool gV1PlaneteTransformee = false;

class MarioFacePlanetPrevious : public PlanetMap {
public:
    MarioFacePlanetPrevious(const char* pName) : PlanetMap(pName), mEcritA(false), mEcritMort(false), mVu(false) {}
    virtual void init(const JMapInfoIter& rIter) {
        mEcritA = MR::useStageSwitchWriteA(this, rIter);
        mEcritMort = MR::useStageSwitchWriteDead(this, rIter);
        PlanetMap::init(rIter);
    }
    virtual void makeActorAppeared() {
        PlanetMap::makeActorAppeared();
        if (mEcritA) MR::onSwitchA(this);
    }
    virtual void makeActorDead() {
        PlanetMap::makeActorDead();
        if (mEcritA) MR::offSwitchA(this);
    }
    virtual void kill() {
        PlanetMap::kill();
        if (mEcritMort) MR::onSwitchDead(this);
        std::fprintf(stderr, "[v1-transfo] MarioFacePlanetPrevious retiree, interrupteur de mort %s\n", mEcritMort ? "allume" : "absent");
    }
    virtual void control() {
        PlanetMap::control();
        if (mVu) return;
        mVu = true;
        if (NativeMarioFixture::v1PrendreResultatEtoile("IslandFleetGalaxy", 1)) {
            std::fprintf(stderr, "[v1-transfo] evenement マリオ顔惑星変化 : resultat IslandFleetGalaxy 1\n");
            kill();
            // Feuille Player de la démo, ligne « 変化開始 » : Mario passe à la position « マリオ位置[変化後] » (0, 2120, 417), sur le nouveau pont.
            gV1PlaneteTransformee = true;
            MR::setPlayerPos("\203}\203\212\203I\210\312\222u[\225\317\211\273\214\343]");
            std::fprintf(stderr, "[v1-transfo] Mario place sur le pont transforme\n");
        }
    }
    bool mEcritA;
    bool mEcritMort;
    bool mVu;
};

NameObj* createV1MarioFacePlanetPrevious(const char* pName) { return new MarioFacePlanetPrevious(pName); }


// Planète-visage « après » : PlanetMap inchangé (apparition sur SW_APPEAR=0), avec la trace qui prouve son état.
class V1MarioFaceShipPlanet : public PlanetMap {
public:
    V1MarioFaceShipPlanet(const char* pName) : PlanetMap(pName), mInit(false) {}
    virtual void init(const JMapInfoIter& rIter) { PlanetMap::init(rIter); mInit = true; std::fprintf(stderr, "[v1-transfo] MarioFaceShipPlanet creee, %s\n", MR::isDead(this) ? "cachee" : "visible"); }
    virtual void makeActorAppeared() { PlanetMap::makeActorAppeared(); if (mInit) std::fprintf(stderr, "[v1-transfo] MarioFaceShipPlanet apparait\n"); }
    bool mInit;
};
NameObj* createV1MarioFaceShipPlanet(const char* pName) { return new V1MarioFaceShipPlanet(pName); }
