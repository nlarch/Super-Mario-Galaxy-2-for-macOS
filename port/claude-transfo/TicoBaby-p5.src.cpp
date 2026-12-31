// Version p5 (10 novembre 2026, mise en scène de la rencontre) : init passe par 0x800209B0 comme le G2 (voir init).
// Bébé Tico du prologue (zone PeachCastle2DTicoMeetsZone), d'après TicoBaby du DOL (0x803677E0..0x80367B10,
// claude-transfo/rea/p2-x3.c et p2-x4.c). En G2 c'est un LiveActor à part, pas un Tico : le port le créait comme Tico (SMG1),
// avec le seul modèle TicoBaby.arc ; ses animations sont dans TicoBabyAnim.arc, et l'effet synchronisé à une animation
// plantait (SyncBckEffectInfo sans lecteur, vu sur p2g).
// - init (0x80367820) : MR::initActor(this, iter, "TicoBaby", "TicoBabyAnim", 0, 0) ; inscription à la démo « ベビチコ出会い » ;
//   nerf Wait ; apparition ; action « LieDown ».
//   MR::initActor (initialiseur G2 piloté par les données de l'archive) n'existe pas dans le port : modèle et animations,
//   scène, effets et sons sont initialisés à la main (supposé équivalent, non comparé).
// - exeWait (0x803678C0) : premier pas : volume de la musique de scène à 0 en 150 images, « LieDown » ; son « Shining »
//   selon la distance du joueur (1000) ; démo « ベビチコ出会い » active -> Demo.
// - exeDemo (0x80367950) : musiques de la démo (BGM_SMG2_EV_PROLO_03, BGM_SMG2_JG_MEETCHIKO) sur des pas de parties de démo :
//   non porté (lot P4, démos).
// - kill (0x80367A00) : arrêt de la sous-musique (60), volume remis à 1 en 60 images, rotation du joueur permise, LiveActor::kill.
#include <cstdio>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Demo/DemoFunction.hpp"

namespace {
    // « ベビチコ出会い » en Shift-JIS, nom de la démo de rencontre (r13-0x73E0 -> 0x806BDFF8).
    const char cDemoMeetTicoBaby[] = "\203\170\203\162\203\140\203\122\217\157\211\357\202\242";
}

class V1TicoBaby : public LiveActor {
public:
    V1TicoBaby(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
    virtual void kill();
    void exeWait();
    void exeDemo();
};

namespace NrvV1TicoBaby {
    NEW_NERVE(V1TicoBabyNrvWait, V1TicoBaby, Wait);
    NEW_NERVE(V1TicoBabyNrvDemo, V1TicoBaby, Demo);
};

void V1TicoBaby::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("TicoBaby", "TicoBabyAnim", false);
    MR::connectToSceneNpc(this);
    initEffectKeeper(0, nullptr, false);
    initSound(4, false);
    const bool cast = MR::tryRegisterDemoCast(this, cDemoMeetTicoBaby, rIter);
    // 0x800209B0 (appelé par init avec « ベビチコ出会い » et « DemoMeetTicoBaby ») : inscription puis contrôleur d'animation
    // de démo (0x801391E0) : DemoMeetTicoBaby.bck/.bva sur le bébé Tico et DemoMeetTicoBaby.canm en caméra, au pas de la démo.
    bool anim = false;
    if (cast) anim = DemoFunction::tryCreateDemoTalkAnimCtrlForSceneDirect(this, cDemoMeetTicoBaby, rIter, "DemoMeetTicoBaby", nullptr, 0, 0);
    initNerve(GET_NERVE(V1TicoBaby, V1TicoBabyNrvWait));
    makeActorAppeared();
    MR::startAction(this, "LieDown");
    std::fprintf(stderr, "[v1-livre] TicoBaby cree (TicoBabyAnim), demo de rencontre %s, animation de demo DemoMeetTicoBaby %s\n", cast ? "inscrite" : "non inscrite", anim ? "oui" : "non");
}

void V1TicoBaby::exeWait() {
    if (MR::isFirstStep(this)) {
        MR::moveVolumeStageBGM(0.0f, 150);
        MR::startAction(this, "LieDown");
    }
    // startSoundInPlayerDistance (son « Shining » à moins de 1000) n'existe pas dans le port : non porté.
    if (MR::isDemoActive(cDemoMeetTicoBaby)) setNerve(GET_NERVE(V1TicoBaby, V1TicoBabyNrvDemo));
}

void V1TicoBaby::exeDemo() {
    // Musiques de la démo de rencontre : lot P4.
}

void V1TicoBaby::kill() {
    MR::stopSubBGM(60);
    MR::moveVolumeStageBGM(1.0f, 60);
    MR::setPlayerSwingPermission(true);
    LiveActor::kill();
}

NameObj* createV1TicoBaby(const char* pName) { return new V1TicoBaby(pName); }
