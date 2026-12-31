// Meister du vaisseau, d'après Meister du DOL (0x80352200-0x80352B50) :
// PNJ, modèle Meister et animations à part dans MeisterAnim ; attente Wait, parole TalkA, réactions Spin, Trampled, Pointing ;
// effet HeadLight tant qu'il est là ; dialogue « Meister » + MessageId de la zone (Meister002 au scénario 1).
// Le flux Meister002 passe par deux branches de condition 0 (arguments 17 et 15) et deux événements 3 :
// les fonctions de branche du DOL (0x80353E90, 0x80353FF0) rendent 1 pour 15 et 17 ; l'événement 3 rend vrai (déduit).
// Non portés : les 13 rôles de démo (lecteur G2 absent), MeisterTalkHolder et ses conditions 0 à 2, la lumière de démo.
#include <cstdio>
#include "Game/NPC/NPCActor.hpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/NPC/TalkMessageFunc.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/NPCUtil.hpp"
#include "Game/Util/TalkUtil.hpp"
#include "Game/Util/ObjUtil.hpp"

extern bool gV1PlaneteTransformee;

class Meister : public NPCActor {
public:
    Meister(const char* pName) : NPCActor(pName), mPlace(false) {}
    virtual void control();
    bool mPlace;
    virtual void init(const JMapInfoIter& rIter);
    virtual void makeActorAppeared();
    virtual void makeActorDead();
    void exeWait();
    bool branchFunc(u32 arg) { std::fprintf(stderr, "[v1-meister] branche %u : oui\n", unsigned(arg)); return true; }
    bool eventFunc(u32 arg) { std::fprintf(stderr, "[v1-meister] evenement %u\n", unsigned(arg)); return true; }
};

namespace NrvMeister {
    NEW_NERVE(MeisterNrvWait, Meister, Wait);
};

void Meister::init(const JMapInfoIter& rIter) {
    NPCActorCaps caps("Meister");
    caps.setDefault();
    caps.mPosition = false;
    caps.mModel = false;
    caps.mWaitNerve = GET_NERVE(Meister, MeisterNrvWait);
    MR::initDefaultPosAndQuat(this, rIter);
    initModelManagerWithAnm("Meister", "MeisterAnim", false);
    mParam._14 = "Wait";
    mParam._18 = "Wait";
    mParam._1C = "TalkA";
    mParam._20 = "TalkA";
    _130 = "Spin";
    _134 = "Trampled";
    _138 = "Pointing";
    _13C = "Spin";
    initialize(rIter, caps);
    if (mMsgCtrl != nullptr) {
        MR::registerBranchFunc(mMsgCtrl, TalkMessageFunc< Meister >(this, &Meister::branchFunc));
        MR::registerEventFunc(mMsgCtrl, TalkMessageFunc< Meister >(this, &Meister::eventFunc));
    }
    std::fprintf(stderr, "[v1-meister] cree, dialogue %s\n", mMsgCtrl != nullptr ? "oui" : "non");
}

void Meister::makeActorAppeared() {
    NPCActor::makeActorAppeared();
    if (MR::isRegisteredEffect(this, "HeadLight")) MR::emitEffect(this, "HeadLight");
}

void Meister::makeActorDead() {
    if (MR::isRegisteredEffect(this, "HeadLight")) MR::deleteEffect(this, "HeadLight");
    NPCActor::makeActorDead();
}

// Feuille Action de « マリオ顔惑星変化 », ligne « 変化開始 » : Meister va à « マイスター位置[変化後] » (252, 2138, 699).
// Seule la position est reprise ; l'orientation de la position nommée ne l'est pas.
void Meister::control() {
    NPCActor::control();
    if (mPlace || !gV1PlaneteTransformee) return;
    mPlace = true;
    TVec3f pos, rot;
    if (MR::findNamePos("\203}\203C\203X\203^\201[\210\312\222u[\225\317\211\273\214\343]", &pos, &rot)) {
        mPosition.set(pos);
        setInitPose();
        std::fprintf(stderr, "[v1-meister] place apres le changement : %.0f,%.0f,%.0f\n", pos.x, pos.y, pos.z);
    }
}

void Meister::exeWait() {
    if (mMsgCtrl != nullptr) MR::tryTalkNearPlayerAndStartTalkAction(this);
}

NameObj* createV1Meister(const char* pName) { return new Meister(pName); }
