// Cabine de changement du vaisseau (ChangeRoom), d'après le comportement de 0x80281230-0x80281C30 et les données de ChangeRoom.arc.
// Avant la fin du jeu, seul cas de la V1 : la cabine est fermée. Modèle immobile, animation Wait arrêtée à sa dernière image,
// couleurs et marques figées à l'image 0, deux collisions (ChangeRoom et ChangeRoomOpen) actives, capteurs coupés.
// Après la fin du jeu, la porte s'ouvre par l'interrupteur A et l'entrée fait changer Mario pour Luigi : non porté, journalisé.
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/CollisionParts.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/EventUtil.hpp"

class ChangeRoom : public LiveActor {
public:
    ChangeRoom(const char* pName) : LiveActor(pName), mOpenParts(nullptr) {}
    virtual void init(const JMapInfoIter& rIter);
    void exeClosed();
    CollisionParts* mOpenParts;
};

namespace {
    NEW_NERVE(ChangeRoomNrvClosed, ChangeRoom, Closed);
    // Données de l'archive (InitSensor.bcsv) : sphère Body de rayon 220 et Push de rayon 350, devant la porte.
    const f32 cBodyRadius = 220.0f;
    const f32 cPushRadius = 350.0f;
    // Image des animations de couleur et de marques avant la fin du jeu (constante 0x807DCEBC du DOL : 0.0).
    const f32 cClosedFrame = 0.0f;
}

void ChangeRoom::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("ChangeRoom", nullptr, false);
    MR::connectToSceneMapObj(this);
    MR::setClippingTypeSphereContainsModelBoundingBox(this, 300.0f);
    initSound(4, false);
    initHitSensor(3);
    MR::addHitSensorMapObj(this, "Body", 8, cBodyRadius, TVec3f(0.0f, 1700.0f, -890.0f));
    MR::addHitSensorMapObj(this, "Collision", 8, 0.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorMapObj(this, "Push", 8, cPushRadius, TVec3f(0.0f, 1800.0f, -890.0f));

    // Matrice de base : haut opposé à la gravité de l'acteur, avant pris sur l'axe z de sa rotation, à sa position.
    TPos3f rotation;
    rotation.identity();
    MR::makeMtxTR(rotation, this);
    TVec3f front(rotation.mMtx[0][2], rotation.mMtx[1][2], rotation.mMtx[2][2]);
    TVec3f up(-mGravity.x, -mGravity.y, -mGravity.z);
    TPos3f base;
    base.identity();
    MR::makeMtxUpFrontPos(&base, up, front, mPosition);
    MR::setBaseTRMtx(this, base);

    // Les deux collisions suivent la matrice de base de l'acteur.
    MR::initCollisionParts(this, "ChangeRoom", getSensor("Collision"), getBaseMtx());
    mOpenParts = MR::createCollisionPartsFromLiveActor(this, "ChangeRoomOpen", getSensor("Collision"), getBaseMtx(), MR::CollisionScaleType_Unk2);
    MR::validateCollisionParts(mOpenParts);

    initNerve(&ChangeRoomNrvClosed::sInstance);
    // Apparition liée à l'interrupteur d'apparition s'il est placé, sinon visible tout de suite.
    if (MR::useStageSwitchReadAppear(this, rIter)) {
        MR::syncStageSwitchAppear(this);
    } else {
        makeActorAppeared();
    }
    MR::startBck(this, "Wait", nullptr);
    MR::setBckFrameAndStop(this, MR::getBckFrameMax(this));
    MR::startBrk(this, "ChangeColors");
    MR::setBrkFrameAndStop(this, cClosedFrame);
    MR::startBtk(this, "ChangeMarks");
    MR::setBtkFrameAndStop(this, cClosedFrame);
    std::fprintf(stderr, "[v1-changeroom] cree en %.0f,%.0f,%.0f, ferme (ouverture apres la fin du jeu non portee)\n", mPosition.x, mPosition.y, mPosition.z);
}

void ChangeRoom::exeClosed() {
    if (MR::isFirstStep(this)) {
        MR::invalidateHitSensors(this);
    }
}

NameObj* createV1ChangeRoom(const char* pName) {
    return new ChangeRoom(pName);
}
