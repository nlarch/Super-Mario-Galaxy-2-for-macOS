// Port de ExterminationSwitch, d'apres 0x8029E720-0x8029EB80. Variante interrupteur A seulement.
// Absents : variante etoile (compteur a l'ecran, declareEventPowerStar), son CompleteInstant.
#include <cstdio>
#include <cstdlib>
namespace NativeMarioFixture { unsigned long long diagSceneGeneration(); }
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/NameObj/NameObjFactory.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include <cstdio>

class ExterminationSwitch : public LiveActor {
public:
    ExterminationSwitch(const char* pName) : LiveActor(pName), mGroup(nullptr), mDelay(0) {}
    virtual void init(const JMapInfoIter& rIter);
    void exeWatch();
    void exeSwitch();
    LiveActorGroup* mGroup;
    s32 livingChildren() const;
    s32 mDiagZone = -1;
    s32 mDiagId = -1;
    s32 mDelay;
};

namespace NrvExterminationSwitch {
    NEW_NERVE(ExterminationSwitchNrvWatch, ExterminationSwitch, Watch);
    NEW_NERVE(ExterminationSwitchNrvSwitch, ExterminationSwitch, Switch);
}

// G2 : les enfants de l'ilot sont des lignes ObjInfo avec un champ parent (hash 0x9848e30e), pas une table ChildObjInfo.
// Le placement les enregistre ici ; le tas de scene disparait au rechargement, d'ou le tableau statique et la generation.
namespace {
    struct DiagChild { s32 zone; s32 parent; unsigned long long gen; LiveActor* actor; };
    DiagChild sDiagChild[64];
    s32 sDiagChildNum = 0;
    unsigned long long diagGen() { return NativeMarioFixture::diagSceneGeneration(); }
}

void diagExterminationChild(s32 zone, s32 parent, NameObj* pObj) {
    const unsigned long long gen = diagGen();
    if (sDiagChildNum > 0 && sDiagChild[0].gen != gen) sDiagChildNum = 0;
    if (sDiagChildNum < 64) sDiagChild[sDiagChildNum++] = {zone, parent, gen, static_cast<LiveActor*>(pObj)};
}

s32 ExterminationSwitch::livingChildren() const {
    const unsigned long long gen = diagGen();
    s32 alive = 0;
    for (s32 i = 0; i < sDiagChildNum; i++) {
        const DiagChild& c = sDiagChild[i];
        if (c.gen == gen && c.zone == mDiagZone && c.parent == mDiagId && !MR::isDead(c.actor)) alive++;
    }
    return alive;
}

void ExterminationSwitch::init(const JMapInfoIter& rIter) {
    mDiagZone = MR::getPlacedZoneId(rIter);
    rIter.getValue<s32>("l_id", &mDiagId);
    MR::connectToSceneMapObjMovement(this);
    const s32 count = MR::getChildObjNum(rIter);
    mGroup = new LiveActorGroup("ExterminationGroup", count > 0 ? count : 1);
    for (s32 i = 0; i < count; i++) {
        // Equivalent de NameObjFactory::initChildObj (0x8029E7A0).
        const char* name = nullptr;
        MR::getChildObjName(&name, rIter, i);
        CreatorFuncPtr create = NameObjFactory::getCreator(name);
        if (create == nullptr) {
            std::fprintf(stderr, "[diag-obj] ExterminationSwitch enfant sans createur %s\n", name);
            continue;
        }
        LiveActor* child = static_cast<LiveActor*>(create(name));
        MR::initChildObj(child, rIter, i);
        mGroup->registerActor(child);
    }
    MR::invalidateClipping(this);
    MR::getJMapInfoArg1NoInit(rIter, &mDelay);
    MR::useStageSwitchWriteA(this, rIter);
    initNerve(GET_NERVE(ExterminationSwitch, ExterminationSwitchNrvWatch));
    if (MR::useStageSwitchReadAppear(this, rIter)) MR::syncStageSwitchAppear(this);
    makeActorAppeared();
    std::fprintf(stderr, "[diag-obj] ExterminationSwitch enfants=%d\n", count);
}

void ExterminationSwitch::exeWatch() {
    static const bool autoTest = std::getenv("PETARI_DIAG_EXT_AUTO") != nullptr;
    const unsigned long long gen = diagGen();
    if (autoTest && MR::isStep(this, 300)) {
        for (s32 i = 0; i < sDiagChildNum; i++) {
            const DiagChild& c = sDiagChild[i];
            if (c.gen == gen && c.zone == mDiagZone && c.parent == mDiagId && !MR::isDead(c.actor)) c.actor->kill();
        }
    }
    const s32 alive = livingChildren();
    if (mGroup->getLivingActorNum() + alive < 1) {
        std::fprintf(stderr, "[diag-obj] ExterminationSwitch id=%d tous vaincus\n", int(mDiagId));
        setNerve(GET_NERVE(ExterminationSwitch, ExterminationSwitchNrvSwitch));
    }
}

void ExterminationSwitch::exeSwitch() {
    if (MR::isValidSwitchA(this) && MR::isGreaterEqualStep(this, mDelay)) {
        MR::onSwitchA(this);
        makeActorDead();
    }
}

NameObj* createDiagExterminationSwitch(const char* pName) {
    return new ExterminationSwitch(pName);
}
