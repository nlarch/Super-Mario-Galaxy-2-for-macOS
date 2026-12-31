#include "Game/Util/SoundUtil.hpp"
class LiveActor;
bool AudG2ActionSound(const LiveActor*, const char*);
// Objet de la démo d'ouverture (page 1 du livre, PeachCastle2DZone), d'après OpeningDemoObj du DOL
// (0x80141000..0x80141990 ; claude-transfo/rea/p1-x1.c, rea/p4/x3.c, rea/p4/lecture.md).
// - init (0x80141060) : étoile filante « 流れ星 » (PeachShootingStar) placée à matrice de zone × (-2500, -6250, 0),
//   rotation (-90, 0, 0), morte ; ciel « プロローグの空オブジェ » (PeachPrologueSky) au même endroit, visible ; mises en page
//   « プロローグテキスト » (PrologueText) et « ピーチの手紙 » (PeachLetterMini), acteurs simples de démo, cachées ; tuyau « 土管 »
//   (EarthenPipe) à la position de l'objet, brk à l'image 0, mort ; tous inscrits à la démo du placement ; nerf N0 ;
//   apparition liée à l'interrupteur SW_APPEAR (1010, posé par la SwitchArea de la galaxie racine sous le départ de Mario).
// - nerfs (vtables 0x80680740 - 0x10·i ; exécutions lues dans les branches des octets du DOL) :
//   N0 0x801412D0 attente de la démo ; N1 0x80141470 « Prologue01 » ; N2, N4, N7 0x80141340 attente du bouton A ;
//   N3 0x80141500 « Prologue02 » ; N5 0x801415A0 « End » et musique ; N6 0x80141630 lettre « Appear » ;
//   N8 0x801416F0 lettre « End », page tournée ; N9 0x80141AA0 rien.
// - étoiles filantes (0x801417E0) : toutes les 90 images, table 0x80647D7C {1,0,-1,1,2,-1,0,-1,-1} -> action
//   « PeachShootingStarA/B/C » ; tuée à la fin de l'action.
// Non porté (tracé) : son « ShootingStar » de l'étoile (startActionSound), sons « SyTalkOk » et « Appear » des mises en page
// (son de mise en page G2 absent du port), volume des effets AudSystem::setSeVolumeSetLevel(3, 30) en N6.
// Supposés : initialisation par défaut (0x8000CE80, 0x8004AE30, 0x80031A10 non lus : initDefaultPos, scène des objets,
// clipping invalidé) ; sens des entrées de table virtuelle +0x2C/+0x30/+0x34/+0x38 (apparition, apparition, mort, mort).
#include <cstdio>
#include "Game/Demo/DemoFunction.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Screen/SimpleLayout.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/GamePadUtil.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ModelUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

void v1StoryBookDemoPrepare();
void v1LivreBoutonSeul();
void v1LivreFinBouton();
void v1LivreTournerPageDemo();
void v1LivreAppearRelance();
void v1LivreAppearFin();
void v1LivreAppearDebut();

namespace {
    const char cNom[] = "\203\111\201\133\203\166\203\152\203\223\203\117\203\146\203\202\203\111\203\165\203\127\203\106";  // オープニングデモオブジェ
    const char cEtoile[] = "\227\254\202\352\220\257";                                                                  // 流れ星
    const char cCiel[] = "\203\166\203\215\203\215\201\133\203\117\202\314\213\363\203\111\203\165\203\127\203\106";    // プロローグの空オブジェ
    const char cTexte[] = "\203\166\203\215\203\215\201\133\203\117\203\145\203\114\203\130\203\147";                  // プロローグテキスト
    const char cLettre[] = "\203\163\201\133\203\140\202\314\216\350\216\206";                                        // ピーチの手紙
    const char cTuyau[] = "\223\171\212\307";                                                                          // 土管
    const s32 cAttenteBouton = 20;   // r13-0x7BC8
    const s32 cDebutEtoiles = 60;    // r13-0x7BC4
    const s32 cPeriodeEtoiles = 90;  // r13-0x7BC0
    const s32 cTableEtoiles[9] = {1, 0, -1, 1, 2, -1, 0, -1, -1};  // 0x80647D7C
}

class V1OpeningDemoObj : public LiveActor {
public:
    V1OpeningDemoObj() : LiveActor(cNom), mEtoile(nullptr), mCiel(nullptr), mTexte(nullptr), mLettre(nullptr), mTuyau(nullptr) {}
    virtual void init(const JMapInfoIter& rIter);
    virtual void kill();
    void etoiles(s32 step);
    void exeWaitDemo();
    void exeText1();
    void exeWaitA();
    void exeText2();
    void exeText3();
    void exeLetter();
    void exeLetterEnd();
    void exeDone() {}

    ModelObj* mEtoile;
    ModelObj* mCiel;
    SimpleLayout* mTexte;
    SimpleLayout* mLettre;
    ModelObj* mTuyau;
};

namespace NrvV1OpeningDemoObj {
    NEW_NERVE(N0, V1OpeningDemoObj, WaitDemo);
    NEW_NERVE(N1, V1OpeningDemoObj, Text1);
    NEW_NERVE(N2, V1OpeningDemoObj, WaitA);
    NEW_NERVE(N3, V1OpeningDemoObj, Text2);
    NEW_NERVE(N4, V1OpeningDemoObj, WaitA);
    NEW_NERVE(N5, V1OpeningDemoObj, Text3);
    NEW_NERVE(N6, V1OpeningDemoObj, Letter);
    NEW_NERVE(N7, V1OpeningDemoObj, WaitA);
    NEW_NERVE(N8, V1OpeningDemoObj, LetterEnd);
    NEW_NERVE(N9, V1OpeningDemoObj, Done);
};
using namespace NrvV1OpeningDemoObj;

void V1OpeningDemoObj::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    MR::connectToSceneMapObjMovement(this);
    MR::invalidateClipping(this);
    MR::tryRegisterDemoCast(this, rIter);
    v1StoryBookDemoPrepare();  // livre (objet de scène 0x89 au G2 ; StoryBookDemo.src.cpp)

    mEtoile = MR::createModelObjMapObj(cEtoile, "PeachShootingStar", nullptr);
    const TPos3f* zone = MR::getZonePlacementMtx(rIter);
    const TVec3f decalage(-2500.0f, -6250.0f, 0.0f);
    TVec3f pos;
    zone->mult(decalage, pos);
    mEtoile->mPosition.set(pos);
    mEtoile->mRotation.set(-90.0f, 0.0f, 0.0f);
    MR::tryRegisterDemoCast(mEtoile, rIter);
    mEtoile->makeActorDead();

    mCiel = MR::createModelObjMapObj(cCiel, "PeachPrologueSky", nullptr);
    mCiel->mPosition.set(mEtoile->mPosition);
    mCiel->mRotation.set(mEtoile->mRotation);
    MR::tryRegisterDemoCast(mCiel, rIter);
    MR::tryStartAllAnim(mCiel, "PeachPrologueSky");  // page-livre : G2 initActor 0x8000CDAC (btk du ciel)
    mCiel->appear();

    mTexte = new SimpleLayout(cTexte, "PrologueText", 1, -1);
    mTexte->initWithoutIter();
    DemoFunction::registerDemoSimpleCastAllFunction(mTexte);
    mTexte->kill();
    mLettre = new SimpleLayout(cLettre, "PeachLetterMini", 1, -1);
    mLettre->initWithoutIter();
    DemoFunction::registerDemoSimpleCastAllFunction(mLettre);
    mLettre->kill();

    mTuyau = MR::createModelObjMapObj(cTuyau, "EarthenPipe", nullptr);
    MR::tryStartAllAnim(mTuyau, "EarthenPipe");  // tuyau.patch.py : G2 initActor 0x8000CDAC
    MR::setBrkFrameAndStop(mTuyau, 0.0f);
    mTuyau->mPosition.set(mPosition);
    mTuyau->mRotation.set(mRotation);
    MR::tryRegisterDemoCast(mTuyau, rIter);
    mTuyau->makeActorDead();

    initNerve(&N0::sInstance);
    // useStageSwitchSyncAppear (0x8001AA10) : apparition liée à SW_APPEAR, sinon apparition directe.
    if (MR::useStageSwitchReadAppear(this, rIter)) MR::syncStageSwitchAppear(this);
    else makeActorAppeared();
    std::fprintf(stderr, "[v1-ouverture] OpeningDemoObj cree en %.0f,%.0f,%.0f ; etoile en %.0f,%.0f,%.0f ; apparition %s\n",
                 mPosition.x, mPosition.y, mPosition.z, pos.x, pos.y, pos.z, MR::isDead(this) ? "sur interrupteur" : "directe");
}

void V1OpeningDemoObj::kill() {
    mCiel->kill();
    mTexte->kill();
    mLettre->kill();
    mTuyau->kill();
    LiveActor::kill();
}

// 0x801417E0.
void V1OpeningDemoObj::etoiles(s32 step) {
    if (MR::isDead(mEtoile) && step % cPeriodeEtoiles == 0) {
        mEtoile->makeActorAppeared();
        const s32 index = cTableEtoiles[(step / cPeriodeEtoiles) % 9];
        if (index != -1) {
            char action[] = "PeachShootingStarA";
            action[sizeof(action) - 2] += char(index);
            MR::startAction(mEtoile, action);
            const bool son = AudG2ActionSound(mEtoile, "ShootingStar");
            std::fprintf(stderr, "[audio-prologue] etoile filante %s : ShootingStar %s\n", action, son ? "joue" : "sans ligne");
        }
    }
    if (!MR::isDead(mEtoile) && MR::isActionEnd(mEtoile)) mEtoile->kill();
}

// N0 (0x801412D0).
void V1OpeningDemoObj::exeWaitDemo() {
    if (MR::isFirstStep(this)) v1LivreAppearDebut();
    if (DemoFunction::tryStartDemoRegisteredMarioPuppetable(this, nullptr)) {
        MR::endStartPosCamera();
        MR::setPlayerPos(mPosition);
        std::fprintf(stderr, "[v1-ouverture] demo demarree, Mario en %.0f,%.0f,%.0f\n", mPosition.x, mPosition.y, mPosition.z);
        setNerve(&N1::sInstance);
    }
}

// N1 (0x80141470).
void V1OpeningDemoObj::exeText1() {
    if (MR::isFirstStep(this)) {
        DemoFunction::pauseTimeKeepDemo(this);
        mTexte->appear();
        MR::startAnim(mTexte, "Prologue01", 0);
    }
    if (MR::isAnimStopped(mTexte, 0)) setNerve(&N2::sInstance);
}

// N2, N4, N7 (0x80141340).
void V1OpeningDemoObj::exeWaitA() {
    if (MR::isFirstStep(this)) {
        if (isNerve(&N7::sInstance)) MR::startAnim(mLettre, "Wait", 0);
        v1LivreBoutonSeul();
    }
    if (isNerve(&N4::sInstance)) etoiles(getNerveStep());
    if (!MR::isLessStep(this, cAttenteBouton) && MR::testCorePadTriggerA(0)) {
        MR::startSystemSE("SE_SY_TALK_OK", -1, -1);
        std::fprintf(stderr, "[audio-prologue] bouton A : SE_SY_TALK_OK\n");
        v1LivreFinBouton();
        if (isNerve(&N2::sInstance)) setNerve(&N3::sInstance);
        else if (isNerve(&N4::sInstance)) setNerve(&N5::sInstance);
        else if (isNerve(&N7::sInstance)) setNerve(&N8::sInstance);
    }
}

// N3 (0x80141500).
void V1OpeningDemoObj::exeText2() {
    if (MR::isFirstStep(this)) {
        MR::startAnim(mTexte, "Prologue02", 0);
        v1LivreAppearRelance();
    }
    if (MR::isGreaterEqualStep(this, cDebutEtoiles)) etoiles(getNerveStep() - cDebutEtoiles);
    if (MR::isAnimStopped(mTexte, 0)) {
        v1LivreAppearFin();
        setNerve(&N4::sInstance);
    }
}

// N5 (0x801415A0).
void V1OpeningDemoObj::exeText3() {
    if (MR::isFirstStep(this)) MR::startAnim(mTexte, "End", 0);
    if (MR::isStep(this, 40)) MR::startStageBGM("STM_SMG2_EV_PROLOGUE_02", false);
    if (MR::isAnimStopped(mTexte, 0)) {
        DemoFunction::resumeTimeKeepDemo(this);
        setNerve(&N6::sInstance);
    }
}

// N6 (0x80141630).
void V1OpeningDemoObj::exeLetter() {
    if (MR::isFirstStep(this)) {
        DemoFunction::pauseTimeKeepDemo(this);
        mLettre->appear();
        MR::startAnim(mLettre, "Appear", 0);
    }
    if (MR::isStep(this, 100)) {
        MR::startSystemSE("SE_SV_PEACH_OPENING_LETTER", -1, -1);
        MR::startSystemSE("SE_SY_LETTER_APPEAR", -1, -1);
        std::fprintf(stderr, "[audio-prologue] lettre : SE_SV_PEACH_OPENING_LETTER, SE_SY_LETTER_APPEAR\n");
    }
    if (MR::isAnimStopped(mLettre, 0)) setNerve(&N7::sInstance);
}

// N8 (0x801416F0).
void V1OpeningDemoObj::exeLetterEnd() {
    if (MR::isFirstStep(this)) MR::startAnim(mLettre, "End", 0);
    if (MR::isAnimStopped(mLettre, 0)) {
        DemoFunction::resumeTimeKeepDemo(this);
        v1LivreTournerPageDemo();
        std::fprintf(stderr, "[v1-ouverture] lettre fermee, demo reprise, page tournee\n");
        setNerve(&N9::sInstance);
    }
}

NameObj* createV1OpeningDemoObj(const char*) { return new V1OpeningDemoObj(); }
