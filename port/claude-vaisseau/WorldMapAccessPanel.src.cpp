// Panneau jaune devant la barre du vaisseau, d'après le comportement de 0x8032CA30-0x8032D660 et Dolphin (e20, e22).
// Mario monte dessus : le panneau s'allume. Il y reste au sol 20 images : démo « ワールドマップ移動開始 », Mario figé,
// flou central, fondu à l'image 20, puis à l'image 30 la carte du monde est demandée. Il descend avant : le panneau s'éteint.
#include <cstdio>
#include <cstdlib>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/MathUtil.hpp"

namespace NativeMarioFixture { void v1AllerALaCarte(); }

class WorldMapAccessPanel : public LiveActor {
public:
    WorldMapAccessPanel(const char* pName) : LiveActor(pName), mWorldId(-1), mArg1(-1), mOffCount(0), mOnCount(0) {}
    virtual void init(const JMapInfoIter& rIter);
    void exeWait();
    void exeOn();
    void exeMove();
    bool isRiding() const;
    bool isStanding() const;
    s32 mWorldId;
    s32 mArg1;
    s32 mOffCount;
    s32 mOnCount;
};

namespace {
    NEW_NERVE(WorldMapAccessPanelNrvWait, WorldMapAccessPanel, Wait);
    NEW_NERVE(WorldMapAccessPanelNrvOn, WorldMapAccessPanel, On);
    NEW_NERVE(WorldMapAccessPanelNrvMove, WorldMapAccessPanel, Move);
    // Données de l'archive (InitSensor.bcsv) : deux sphères sur le joint Panel, à l'avant et à l'arrière.
    const f32 cHitRadius = 170.0f;
    const f32 cHit2Radius = 130.0f;
    const s32 cRideFrame = 20;   // images au sol avant la démo (0x8032CD50 : compteur > 19)
    const s32 cOffFrame = 10;    // images hors du panneau avant de l'éteindre (compteur > 9)
    const s32 cWipeFrame = 20;   // 0x8032CEA0 : fondu à l'image 0x14
    const s32 cRequestFrame = 30;  // fin de démo et demande de carte à l'image 0x1E
}

void WorldMapAccessPanel::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("WorldMapAccessPanel", nullptr, false);
    MR::connectToSceneMapObj(this);
    MR::getJMapInfoArg0NoInit(rIter, &mWorldId);
    MR::getJMapInfoArg1NoInit(rIter, &mArg1);
    initHitSensor(3);
    MR::addBodyMessageSensorMapObj(this);
    MR::addHitSensorMapObj(this, "Hit", 8, cHitRadius, TVec3f(0.0f, 0.0f, 120.0f));
    MR::addHitSensorMapObj(this, "Hit2", 8, cHit2Radius, TVec3f(0.0f, 0.0f, -60.0f));
    MR::initCollisionParts(this, "WorldMapAccessPanel", getSensor("body"), nullptr);
    initSound(4, false);
    MR::invalidateClipping(this);
    initNerve(&WorldMapAccessPanelNrvWait::sInstance);
    makeActorAppeared();
    MR::startBrkAndSetFrameAndStop(this, "Access", 0.0f);
    std::fprintf(stderr, "[v1-panneau] cree en %.0f,%.0f,%.0f monde=%d\n", mPosition.x, mPosition.y, mPosition.z, int(mWorldId));
}

bool WorldMapAccessPanel::isRiding() const {
    // 0x8032D330 : Mario posé sur la collision du panneau, dans l'une des deux sphères.
    if (!MR::isOnPlayer(this)) return false;
    auto* self = const_cast<WorldMapAccessPanel*>(this);
    return MR::calcDistanceToPlayer(MR::getSensorPos(self->getSensor("Hit"))) <= cHitRadius
        || MR::calcDistanceToPlayer(MR::getSensorPos(self->getSensor("Hit2"))) <= cHit2Radius;
}

bool WorldMapAccessPanel::isStanding() const {
    // 0x8032D430 : même test des sphères, Mario au sol.
    auto* self = const_cast<WorldMapAccessPanel*>(this);
    const bool inside = MR::calcDistanceToPlayer(MR::getSensorPos(self->getSensor("Hit"))) < cHitRadius
        || MR::calcDistanceToPlayer(MR::getSensorPos(self->getSensor("Hit2"))) < cHit2Radius;
    return inside && MR::isOnGroundPlayer();
}

void WorldMapAccessPanel::exeWait() {
    // Test seulement : PETARI_V1_PANNEAU_TP=IMAGE pose Mario sur le panneau, tant que le pont transformé du vaisseau manque.
    if (const char* tp = std::getenv("PETARI_V1_PANNEAU_TP")) {
        static s32 frame = 0;
        if (++frame >= std::atoi(tp) && frame % 30 == 0 && frame < std::atoi(tp) + 300) {
            TVec3f pos(mPosition.x, mPosition.y + 60.0f, mPosition.z);
            MR::setPlayerPos(pos);
            std::fprintf(stderr, "[v1-panneau] test : Mario pose sur le panneau\n");
        }
    }
    if (isRiding()) {
        MR::startSound(this, "SE_OJ_WORLD_MAP_PANEL_ON", -1, -1);
        MR::startBrk(this, "Access");
        std::fprintf(stderr, "[v1-panneau] Mario monte sur le panneau\n");
        setNerve(&WorldMapAccessPanelNrvOn::sInstance);
    }
}

void WorldMapAccessPanel::exeOn() {
    if (isStanding()) {
        mOffCount = 0;
        if (++mOnCount >= cRideFrame) {
            std::fprintf(stderr, "[v1-panneau] demo vers la carte\n");
            setNerve(&WorldMapAccessPanelNrvMove::sInstance);
        }
        return;
    }
    mOnCount = 0;
    if (++mOffCount >= cOffFrame) {
        mOffCount = 0;
        MR::startBrkAndSetFrameAndStop(this, "Access", 0.0f);
        std::fprintf(stderr, "[v1-panneau] Mario descend\n");
        setNerve(&WorldMapAccessPanelNrvWait::sInstance);
    }
}

void WorldMapAccessPanel::exeMove() {
    if (MR::isFirstStep(this)) {
        MR::setPlayerPosAndWait(*MR::getPlayerPos());
        MR::startBck(this, "Access", nullptr);
        MR::stopStageBGM(30);
        MR::startCenterScreenBlur(60, 15.0f, 80, 5, 30);
    }
    if (MR::isStep(this, cWipeFrame)) MR::closeSystemWipeCircle(-1);
    if (MR::isStep(this, cRequestFrame)) {
        std::fprintf(stderr, "[v1-panneau] carte demandee monde=%d\n", int(mWorldId));
        NativeMarioFixture::v1AllerALaCarte();
    }
}

NameObj* createV1WorldMapAccessPanel(const char* pName) {
    return new WorldMapAccessPanel(pName);
}
