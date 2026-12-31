// Objet de la démo « ピーチ誘拐 » (village, PeachCastleTown3DZone), d'après MeetKoopaDemoObj du DOL
// (0x8013EF70..0x8013F6B0 ; claude-transfo/rea/p4/x7.c, lecture.md). Lot P4.
// - init (0x8013EFD0) : inscrit à sa démo, nerf de démo N4 enregistré (action de démo 4, partie « マリオとクッパ対峙 ») ;
//   Bowser « デモ用クッパ » (DemoKoopa), sa main « デモ用クッパの手 » (DemoKoopaArm), Peach « デモ用ピーチ » (Peach, PeachAnim),
//   bébé Tico « デモ用ベビチコ » (TicoBaby, TicoBabyAnim) : créés morts, inscrits à la démo (initTalkAnimDemoCast) ;
//   dialogue « StoryBook_MeetKoopa_PeachHelp » sur Peach, décalé de (0, 200, 0), suivant la matrice +0xA8 ; 5 cristaux qui
//   tombent, enfants du placement (GeneratorID 54) : v1VillageCreerChute de prologue-village (claude-village) ;
//   interrupteurs : apparition (SW_APPEAR 44), lecture A (30), écriture B (1020) ; mort.
// - nerfs (sinit 0x8013FB40, vtables lues dans les octets) : N0 0x8013F230 attente : toutes les 30 images, vibration et
//   secousse de caméra selon la table 0x80647D20 ; interrupteur A -> N1. N1 0x8013F2E0 : Bowser visible, action
//   « CastleAssault » ; toutes les 30 images, un cristal mort au hasard (1/20) tombe ; images de bck 400 ou 1400 -> N2.
//   N2 0x8013F400 : de 90 à 240 pas, un cristal toutes les 30 images ; pas 240 -> N3. N3 0x8013FC40 : pas 120 -> N1.
//   N4 0x8013F4C0 (démo) : Bowser, main, Peach, Tico visibles, cristaux morts, tous posés au point « ピーチ誘拐デモ基準点 » ;
//   pendant la partie « ピーチ発見 », hors page qui tourne (0x80147640), matrice +0xA8 = articulation « All_Root » de Peach.
// - kill (0x8013F630) : Bowser, main, Peach, Tico tués.
// Supposés : createDemoObj / createDemoObjWithAnimArc (0x80035880, 0x80035900, non lus) remplacés par un acteur simple
// (modèle et animations de l'archive, scène des PNJ) ; 0x800209B0 (inscription de Bowser) remplacé par initTalkAnimDemoCast
// comme les trois autres ; vibrations de manette non portées (tracées).
#include <cstdio>
#include "Game/Demo/DemoFunction.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/TalkUtil.hpp"
#include "JSystem/JGeometry/TMatrix.hpp"

LiveActor* v1VillageCreerChute(const JMapInfoIter& rParent, int index);  // claude-village/V1Village.src.cpp
bool v1LivreOccupe();                                                       // StoryBookDemo-p4 (0x80147640)

namespace {
    const char cNom[] = "\203\163\201\133\203\140\227\125\211\373\203\146\203\202\203\111\203\165\203\127\203\106";  // ピーチ誘拐デモオブジェ
    const char cDemo[] = "\203\163\201\133\203\140\227\125\211\373";                                                // ピーチ誘拐
    const char cBase[] = "\203\163\201\133\203\140\227\125\211\373\203\146\203\202\212\356\217\200\223\137";        // ピーチ誘拐デモ基準点
    const char cDecouverte[] = "\203\163\201\133\203\140\224\255\214\251";                                          // ピーチ発見
    const s32 cSecousses[16] = {-1, -1, 0, -1, -1, -1, 0, 0, -1, -1, -1, -1, 1, -1, -1, -1};                         // 0x80647D20
}

// Acteur de démo simple (à la place de MR::createDemoObj / createDemoObjWithAnimArc du G2, non lus).
class V1DemoModel : public LiveActor {
public:
    V1DemoModel(const char* pName, const char* pModel, const char* pAnim) : LiveActor(pName), mModel(pModel), mAnim(pAnim) {}
    virtual void init(const JMapInfoIter&) {
        initModelManagerWithAnm(mModel, mAnim, false);
        MR::connectToSceneNpc(this);
        initEffectKeeper(0, nullptr, false);
        initSound(4, false);
        MR::invalidateClipping(this);
        makeActorDead();
    }
    const char* mModel;
    const char* mAnim;
};

class V1MeetKoopaDemoObj : public LiveActor {
public:
    V1MeetKoopaDemoObj() : LiveActor(cNom), mKoopa(nullptr), mArm(nullptr), mPeach(nullptr), mTico(nullptr), mTalk(nullptr) {
        for (int i = 0; i < 5; ++i) mChutes[i] = nullptr;
        mPeachMtx.identity();
    }
    virtual void init(const JMapInfoIter& rIter);
    virtual void kill();
    void exeWait();
    void exeAssault();
    void exeAssaultFalls();
    void exeAssaultPause();
    void exeDemo();

    LiveActor* creerModele(const char* pName, const char* pModel, const char* pAnim, const JMapInfoIter& rIter);
    void faireTomber(bool hasard);

    LiveActor* mKoopa;
    LiveActor* mArm;
    LiveActor* mPeach;
    LiveActor* mTico;
    LiveActor* mChutes[5];
    TalkMessageCtrl* mTalk;
    TPos3f mPeachMtx;
};

namespace NrvV1MeetKoopaDemoObj {
    NEW_NERVE(N0, V1MeetKoopaDemoObj, Wait);
    NEW_NERVE(N1, V1MeetKoopaDemoObj, Assault);
    NEW_NERVE(N2, V1MeetKoopaDemoObj, AssaultFalls);
    NEW_NERVE(N3, V1MeetKoopaDemoObj, AssaultPause);
    NEW_NERVE(N4, V1MeetKoopaDemoObj, Demo);
};
using namespace NrvV1MeetKoopaDemoObj;

LiveActor* V1MeetKoopaDemoObj::creerModele(const char* pName, const char* pModel, const char* pAnim, const JMapInfoIter& rIter) {
    V1DemoModel* m = new V1DemoModel(pName, pModel, pAnim);
    m->initWithoutIter();
    m->mPosition.set(mPosition);
    MR::initTalkAnimDemoCast(m, rIter, cDemo, "DemoMeetKoopa");
    return m;
}

void V1MeetKoopaDemoObj::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    MR::connectToSceneMapObjMovement(this);
    MR::invalidateClipping(this);
    if (MR::tryRegisterDemoCast(this, rIter)) DemoFunction::registerDemoActionNerveFunction(this, &N4::sInstance, nullptr);
    {   // 0x800209B0 : Bowser inscrit avec animation et camera de demo (DemoMeetKoopa.bck et .canm)
        V1DemoModel* k = new V1DemoModel("\203\146\203\202\227\160\203\116\203\142\203\160", "DemoKoopa", nullptr);
        k->initWithoutIter();
        k->mPosition.set(mPosition);
        MR::registerDemoCast(k, cDemo, rIter);
        const bool cam = DemoFunction::tryCreateDemoTalkAnimCtrlForSceneDirect(k, cDemo, rIter, "DemoMeetKoopa", nullptr, 0, 0);
        std::fprintf(stderr, "[v1-koopa] Bowser inscrit a la demo avec sa camera (DemoMeetKoopa.canm) : %s\n", cam ? "oui" : "non");
        mKoopa = k;
    }                      // デモ用クッパ
    mArm = creerModele("\203\146\203\202\227\160\203\116\203\142\203\160\202\314\216\350", "DemoKoopaArm", nullptr, rIter);     // デモ用クッパの手
    mPeach = creerModele("\203\146\203\202\227\160\203\163\201\133\203\140", "Peach", "PeachAnim", rIter);                     // デモ用ピーチ
    mTico = creerModele("\203\146\203\202\227\160\203\170\203\162\203\140\203\122", "TicoBaby", "TicoBabyAnim", rIter);        // デモ用ベビチコ
    const TVec3f decalage(0.0f, 200.0f, 0.0f);
    mTalk = MR::createTalkCtrlDirect(mPeach, rIter, "StoryBook_MeetKoopa_PeachHelp", decalage, mPeachMtx.toMtxPtr());
    initNerve(&N0::sInstance);
    for (int i = 0; i < 5; ++i) mChutes[i] = v1VillageCreerChute(rIter, i);
    if (MR::useStageSwitchReadAppear(this, rIter)) MR::syncStageSwitchAppear(this);
    MR::useStageSwitchReadA(this, rIter);
    MR::useStageSwitchWriteB(this, rIter);
    makeActorDead();
    std::fprintf(stderr, "[v1-koopa] MeetKoopaDemoObj cree en %.0f,%.0f,%.0f ; dialogue de Peach %s ; 5 cristaux\n",
                 mPosition.x, mPosition.y, mPosition.z, mTalk ? "cree" : "absent");
}

void V1MeetKoopaDemoObj::kill() {
    mKoopa->kill();
    mArm->kill();
    mPeach->kill();
    mTico->kill();
    LiveActor::kill();
}

// 0x8013F2E0 / 0x8013F400 : un cristal mort tombe ; au hasard (1/20) pendant l'assaut, sinon le premier libre.
void V1MeetKoopaDemoObj::faireTomber(bool hasard) {
    for (int i = 0; i < 5; ++i) {
        if (mChutes[i] == nullptr || !MR::isDead(mChutes[i])) continue;
        if (hasard && MR::getRandom(s32(0), s32(20)) != 0) continue;
        mChutes[i]->appear();
        std::fprintf(stderr, "[v1-koopa] cristal %d tombe\n", i);
        break;
    }
}

// N0 (0x8013F230).
void V1MeetKoopaDemoObj::exeWait() {
    if (MR::isIntervalStep(this, 30)) {
        const s32 s = cSecousses[(getNerveStep() / 30) & 15];
        if (s == 0) { MR::shakeCameraNormalWeak(); std::fprintf(stderr, "[v1-koopa] secousse faible (vibration non portee)\n"); }
        else if (s == 1) { MR::shakeCameraNormal(); std::fprintf(stderr, "[v1-koopa] secousse (vibration non portee)\n"); }
    }
    if (MR::isOnSwitchA(this)) setNerve(&N1::sInstance);
}

// N1 (0x8013F2E0).
void V1MeetKoopaDemoObj::exeAssault() {
    if (MR::isFirstStep(this)) {
        if (MR::isDead(mKoopa)) mKoopa->makeActorAppeared();
        // tryStartActionNotPlaying (0x80008C10) absent du port ; appelé au premier pas seulement : startAction (supposé équivalent).
        MR::startAction(mKoopa, "CastleAssault");
        std::fprintf(stderr, "[v1-koopa] assaut du chateau\n");
    }
    if (MR::isIntervalStep(this, 30)) faireTomber(true);
    if (MR::checkPassBckFrame(mKoopa, 400.0f) || MR::checkPassBckFrame(mKoopa, 1400.0f)) setNerve(&N2::sInstance);
}

// N2 (0x8013F400).
void V1MeetKoopaDemoObj::exeAssaultFalls() {
    if (MR::isLessStep(this, 90)) return;
    if (MR::isIntervalStep(this, 30)) faireTomber(false);
    if (MR::isStep(this, 240)) setNerve(&N3::sInstance);
}

// N3 (0x8013FC40).
void V1MeetKoopaDemoObj::exeAssaultPause() {
    if (MR::isStep(this, 120)) setNerve(&N1::sInstance);
}

// N4 (0x8013F4C0) : nerf de la démo.
void V1MeetKoopaDemoObj::exeDemo() {
    if (MR::isFirstStep(this)) {
        if (MR::isDead(mKoopa)) mKoopa->makeActorAppeared();
        mArm->makeActorAppeared();
        mPeach->makeActorAppeared();
        mTico->makeActorAppeared();
        for (int i = 0; i < 5; ++i) if (mChutes[i]) mChutes[i]->makeActorDead();
        MR::resetPosition(mKoopa, cBase);
        MR::resetPosition(mArm, cBase);
        MR::resetPosition(mPeach, cBase);
        MR::resetPosition(mTico, cBase);
        std::fprintf(stderr, "[v1-koopa] demo : Bowser, Peach et Tico au point de base\n");
    }
    if (DemoFunction::isDemoPartActiveFunction(cDecouverte) && !v1LivreOccupe()) {
        const MtxPtr m = MR::getJointMtx(mPeach, "All_Root");
        if (m != nullptr) mPeachMtx.setInline(m);
    }
}

NameObj* createV1MeetKoopaDemoObj(const char*) { return new V1MeetKoopaDemoObj(); }
