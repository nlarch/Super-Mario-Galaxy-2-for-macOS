
// Port G2 des Tico a rail (0x80365F10, 0x80366E20-0x80367250). Ils guident Mario sur leur
// rail puis se metamorphosent. Nerfs locaux pour ne pas changer la disposition de la classe.
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
namespace TicoRail {
    struct Entry { const Tico* actor; f32 speed; };
    static Entry sTable[16];
    static f32& speed(const Tico* actor) {
        for (Entry& e : sTable) {
            if (e.actor == actor) return e.speed;
            if (e.actor == nullptr) { e.actor = actor; e.speed = 8.0f; return e.speed; }
        }
        return sTable[0].speed;
    }
    static void waitSwitchA(Tico& t);
    static void moveRail(Tico& t);
    static void waitAfter(Tico& t);
    static void waitBefore(Tico& t);
    static void forceTalk(Tico& t);
    static void appearRail(Tico& t);
#define TICO_RAIL_NERVE(cls, fn) \
    class cls : public Nerve { \
    public: \
        virtual void execute(Spine* pSpine) const { fn(*reinterpret_cast<Tico*>(pSpine->mExecutor)); } \
    }; \
    static cls s##cls;
    TICO_RAIL_NERVE(NrvWaitSwitchA, waitSwitchA)
    TICO_RAIL_NERVE(NrvMoveRail, moveRail)
    TICO_RAIL_NERVE(NrvWaitAfter, waitAfter)
    TICO_RAIL_NERVE(NrvWaitBefore, waitBefore)
    TICO_RAIL_NERVE(NrvForceTalk, forceTalk)
    TICO_RAIL_NERVE(NrvAppearRail, appearRail)
    static void talkOrTurn(Tico& t) {
        if (t.mMsgCtrl != nullptr) MR::tryTalkNearPlayerAndStartTalkAction(&t);
        else MR::tryStartTurnAction(&t);
    }
    static bool arrived(Tico& t) { return MR::isRailReachedEdge(&t) && !MR::isRailGoingToEnd(&t); }
    static void waitSwitchA(Tico& t) {
        if (!MR::isOnSwitchA(&t)) { MR::tryStartTurnAction(&t); return; }
        MR::invalidateClipping(&t);
        if (t._15C == 8) t.setNerve(&sNrvForceTalk);
        else t.setNerve(&sNrvWaitBefore);
    }
    static void moveRail(Tico& t) {
        if (t.tryReaction()) return;
        if (arrived(t)) { t.setNerve(&sNrvWaitAfter); return; }
        if (MR::isFirstStep(&t)) std::fprintf(stderr, "[diag-rail] depart\n");
        const f32 nearest = MR::calcNearestRailCoord(&t, *MR::getPlayerPos());
        const f32 difference = MR::calcDifferenceRailCoord(&t, nearest);
        TVec3f ahead;
        MR::calcRailPosAtCoord(&ahead, &t, 10.0f * speed(&t) + MR::getRailCoord(&t));
        TVec2f screen;
        const bool visible = MR::calcScreenPosition(&screen, ahead) || MR::calcScreenPosition(&screen, t.mPosition);
        const f32 factor = 200.0f <= difference ? (visible ? 1.2f : 10.0f) : 1.0f;
        t._10C = speed(&t) * factor;
        if (5.0f < __fabsf(MR::getRailCoordSpeed(&t) - t._10C)) MR::setRailCoordSpeed(&t, t._10C);
        if (difference <= -1200.0f) t.setNerve(&sNrvWaitBefore);
        else MR::tryStartMoveTurnAction(&t);
    }
    static void waitAfter(Tico& t) {
        if (t.tryReaction()) return;
        if (MR::isFirstStep(&t)) t.setInitPose();
        if (!MR::isNear(&t, MR::getRailPointPosEnd(&t), 10.0f)) {
            if (!MR::isActionStart(&t, t._11C)) MR::startAction(&t, t._11C);
            MR::followRailPose(&t, t._114, t._114);
        } else if (!MR::isNearPlayer(&t, 500.0f)) {
            talkOrTurn(t);
        } else {
            MR::followRailPose(&t, t._114, 1.0f);
            std::fprintf(stderr, "[diag-meta] Tico rail\n");
            t.setNerve(t._180);
        }
    }
    static void waitBefore(Tico& t) {
        if (t.tryReaction()) return;
        if (MR::isFirstStep(&t)) std::fprintf(stderr, "[diag-rail] attente pos=%.0f,%.0f,%.0f coord=%.0f\n", t.mPosition.x, t.mPosition.y, t.mPosition.z, MR::getRailCoord(&t));
        const f32 nearest = MR::calcNearestRailCoord(&t, *MR::getPlayerPos());
        if (-800.0f < MR::calcDifferenceRailCoord(&t, nearest)) { t.setNerve(&sNrvMoveRail); }
        talkOrTurn(t);
    }
    static void forceTalk(Tico& t) {
        if (t.tryReaction()) return;
        if (arrived(t)) { t.setNerve(&sNrvWaitAfter); return; }
        MR::tryStartMoveTurnAction(&t);
        if (t.mMsgCtrl != nullptr) MR::tryTalkForce(t.mMsgCtrl);
    }
    static void appearRail(Tico& t) {
        if (MR::isFirstStep(&t)) {
            std::fprintf(stderr, "[diag-rail] apparition behavior=%d\n", int(t._15C));
            MR::startAction(&t, "Appear");
            s32 unused;
            if (t._15C == 6 && !MR::getRailArg1NoInit(&t, &unused)) {
                MR::moveCoordToNearestPos(&t, *MR::getPlayerPos());
                MR::followRailPose(&t, 0.99f, 1.0f);
            }
        }
        if (MR::isActionEnd(&t)) t.popNerve();
    }
    static void init(Tico& t, const JMapInfoIter& rIter) {
        MR::useStageSwitchReadA(&t, rIter);
        if (!MR::isExistRail(&t) || !MR::isValidSwitchDead(&t)) return;
        s32 value = 0;
        speed(&t) = MR::getRailArg0NoInit(&t, &value) ? static_cast<f32>(value) : 8.0f;
        t._10C = speed(&t);
        t.mParam._C = 0.0f;
        t.mParam._10 = 0.0f;
        MR::onCalcGravity(&t);
        MR::calcGravity(&t);
        MR::followRailPose(&t, 0.99f, 1.0f);
        MR::invalidateClipping(&t);
        if (!MR::isValidSwitchAppear(&t)) {
            if (MR::isValidSwitchA(&t)) t.setNerve(&sNrvWaitSwitchA);
            else t.setNerve(&sNrvWaitBefore);
        } else {
            if (t._15C == 6) t.setNerve(&sNrvMoveRail);
            else t.setNerve(&sNrvForceTalk);
            t.pushNerve(&sNrvAppearRail);
        }
        std::fprintf(stderr, "[diag-rail] Tico behavior=%d speed=%.1f\n", int(t._15C), speed(&t));
        {
            const TVec3f& end = MR::getRailPointPosEnd(&t);
            std::fprintf(stderr, "[diag-rail] pos=%.0f,%.0f,%.0f fin=%.0f,%.0f,%.0f longueur=%.0f points=%d\n", t.mPosition.x, t.mPosition.y, t.mPosition.z, end.x, end.y, end.z, MR::getRailTotalLength(&t), int(MR::getRailPointNum(&t)));
            for (s32 i = 0; i < MR::getRailPointNum(&t); ++i) {
                const TVec3f& point = MR::getRailPointPosStart(&t);
                TVec3f at; MR::calcRailPointPos(&at, &t, i);
                std::fprintf(stderr, "[diag-rail] point %d %.0f,%.0f,%.0f\n", i, at.x, at.y, at.z); (void)point;
            }
        }
    }
}

