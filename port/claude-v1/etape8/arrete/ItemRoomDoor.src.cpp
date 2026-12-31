// Porte de la salle aux objets du vaisseau (ItemRoomDoor), d'après le comportement de 0x802B8A80-0x802B8E10 et les données de ItemRoomDoor.arc.
// Fermée, elle porte sa collision. Avec l'argument 0 absent (-1), Mario à portée du capteur Open l'ouvre : animation d'ouverture,
// collision coupée. Ouverte, elle se referme quand Mario s'éloigne à plus de 450 du capteur Open, et sa collision revient en fin
// d'animation. Mario dans le capteur Into lance, dans le jeu, la démo d'entrée dans la salle aux objets : non portée, journalisée.
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"

class ItemRoomDoor : public LiveActor {
public:
    ItemRoomDoor(const char* pName) : LiveActor(pName), mCanOpen(false), mIntoLogged(false) {}
    virtual void init(const JMapInfoIter& rIter);
    void exeCloseWait();
    void exeOpen();
    void exeOpenWait();
    void exeClose();
    bool isPlayerInSensor(const char* pSensorName) const;
    bool mCanOpen;
    bool mIntoLogged;
};

namespace {
    NEW_NERVE(ItemRoomDoorNrvCloseWait, ItemRoomDoor, CloseWait);
    NEW_NERVE(ItemRoomDoorNrvOpen, ItemRoomDoor, Open);
    NEW_NERVE(ItemRoomDoorNrvOpenWait, ItemRoomDoor, OpenWait);
    NEW_NERVE(ItemRoomDoorNrvClose, ItemRoomDoor, Close);
    // Données de l'archive (InitSensor.bcsv) : capteurs sur le joint ItemRoomDoorLocation.
    const f32 cOpenRadius = 320.0f;
    const f32 cIntoRadius = 250.0f;
    // Distance au capteur Open au-delà de laquelle la porte ouverte se referme (constante 0x807DD8C0 du DOL : 450.0).
    const f32 cCloseDistance = 450.0f;
    // Clipping de l'archive (InitActor.bcsv, ligne Clipping : sphère de 2500), appliqué par initActor dans le jeu.
    const f32 cClippingRadius = 2500.0f;
}

void ItemRoomDoor::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("ItemRoomDoor", nullptr, false);
    MR::connectToSceneMapObj(this);
    initHitSensor(3);
    MR::addHitSensorMapObj(this, "Body", 8, 0.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "Open", "ItemRoomDoorLocation", 8, cOpenRadius, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "Into", "ItemRoomDoorLocation", 8, cIntoRadius, TVec3f(0.0f, 400.0f, 0.0f));
    MR::initCollisionParts(this, "ItemRoomDoor", getSensor("Body"), nullptr);
    // Sans ce rayon, celui du modèle mettait la porte hors champ dès que Mario s'en approchait : l'état fermé ne tournait plus.
    MR::setClippingTypeSphere(this, cClippingRadius);
    initNerve(&ItemRoomDoorNrvCloseWait::sInstance);
    // Argument 0 absent : la porte peut s'ouvrir ; présent : elle reste fermée.
    bool locked = false;
    MR::getJMapInfoArg0NoInit(rIter, &locked);
    mCanOpen = !locked;
    if (MR::useStageSwitchReadAppear(this, rIter)) {
        MR::syncStageSwitchAppear(this);
    } else {
        makeActorAppeared();
    }
    std::fprintf(stderr, "[v1-porte] cree en %.0f,%.0f,%.0f, fermee, ouverture %s\n", mPosition.x, mPosition.y, mPosition.z,
                 mCanOpen ? "possible" : "bloquee");
}

bool ItemRoomDoor::isPlayerInSensor(const char* pSensorName) const {
    HitSensor* sensor = const_cast<ItemRoomDoor*>(this)->getSensor(pSensorName);
    return sensor && MR::calcDistanceToPlayer(sensor->mPosition) < sensor->mRadius;
}

void ItemRoomDoor::exeCloseWait() {
    // Trace de diagnostic : position du capteur Open, rayon et distance de Mario, toutes les 120 images de l'état fermé.
    if (getNerveStep() % 120 == 1) {
        HitSensor* open = getSensor("Open");
        std::fprintf(stderr, "[v1-porte] fermee : capteur Open en %.0f,%.0f,%.0f rayon %.0f, Mario a %.0f, cache=%d clip=%d\n",
                     open->mPosition.x, open->mPosition.y, open->mPosition.z, open->mRadius, MR::calcDistanceToPlayer(open->mPosition),
                     int(MR::isHiddenModel(this)), int(MR::isClipped(this)));
    }
    if (mCanOpen && isPlayerInSensor("Open")) {
        setNerve(&ItemRoomDoorNrvOpen::sInstance);
    }
}

void ItemRoomDoor::exeOpen() {
    // Le jeu pose l'animation d'ouverture à sa dernière image, puis attend la fin de la démo d'ouverture ;
    // sans ce système de démo, la porte passe ouverte à l'image suivante.
    if (MR::isFirstStep(this)) {
        MR::startBck(this, "ItemRoomDoorOpen", nullptr);
        MR::setAllAnimFrameAtEnd(this, "ItemRoomDoorOpen");
        MR::invalidateCollisionParts(this);
        std::fprintf(stderr, "[v1-porte] ouverture\n");
        return;
    }
    setNerve(&ItemRoomDoorNrvOpenWait::sInstance);
}

void ItemRoomDoor::exeOpenWait() {
    HitSensor* open = getSensor("Open");
    if (MR::calcDistanceToPlayer(open->mPosition) >= cCloseDistance) {
        setNerve(&ItemRoomDoorNrvClose::sInstance);
        return;
    }
    if (!mIntoLogged && isPlayerInSensor("Into")) {
        mIntoLogged = true;
        std::fprintf(stderr, "[v1-porte] Mario a l'entree : salle aux objets non portee\n");
    }
}

void ItemRoomDoor::exeClose() {
    if (MR::isFirstStep(this)) {
        MR::startBck(this, "ItemRoomDoorClose", nullptr);
        mIntoLogged = false;
        std::fprintf(stderr, "[v1-porte] fermeture\n");
    }
    if (MR::isBckStopped(this)) {
        MR::validateCollisionParts(this);
        setNerve(&ItemRoomDoorNrvCloseWait::sInstance);
    }
}

NameObj* createV1ItemRoomDoor(const char* pName) {
    return new ItemRoomDoor(pName);
}
