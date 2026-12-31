#include "Game/Util/SoundUtil.hpp"
#include <cstdlib>
// Livre du prologue (V1 étape 9, lot P2), d'après StoryBookDemo du DOL (claude-transfo/rea/p2-lecture.md, p2-x1.c, p2-mtx.s)
// et les tables de StoryBook.arc (InitActor, ActionFlagCtrl, PadAndCameraCtrl).
// Porté :
// - constructeur (0x80146190) : deux textures de capture à la taille de l'image (format 4, RGB565), adaptateur de dessin qui
//   appelle la capture (0x80147140) ;
// - init (0x80146320) : modèle StoryBook (InitActor : Model, Effect, Sound 4) ; pages factices DummyPageCurrent et
//   DummyPageNext (initDLMakerChangeTex, newDifferedDLBuffer) ; btk « Ratio » arrêté sur 0 en 16:9 (le port tourne en 16:9) ;
//   action « StartPage » ;
// - calcAndSetBaseMtx (0x80146FF0, désassemblé) : caméra + 174.6 × axe Z + 0.05 × axe Y, haut = axe Y, devant = -axe Z ;
// - tournage de page par StoryBookAreaWarp, nerfs N0 (attente, partie zone de passage), N2 à N7 (0x80147E40, 0x80146800,
//   0x801468A0, 0x80146940, 0x801469D0, 0x80146A60) : capture (+0xA4) dans la texture courante puis suivante, collées sur
//   les pages factices ; Mario posé au point « 絵本移動ポイント%03d » (argument 0) ; argument 1 = 0 : animation « GoThrough ».
// - lot P4 : page tournée par une démo, nerfs N14 à N16 (0x80146D80, 0x80146ED0, 0x80146F50) et fonctions publiques
//   appelées par OpeningDemoObj (0x801477D0, 0x80147800, 0x80147830, 0x801478C0, 0x80147930, 0x80147990).
// Non porté : la démo « 絵本瞬間移動デモ » (N2 la démarre, et N6/N7 la terminent ; démo sans feuille),
// les arrêts de démo, de sons et de Tico de N3 et N14 (directeur de démo), N8 à N13 et N17, l'ombre (StaffRollGalaxy).
// Le texte de zone (N0 partie texte, N1) reste dans le surveillant de StoryBookText.src.cpp (validé en jeu, P1).
// Cadre (10 novembre, claude-village/cadre) : le G2 dessine le livre (exécuteur « StoryBook », file 0x26) à part, dans la
// fonction 0x804524C0 : si l'objet de scène 0x89 existe, loadViewMtx (0x8001CCD0), fovy sauvé (0x8001CE30), setFovy(15.0,
// r2+0x2590) (0x8001CF00), loadProjectionMtx (0x8001CC90), file 0x26 opaque puis translucide, fovy rendu. Le port le dessinait
// dans les MapObj avec le fovy du monde : cadre réduit au centre. Ici : file 0x28 du port (allouée, jamais dessinée), dessinée
// par l'adaptateur de capture après la capture, à fovy 15. Le numéro 0x26 du port est une autre file (SMG1, dessinée en 2D).
// Bandes de cinéma (10 novembre, version 2) : au démarrage d'une démo (0x8013A960), le G2 n'ouvre les bandes que si la démo les
// demande et si l'objet de scène 0x89 (ce livre) n'existe pas. v1LivreExiste() sert au même test dans DemoStartRequestUtil
// (bandes.patch.py) ; le livre n'est pas un objet de scène dans le port : il est tenu pour présent dans l'étape où il a été créé.
// Supposés : ordre de la
// capture (G2 : catégorie 0x33 « 絵本用キャプチャ » ; port : createDrawAdaptor SMG1, sans catégorie) ; création à la mise en
// place au lieu de l'objet de scène 0x89.
#include <cstdio>
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/NameObj/NameObjAdaptor.hpp"
#include "Game/Scene/SceneFunction.hpp"
#include "Game/Util/AreaObjUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include <cstdlib>
#include "Game/Demo/DemoDirector.hpp"
#include "Game/Demo/DemoExecutor.hpp"
#include "Game/Demo/DemoFunction.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/GamePadUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/Functor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "JSystem/JGeometry/TMatrix.hpp"
#include "JSystem/JUtility/JUTTexture.hpp"

namespace {
    // « 絵本移動ポイント » en Shift-JIS (r13-0x7BA4 -> 0x806810A0).
    const char cWarpPoint[] = "\212\107\226\173\210\332\223\256\203\174\203\103\203\223\203\147";
    bool sWarpPlaced = false;
}

class V1StoryBookDemo : public LiveActor {
public:
    V1StoryBookDemo();
    virtual void init(const JMapInfoIter& rIter);
    virtual void calcAndSetBaseMtx();
    virtual bool receiveOtherMsg(u32 msg, HitSensor* pSender, HitSensor* pReceiver);
    void capture();
    void captureNow();
    void drawBook();
    void drawBook2D();
    void exeWait();
    void exeWarpStart();
    void exeTurnPage();
    void exeMove();
    void exeNextPage();
    void exeWaitEnd();
    void exeGoThrough();
    void exeDemoTurnPage();
    void exeDemoNextPage();
    void exeDemoEnd();
    void exeDemoButton();
    void exeDemoText();
    void exeDemoTextClose();
    void exeDemoWaitPause();
    bool isPauseDemo() const;
    s32 mTextIndex;
    bool mCastRegistered;
    void registerDemos();
    s32 mTextSteps;

    AreaObj* mWarp;
    JUTTexture* mCurrent;
    JUTTexture* mNext;
    bool mCaptureRequest;
};

namespace NrvV1StoryBookDemo {
    NEW_NERVE(V1StoryBookDemoNrvWait, V1StoryBookDemo, Wait);
    NEW_NERVE(V1StoryBookDemoNrvWarpStart, V1StoryBookDemo, WarpStart);
    NEW_NERVE(V1StoryBookDemoNrvTurnPage, V1StoryBookDemo, TurnPage);
    NEW_NERVE(V1StoryBookDemoNrvMove, V1StoryBookDemo, Move);
    NEW_NERVE(V1StoryBookDemoNrvNextPage, V1StoryBookDemo, NextPage);
    NEW_NERVE(V1StoryBookDemoNrvWaitEnd, V1StoryBookDemo, WaitEnd);
    NEW_NERVE(V1StoryBookDemoNrvGoThrough, V1StoryBookDemo, GoThrough);
    NEW_NERVE(V1StoryBookDemoNrvDemoTurnPage, V1StoryBookDemo, DemoTurnPage);
    NEW_NERVE(V1StoryBookDemoNrvDemoNextPage, V1StoryBookDemo, DemoNextPage);
    NEW_NERVE(V1StoryBookDemoNrvDemoEnd, V1StoryBookDemo, DemoEnd);
    NEW_NERVE(V1StoryBookDemoNrvN8, V1StoryBookDemo, DemoButton);
    NEW_NERVE(V1StoryBookDemoNrvN9, V1StoryBookDemo, DemoText);
    NEW_NERVE(V1StoryBookDemoNrvN10, V1StoryBookDemo, DemoTextClose);
    NEW_NERVE(V1StoryBookDemoNrvN11, V1StoryBookDemo, DemoText);
    NEW_NERVE(V1StoryBookDemoNrvN12, V1StoryBookDemo, DemoTextClose);
    NEW_NERVE(V1StoryBookDemoNrvN13, V1StoryBookDemo, DemoWaitPause);
};

V1StoryBookDemo::V1StoryBookDemo()
    : LiveActor("\227\126\202\327\202\351\212\107\226\173"),  // « 遊べる絵本 »
      mWarp(nullptr), mCurrent(nullptr), mNext(nullptr), mCaptureRequest(false), mTextIndex(-1), mTextSteps(-1), mCastRegistered(false) {
    const int w = MR::getFrameBufferWidth();
    const int h = MR::getFrameBufferHeight();
    mCurrent = new JUTTexture(w, h, GX_TF_RGB565);
    mNext = new JUTTexture(w, h, GX_TF_RGB565);
    // « 絵本用キャプチャ » : appelle la capture pendant le dessin.
    // createDrawAdaptor SMG1 ne relie pas l'adaptateur (le G2 le fait avec la catégorie 0x33) : relié ici à DrawType_0x33,
    // dessinée après tout le monde 3D et avant les effets d'image (GameScene::draw3D). Vu sur p2o : sans cela, aucune capture.
    MR::connectToScene(MR::createDrawAdaptor("\212\107\226\173\227\160\203\114\203\203\203\166\203\140\203\203",
                                             MR::Functor(this, &V1StoryBookDemo::capture)),
                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_0x33);
    // G2 0x804524C0 : livre dessine apres executeDrawList2DNormal (claude-bandegrise).
    MR::connectToScene(MR::createDrawAdaptor("StoryBookDraw2D", MR::Functor(this, &V1StoryBookDemo::drawBook2D)),
                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_CameraCover);
}

void V1StoryBookDemo::init(const JMapInfoIter& rIter) {
    initModelManagerWithAnm("StoryBook", nullptr, false);
    MR::initDLMakerChangeTex(this, "DummyPageCurrent");
    MR::initDLMakerChangeTex(this, "DummyPageNext");
    MR::newDifferedDLBuffer(this);
    // Exécuteur G2 « StoryBook » (mouvement 0x27, calcAnim 6, file 0x26) : ici file 0x28, dessinée par drawBook().
    MR::connectToScene(this, MR::MovementType_MapObj, MR::CalcAnimType_MapObj, MR::DrawBufferType_0x28, MR::DrawType_None);
    initEffectKeeper(0, nullptr, false);
    initSound(4, false);
    MR::invalidateClipping(this);
    MR::startBtkAndSetFrameAndStop(this, "Ratio", 0.0f);
    MR::startAction(this, "StartPage");
    initNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvWait));
    makeActorAppeared();
    std::fprintf(stderr, "[v1-livre] StoryBookDemo cree (modele StoryBook, StartPage, captures %dx%d)\n",
                 int(MR::getFrameBufferWidth()), int(MR::getFrameBufferHeight()));
}

void V1StoryBookDemo::calcAndSetBaseMtx() {
    TVec3f pos = MR::getCamPos();
    const TVec3f z = MR::getCamZdir();
    const TVec3f y = MR::getCamYdir();
    pos.x += z.x * 174.6f + y.x * 0.05f;
    pos.y += z.y * 174.6f + y.y * 0.05f;
    pos.z += z.z * 174.6f + y.z * 0.05f;
    const TVec3f front(-z.x, -z.y, -z.z);
    TPos3f mtx;
    MR::makeMtxUpFrontPos(&mtx, y, front, pos);
    MR::setBaseTRMtx(this, mtx);
}

// 0x80147140 : sur demande, capture dans la texture suivante pendant N5 (page qui arrive), dans la courante sinon.
void V1StoryBookDemo::capture() {
    if (mCaptureRequest) captureNow();
    if (std::getenv("PETARI_V1_LIVRE_EN_3D")) drawBook();
}

void V1StoryBookDemo::drawBook2D() {
    static bool sTrace2D = false;
    if (std::getenv("PETARI_V1_LIVRE_EN_3D")) return;
    drawBook();
    if (!sTrace2D) { sTrace2D = true; std::fprintf(stderr, "[v1-livre] cadre dessine en 2D apres les mises en page\n"); }
}

// 0x804524F8-0x80452534 : le livre dessiné avec un champ de 15 degrés, puis le champ de la caméra rendu.
void V1StoryBookDemo::drawBook() {
    static bool sTrace = false;
    MR::loadViewMtx();
    const f32 fovy = MR::getFovy();
    MR::setFovy(15.0f);
    MR::loadProjectionMtx();
    CategoryList::drawOpa(MR::DrawBufferType_0x28);
    CategoryList::drawXlu(MR::DrawBufferType_0x28);
    MR::setFovy(fovy);
    MR::loadProjectionMtx();
    if (!sTrace) {
        sTrace = true;
        std::fprintf(stderr, "[v1-livre] cadre dessine a part : fovy 15 (camera %.1f)\n", double(fovy));
    }
}

void V1StoryBookDemo::captureNow() {
    JUTTexture* target = isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvNextPage)) ||
                         isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoNextPage)) ? mNext : mCurrent;
    target->capture(0, 0, GX_TF_RGB565, false, 0);
    mCaptureRequest = false;
    std::fprintf(stderr, "[v1-livre] capture de la page %s\n", target == mNext ? "suivante" : "courante");
}

// N0 (0x801466F0), partie zone de passage.
// 0x80147220 (appelée par init) : le livre s'inscrit par nom comme acteur de neuf démos, avec un itérateur vide (0, -1).
// Ici au premier pas de l'attente, une fois les groupes de démo placés (supposé : l'objet de scène 0x89 du G2 est créé après
// la mise en place ; le livre du port est créé pendant).
// 0x801470F0 : au démarrage d'une démo (isMsgStartDemo, message 0x7F au G2 ; constante du port ici), compteur de textes à -1.
bool V1StoryBookDemo::receiveOtherMsg(u32 msg, HitSensor*, HitSensor*) {
    if (msg != ACTMES_START_DEMO) return false;
    mTextIndex = -1;
    std::fprintf(stderr, "[v1-livre] demarrage de demo : compteur de textes remis a -1\n");
    return true;
}

void V1StoryBookDemo::registerDemos() {
    static const char* const cDemos[] = {
        "\203\163\201\133\203\140\202\251\202\347\202\314\216\350\216\206",          // ピーチからの手紙
        "\203\170\203\162\203\140\203\122\217\157\211\357\202\242",                    // ベビチコ出会い
        "\203\163\201\133\203\140\227\125\211\373",                                          // ピーチ誘拐
        "\203\130\203\163\203\223\203\150\203\211\203\103\203\157\217\211\217\157", // スピンドライバ初出
        "\203\116\203\142\203\160\215\305\217\111\220\355\223\313\223\374",            // クッパ最終戦突入
        "\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117\202\120",  // ノーマルエンディング１
        "\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117\202\121",
        "\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117\202\122",
        "\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117\202\123",
    };
    const JMapInfoIter vide(nullptr, -1);
    int n = 0;
    for (const char* demo : cDemos) if (MR::tryRegisterDemoCast(this, demo, vide)) ++n;
    std::fprintf(stderr, "[v1-livre] livre inscrit a %d demos\n", n);
}

void V1StoryBookDemo::exeWait() {
    if (!mCastRegistered) { mCastRegistered = true; registerDemos(); }
    if (!sWarpPlaced) return;
    AreaObj* area = MR::getAreaObj("StoryBookAreaWarp", *MR::getPlayerPos());
    if (area == nullptr) return;
    mWarp = area;
    std::fprintf(stderr, "[v1-livre] zone de passage : point %d, traversee %s\n", int(MR::getAreaObjArg(mWarp, 0)),
                 MR::getAreaObjArg(mWarp, 1) == 0 ? "oui" : "non");
    setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvWarpStart));
}

// N2 (0x80147E40) : démarre la démo de passage ; sans lecteur de démos, on tourne la page tout de suite.
void V1StoryBookDemo::exeWarpStart() {
    setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvTurnPage));
}

// N3 (0x80146800) : action « TurnPage », capture de la page courante ; au pas 1, elle remplace DummyPageCurrent.
void V1StoryBookDemo::exeTurnPage() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "TurnPage");
        mCaptureRequest = true;
    }
    if (MR::isStep(this, 1)) {
        if (!std::getenv("PETARI_V1_LIVRE_SANS_CAPTURE")) MR::changeModelDataTexAll(this, "DummyPageCurrent", *mCurrent->mTIMG);
        setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvMove));
    }
}

// N4 (0x801468A0) : Mario au point de destination ; argument 1 = 0 : animation de traversée.
void V1StoryBookDemo::exeMove() {
    char name[64];
    std::snprintf(name, sizeof(name), "%s%03d", cWarpPoint, int(MR::getAreaObjArg(mWarp, 0)));
    if (std::getenv("PETARI_V1")) {
        MR::setPlayerPosAndWait(name);  // 0x801468A0 -> 0x8004FC50
        MR::startBckPlayer("Wait", nullptr);  // fin de 0x8004FC50
    } else {
        MR::setPlayerPos(name);
    }
    if (MR::getAreaObjArg(mWarp, 1) == 0) {
        MR::startBckPlayer("GoThrough", nullptr);
        MR::setBckRatePlayer(0.0f);
    }
    const TVec3f& p = *MR::getPlayerPos();
    std::fprintf(stderr, "[v1-livre] Mario au point %d : %.0f,%.0f,%.0f\n", int(MR::getAreaObjArg(mWarp, 0)), p.x, p.y, p.z);
    setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvNextPage));
}

// N5 (0x80146940) : caméra remise ; pas 4 : capture de la page suivante ; pas 5 : elle remplace DummyPageNext.
void V1StoryBookDemo::exeNextPage() {
    if (MR::isFirstStep(this)) MR::resetCameraMan();
    if (MR::isStep(this, 4)) mCaptureRequest = true;
    if (MR::isStep(this, 5)) {
        if (!std::getenv("PETARI_V1_LIVRE_SANS_CAPTURE")) MR::changeModelDataTexAll(this, "DummyPageNext", *mNext->mTIMG);
        setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvWaitEnd));
    }
}

// N6 (0x801469D0) : fin de l'action ; argument 1 ≠ 0 -> attente ; sinon traversée.
void V1StoryBookDemo::exeWaitEnd() {
    if (!MR::isActionEnd(this)) return;
    std::fprintf(stderr, "[v1-livre] page tournee\n");
    if (MR::getAreaObjArg(mWarp, 1) != 0) setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvWait));
    else setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvGoThrough));
}

// N7 (0x80146A60) : « GoThrough » jusqu'au bout.
void V1StoryBookDemo::exeGoThrough() {
    if (MR::isFirstStep(this)) MR::startBckPlayer("GoThrough", nullptr);
    if (MR::isBckStoppedPlayer()) setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvWait));
}

namespace {
    // Noms de démos en Shift-JIS (0x806811BC, 0x806811DC, 0x806811E8).
    const char cDemoTicoBaby[] = "\203\170\203\162\203\140\203\122\217\157\211\357\202\242";            // ベビチコ出会い
    const char cDemoMeetKoopa[] = "\203\163\201\133\203\140\227\125\211\373";                              // ピーチ誘拐
    const char cDemoSpinDriver[] = "\203\130\203\163\203\223\203\150\203\211\203\103\203\157\217\211\217\157"; // スピンドライバ初出
}

// N14 (0x80146D80) : page tournée par une démo. Action selon la démo : TurnPageChargeMore (StaffRollGalaxy),
// TurnPageCharge (ベビチコ出会い, test 0x80021120 supposé isDemoActive), TurnPageShort (ピーチ誘拐 avec 0x80138B90 supposé vrai,
// ou スピンドライバ初出), sinon TurnPage ; capture. Pas 1 : page courante collée -> N15.
// Non porté au premier pas : 0x80136530 (directeur de démo), requestMovementOnSoundAreas, 0x80051550, requestSupportTicoMovementOn.
// Trace de test PETARI_V1_TRACE_LIVRE : image du bck et articulation « Current » à chaque pas du tournage par démo.
static void v1TraceTournage(const LiveActor* pBook, const char* pNerve, int step) {
    static const bool sOn = std::getenv("PETARI_V1_TRACE_LIVRE") != nullptr;
    if (!sOn) return;
    MtxPtr m = MR::getJointMtx(pBook, "Current");
    std::fprintf(stderr, "[v1-livre-trace] %s pas %d bck %.1f/%.1f Current x=(%.2f,%.2f,%.2f) t=(%.1f,%.1f,%.1f)\n", pNerve, step,
                 double(MR::getBckFrame(pBook)), double(MR::getBckFrameMax(pBook)), double(m[0][0]), double(m[1][0]),
                 double(m[2][0]), double(m[0][3]), double(m[1][3]), double(m[2][3]));
}

void V1StoryBookDemo::exeDemoTurnPage() {
    v1TraceTournage(this, "N14", getNerveStep());
    if (MR::isFirstStep(this)) {
        const char* action = "TurnPage";
        if (MR::isEqualStageName("StaffRollGalaxy")) action = "TurnPageChargeMore";
        else if (MR::isDemoActive(cDemoTicoBaby)) action = "TurnPageCharge";
        else if (MR::isDemoActive(cDemoMeetKoopa) || MR::isDemoActive(cDemoSpinDriver)) action = "TurnPageShort";
        MR::startAction(this, action);
        mCaptureRequest = true;
        std::fprintf(stderr, "[v1-livre] page tournee par la demo : %s\n", action);
    }
    if (MR::isStep(this, 1)) {
        if (!std::getenv("PETARI_V1_LIVRE_SANS_CAPTURE")) MR::changeModelDataTexAll(this, "DummyPageCurrent", *mCurrent->mTIMG);
        setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoNextPage));
    }
}

// N15 (0x80146ED0) : pas 4 : capture (requestEffectStopSceneStartAndDelete et killCenterScreenBlur non portés) ;
// pas 5 : page suivante collée -> N16.
void V1StoryBookDemo::exeDemoNextPage() {
    v1TraceTournage(this, "N15", getNerveStep());
    if (MR::isStep(this, 4)) mCaptureRequest = true;
    if (MR::isStep(this, 5)) {
        if (!std::getenv("PETARI_V1_LIVRE_SANS_CAPTURE")) MR::changeModelDataTexAll(this, "DummyPageNext", *mNext->mTIMG);
        setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoEnd));
    }
}

// N16 (0x80146F50) : fin de l'action -> attente (0x80136520 et requestMovementOnAllEmitters non portés).
void V1StoryBookDemo::exeDemoEnd() {
    v1TraceTournage(this, "N16", getNerveStep());
    if (!MR::isActionEnd(this)) return;
    std::fprintf(stderr, "[v1-livre] page de demo tournee\n");
    setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvWait));
}

class V1StoryBookText;
V1StoryBookText* getV1StoryBookText();
void v1StoryBookTextButtonOnly(V1StoryBookText*);
void v1StoryBookTextTermButton(V1StoryBookText*);
void v1StoryBookTextKill(V1StoryBookText*);
void v1StoryBookTextOpenDemo(V1StoryBookText*, const char*, s32);   // 0x804A02B0
void v1StoryBookTextClose(V1StoryBookText*);                         // 0x804A0330
void v1StoryBookTextNextPage(V1StoryBookText*);                      // 0x804A0340
bool v1StoryBookTextTryWaitButton(V1StoryBookText*);                 // 0x804A0380
bool v1StoryBookTextHasNextPage(V1StoryBookText*);                   // 0x804A03F0
bool v1StoryBookTextIsWaitButton(V1StoryBookText*);                  // 0x804A0420
bool v1StoryBookTextIsButtonDead(V1StoryBookText*);                  // 0x804A04D0
bool v1StoryBookTextIsDead(V1StoryBookText*);

// Démo en pause (isPauseTimeKeepDemo(livre), 0x80139080) ; garde : aucune démo active avec le livre -> faux.
bool V1StoryBookDemo::isPauseDemo() const {
    return DemoFunction::findDemoExecutorActive(this) != nullptr && DemoFunction::isPauseTimeKeepDemo(const_cast< V1StoryBookDemo* >(this));
}

static const char* v1FeuilleCourante() {
    DemoDirector* director = DemoFunction::getDemoDirector();
    return director != nullptr && director->mExecutor != nullptr ? director->mExecutor->mSheetName : "";  // 0x80021070
}

// N8 (0x80146AE0) : démo en pause, bouton A seul ; A -> « SelectOK » -> N12.
void V1StoryBookDemo::exeDemoButton() {
    if (!isPauseDemo()) return;
    V1StoryBookText* text = getV1StoryBookText();
    if (v1StoryBookTextIsButtonDead(text)) v1StoryBookTextButtonOnly(text);
    if (!v1StoryBookTextIsWaitButton(text)) v1StoryBookTextTryWaitButton(text);
    else if (MR::testCorePadTriggerA(0)) {
        MR::startSystemSE("SE_SY_STORYBOOK_OK", -1, -1);
        std::fprintf(stderr, "[v1-livre] demo : A\n");
        std::fprintf(stderr, "[audio-prologue] livre A : SE_SY_STORYBOOK_OK\n");
        setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN12));
    }
}

// N9, N11 (0x80146B80) : texte « StoryBook_<feuille><NNN> » ; durée donnée (action 18) : fin de texte au pas voulu ;
// pages par A (« SelectNext ») ; démo en pause et bouton : A (« SelectOK ») -> N10 (N9) ou N12 (N11).
void V1StoryBookDemo::exeDemoText() {
    V1StoryBookText* text = getV1StoryBookText();
    const bool n9 = isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN9));
    if (MR::isFirstStep(this)) {
        v1StoryBookTextOpenDemo(text, v1FeuilleCourante(), mTextIndex);
        std::fprintf(stderr, "[v1-livre] texte de demo StoryBook_%s%03d (%s)\n", v1FeuilleCourante(), int(mTextIndex), n9 ? "N9" : "N11");
    }
    if (mTextSteps != -1 && MR::isStep(this, mTextSteps)) {
        mTextSteps = -1;
        if (n9) setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN10)); else setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN12));
        return;
    }
    if (v1StoryBookTextHasNextPage(text)) {
        if (v1StoryBookTextIsWaitButton(text)) {
            if (!MR::testCorePadTriggerA(0)) return;
            MR::startSystemSE("SE_SY_STORYBOOK_SELECT_YES", -1, -1);
            std::fprintf(stderr, "[v1-livre] demo : page suivante\n");
            std::fprintf(stderr, "[audio-prologue] livre page suivante : SE_SY_STORYBOOK_SELECT_YES\n");
            v1StoryBookTextNextPage(text);
            return;
        }
        v1StoryBookTextTryWaitButton(text);
    }
    if (isPauseDemo()) {
        if (!v1StoryBookTextIsWaitButton(text)) v1StoryBookTextTryWaitButton(text);
        else if (MR::testCorePadTriggerA(0)) {
            MR::startSystemSE("SE_SY_STORYBOOK_OK", -1, -1);
            std::fprintf(stderr, "[v1-livre] demo : texte valide\n");
            std::fprintf(stderr, "[audio-prologue] livre texte valide : SE_SY_STORYBOOK_OK\n");
            if (n9) setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN10)); else setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN12));
        }
    }
}

// N10, N12 (0x80146D00) : fermeture ; texte mort : N10 -> attente (N0), N12 -> page tournée (N14).
void V1StoryBookDemo::exeDemoTextClose() {
    V1StoryBookText* text = getV1StoryBookText();
    if (MR::isFirstStep(this)) v1StoryBookTextClose(text);
    if (!v1StoryBookTextIsDead(text)) return;
    if (isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN10))) setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvWait));
    else setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage));
}

// N13 (0x80147D50) : démo en pause -> N14.
void V1StoryBookDemo::exeDemoWaitPause() {
    if (isPauseDemo()) setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage));
}

static V1StoryBookDemo* sBook = nullptr;
static char sBookStage[64] = "";

// isExistSceneObj(0x89) du G2 : livre créé dans l'étape courante (sBook n'est pas remis à zéro quand la scène est détruite).
bool v1LivreExiste() {
    return sBook != nullptr && sBookStage[0] != '\0' && MR::isEqualStageName(sBookStage);
}

class V1StoryBookText;
V1StoryBookText* getV1StoryBookText();
void v1StoryBookTextButtonOnly(V1StoryBookText*);
void v1StoryBookTextTermButton(V1StoryBookText*);
void v1StoryBookTextKill(V1StoryBookText*);

// Fonctions publiques du livre (objet de scène 0x89), appelées par les démos.
void v1LivreBoutonSeul() { v1StoryBookTextButtonOnly(getV1StoryBookText()); }   // 0x801477D0
void v1LivreFinBouton() { v1StoryBookTextTermButton(getV1StoryBookText()); }    // 0x80147800
// 0x80147830 -> 0x801464B0, hors N17 : texte tué, N14.
// 0x80147780 : livre en N15 au pas 1 (page courante capturee, tournage engage) -> depart differe de la demo (0x80137650).
// Garde-fou : livre absent, ou ni en N14 ni en N15 (tournage deja fini ou jamais commence) -> depart.
bool v1LivreDepartPret() {
    if (sBook == nullptr) return true;
    const bool n14 = sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage));
    const bool n15 = sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoNextPage));
    if (n15 && MR::isGreaterEqualStep(sBook, 1)) return true;
    return !n14 && !n15;
}
LiveActor* v1LivreActeur() { return sBook; }
// 0x801475F0 : texte du livre vivant.
bool v1LivreTexteVivant() { V1StoryBookText* t = getV1StoryBookText(); return t != nullptr && !v1StoryBookTextIsDead(t); }
// Livre en train de fermer son texte ou de commencer le tournage (N12, N14) : la demo reste figee (0x80137860).
bool v1LivreFigeDemo() {
    if (sBook == nullptr) return false;
    return sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN12)) ||
           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage)) ||
           (sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoNextPage)) && !MR::isGreaterEqualStep(sBook, 1));
}
// Livre qui fermera son texte ou tournera la page pour la demo en cours : N8, N9, N11, N13 (attente de A, de la duree ou
// de la pause) ou occupe (N12, N14, N15, N16, 0x80147640).
bool v1LivreOccupe();
bool v1LivreAttendDemo() {
    if (sBook == nullptr) return false;
    return sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN8)) ||
           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN9)) ||
           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN11)) ||
           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN13)) || v1LivreOccupe();
}
// 0x80147390 (appele par executeStopCategoriesDemoCommon 0x80459240) : livre et texte du livre restent en mouvement.
void v1StoryBookTextMouvement(V1StoryBookText*);
void v1LivreMouvementDemo() {
    if (!v1LivreExiste() || std::getenv("PETARI_V1_LIVRE_FIGE_DEMO")) return;
    MR::requestMovementOn(sBook);
    if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);
    static bool sDit = false;
    if (!sDit) { sDit = true; std::fprintf(stderr, "[v1-page] arret de demo : livre et texte du livre gardes en mouvement (0x80147390)\n"); }
}
void v1LivreTournerPageDemo() {
    if (sBook == nullptr) return;
    v1StoryBookTextKill(getV1StoryBookText());
    sBook->setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage));
}
// 0x801478C0 : livre rendu visible s'il est mort, brk « Appear » relancé.
void v1LivreAppearRelance() {
    if (sBook == nullptr) return;
    if (MR::isDead(sBook)) sBook->makeActorAppeared();
    MR::startBrk(sBook, "Appear");
}
// 0x80147930 : relance, puis brk arrêté sur sa dernière image.
void v1LivreAppearFin() {
    v1LivreAppearRelance();
    if (sBook == nullptr) return;
    MR::setBrkFrameAndStop(sBook, MR::getBrkFrameMax(sBook));
}
// 0x80147990 : brk « Appear » posé sur l'image 0 (r2-0x53BC, lu 0.0 supposé) et arrêté.
void v1LivreAppearDebut() {
    if (sBook == nullptr) return;
    MR::startBrkAndSetFrameAndStop(sBook, "Appear", 0.0f);
}

// Création du livre à la mise en place (appelée par l'OpeningDemoObj partiel, présent au prologue).
void v1StoryBookDemoPrepare() {
    if (sBook != nullptr) return;
    sBook = new V1StoryBookDemo();
    sBook->initWithoutIter();
    std::snprintf(sBookStage, sizeof(sBookStage), "%s", MR::getCurrentStageName());
}

// Zone StoryBookAreaWarp : AreaObj ordinaire (table G2) ; argument 0 = point de destination, argument 1 = sans traversée.
NameObj* createV1StoryBookAreaWarp(const char* pName) {
    sWarpPlaced = true;
    return new AreaObj(-1, pName);
}

// Actions de démo 16 à 19 (0x801473E0 -> 0x80146480, 0x80147450, 0x80147420).
void v1LivreTexteDemo(bool suite) {
    if (sBook == nullptr) return;
    if (suite) { ++sBook->mTextIndex; sBook->setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN11)); }
    else sBook->setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN8));
}
void v1LivreTexteDemoDuree(long duree) {
    if (sBook == nullptr) return;
    sBook->mTextSteps = s32(duree);
    ++sBook->mTextIndex;
    sBook->setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN9));
}
void v1LivreAttentePause() {
    if (sBook != nullptr) sBook->setNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN13));
}

// 0x80147640 -> 0x80146540 : livre occupé (texte qui se ferme vers une page, page qui tourne) : nerfs N12, N14, N15, N16.
bool v1LivreOccupe() {
    if (sBook == nullptr) return false;
    return sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN12)) ||
           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoTurnPage)) ||
           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoNextPage)) ||
           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvDemoEnd));
}
