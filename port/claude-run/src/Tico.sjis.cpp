#include <cstdio>
#include <cstdlib>
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
// Port de Tico (Galaxy 2), d'après 0x803659C0-0x803677D0 et les nerfs de __sinit 0x803673C0.
// La disposition de la classe reste celle de G1 (NameObjFactory fait new Tico) : les champs G2
// 0x180, 0x19C-0x19E, 0x1A0 et 0x1A4 vivent dans TicoExtra, rangé à la place de mDemoGetPower.
// Absents de cette version : TicoBaby de démo (comportement 2), sons d'action G2 (noms G1 gardés),
// caméra de fin (0x1A4 jamais rempli par les fonctions lues).
#include "Game/NPC/Tico.hpp"
#include "Game/Demo/DemoFunction.hpp"
#include "Game/LiveActor/HitSensor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/NPC/TalkMessageFunc.hpp"
#include "Game/NPC/TalkNodeCtrl.hpp"
#include "Game/NameObj/NameObjArchiveListCollector.hpp"
#include "Game/Scene/GameSceneFunction.hpp"
#include "Game/Util.hpp"
#include "Game/Util/NativeActorObserve.hpp"
#include <cstdio>
#include <cstdlib>

namespace NrvTico {
    NEW_NERVE(TicoNrvNoReaction, Tico, NoReaction);
    NEW_NERVE(TicoNrvReaction, Tico, Reaction);
    NEW_NERVE(TicoNrvDelight, Tico, Delight);
    NEW_NERVE(TicoNrvReactionTalk, Tico, ReactionTalk);
    NEW_NERVE(TicoNrvAppearRail, Tico, AppearRail);
    NEW_NERVE(TicoNrvAppear, Tico, Appear);
    NEW_NERVE(TicoNrvTogglePlayerControl, Tico, TogglePlayerControl);
    NEW_NERVE(TicoNrvWait, Tico, Wait);
    NEW_NERVE(TicoNrvTalk, Tico, Talk);
    NEW_NERVE(TicoNrvMeta, Tico, Meta);
    NEW_NERVE(TicoNrvWaitSwitchABeforeRail, Tico, WaitSwitchABeforeRail);
    NEW_NERVE(TicoNrvMoveRail, Tico, MoveRail);
    NEW_NERVE(TicoNrvWaitAfterRail, Tico, WaitAfterRail);
    NEW_NERVE(TicoNrvWaitBeforeRail, Tico, WaitBeforeRail);
    NEW_NERVE(TicoNrvMoveRailForceTalk, Tico, MoveRailForceTalk);
    NEW_NERVE(TicoNrvFall, Tico, Fall);
    NEW_NERVE(TicoNrvFallRecover, Tico, FallRecover);
    NEW_NERVE(TicoNrvDemoDummy, Tico, DemoDummy);
    NEW_NERVE(TicoNrvDemoWait, Tico, DemoWait);
};  // namespace NrvTico

namespace {
    // 0x80729B80 : une couleur de plus qu'en G1.
    static Color8 hPointLight[] = {Color8(0xFF, 0xFF, 0, 0xFF),  Color8(0, 0x64, 0xFF, 0xFF),    Color8(0, 0xFF, 0x32, 0xFF), Color8(0xFF, 0, 0, 0xFF),
                                   Color8(0x78, 0, 0xFF, 0xFF), Color8(0xFF, 0x64, 0x64, 0xFF), Color8(0xFF, 0x80, 0, 0xFF)};

    struct TicoExtra {
        TalkMessageCtrl* mReactionTalk = nullptr;  // 0x180
        bool mStarPieceHit = false;                // 0x19C
        bool mEventDone = false;                   // 0x19D
        bool mKeepUpright = false;                 // 0x19E
        f32 mRailSpeed = 8.0f;                     // 0x1A0
        ActorCameraInfo* mCamera = nullptr;        // 0x1A4
        s32 mRestoreControl = 0;                   // Mac : 1 attend le dialogue, 2 dialogue ouvert
        s32 mRestoreWait = 0;
    };

    TicoExtra& extra(const Tico* pTico) {
        return *reinterpret_cast<TicoExtra*>(pTico->mDemoGetPower);
    }

    // Tant que le flux MSBF n'est pas interprété, aucune tête de flux n'existe : l'événement 7
    // (kill, nœud 4 de Tico000) n'arrive jamais. Le Tico à SW_DEAD se métamorphose à la fin du texte.
    bool isFlowMissing(const Tico* pTico) {
        return pTico->mMsgCtrl != nullptr && pTico->mMsgCtrl->mNodeCtrl->mCurrentNode == nullptr;
    }

    void talkOrTurn(Tico* pTico) {
        if (pTico->mMsgCtrl != nullptr) {
            MR::tryTalkNearPlayerAndStartTalkAction(pTico);
        } else {
            MR::tryStartTurnAction(pTico);
        }
    }

    // fn_800613B0 : avance le flux jusqu'au message de la MessageArea où se trouve Mario.
    bool tryForwardMessageArea(TalkMessageCtrl* pCtrl) {
        if (pCtrl == nullptr || MR::getAreaObj("MessageArea", *MR::getPlayerCenterPos()) == nullptr) {
            return false;
        }

        const u32 first = pCtrl->getMessageID();
        do {
            if (pCtrl->inMessageArea()) {
                break;
            }

            if (!MR::tryForwardNode(pCtrl)) {
                TalkFunction::onTalkStateNone(pCtrl);
                pCtrl->mNodeCtrl->resetFlowNode();
            }
        } while (first != pCtrl->getMessageID());

        return first != pCtrl->getMessageID();
    }

    bool isArrivedRailStart(const Tico* pTico) {
        return MR::isRailReachedEdge(pTico) && !MR::isRailGoingToEnd(pTico);
    }
};  // namespace

f32 Tico::sFloatSeMinVolume = 0.2f;

Tico::Tico(const char* pName)
    : NPCActor(pName), _15C(), _160(0.0f, 0.0f, 0.0f), _16C(), mDemoGetPower(), _174(), _178(), _17C(255, 255, 255, 255), _180(), mDemoStarter(this) {
    mDemoGetPower = reinterpret_cast<TicoDemoGetPower*>(new TicoExtra());
}

void Tico::makeArchiveList(NameObjArchiveListCollector* pCollector, const JMapInfoIter& rIter) {
    if (MR::isObjectName(rIter, "TicoBaby")) {
        pCollector->addArchive("TicoBaby");
        return;
    }

    pCollector->addArchive("Tico");
    pCollector->addArchive("TicoMiddle");
    pCollector->addArchive("TicoLow");
}

void Tico::initBase(s32 color) {
    initBase(JMapInfoIter(), color);
}

void Tico::initBase(const JMapInfoIter& rIter, s32 color) {
    NPCActorCaps caps("Tico");
    caps.setDefault();
    caps.mMessage = 0;
    caps.mUseShadow = true;
    caps.mWaitNerve = GET_NERVE(Tico, TicoNrvWait);
    caps.mSensorJoint = "Body";
    caps.mSensorSize = 60.0f;
    caps.mSensorOffset.z = 0.0f;
    caps.mSensorOffset.y = 0.0f;
    caps.mSensorOffset.x = 0.0f;
    caps._6C = "Body";
    caps.mBinder = 0;

    setDefaults2();
    _13C = "Spin";
    _12C = 1000.0f;
    const char* wait = "Wait";
    const char* talk = "Talk";
    const char* fly = "Fly";
    mParam._14 = wait;
    mParam._18 = wait;
    mParam._1C = talk;
    mParam._20 = talk;
    _11C = fly;
    _120 = fly;
    _10C = 8.0f;
    _110 = 0.2f;
    mParam._C = 0.5f;
    mParam._10 = 12.0f;
    initialize(rIter, caps);
    MR::startBrk(this, "ColorChange");
    MR::setBrkFrameAndStop(this, color);
    _17C = ::hPointLight[color];
    _180 = GET_NERVE(Tico, TicoNrvMeta);
    _160.set(mPosition);
    MR::startAction(this, "Wait");
    MR::setBckFrameAtRandom(this);
    _178 = MR::getJointMtx(this, "Body");
}

void Tico::initMessage(const JMapInfoIter& rIter, const char* pMessageId) {
    if (initTalkCtrl(rIter, pMessageId, TVec3f(0.0f, 120.0f, 0.0f), nullptr)) {
        MR::registerKillFunc(getMsgCtrl(), TalkMessageFunc< Tico >(this, &Tico::killFunc));
        MR::registerEventFunc(getMsgCtrl(), TalkMessageFunc< Tico >(this, &Tico::eventFunc));
        MR::registerBranchFunc(getMsgCtrl(), TalkMessageFunc< Tico >(this, &Tico::branchFunc));
        MR::setDistanceToTalk(mMsgCtrl, 350.0f);
    }

    s32 color = 0;
    MR::getJMapInfoArg0NoInit(rIter, &color);
    s32 messageColor = color;
    if (static_cast< u32 >(color - 4) < 3) {
        messageColor = 0;
    }

    MR::getJMapInfoArg4NoInit(rIter, &messageColor);
    char name[0x80];
    std::snprintf(name, sizeof(name), "Tico_StarPiece%d", int(messageColor));
    _174 = MR::createTalkCtrlDirect(this, rIter, name, TVec3f(0.0f, 120.0f, 0.0f), nullptr);
    if (_174 != nullptr) {
        MR::offRootNodeAutomatic(_174);
    }
}

void Tico::initMessage(const char* pMessageId) {
    JMapInfoIter iter;

    if (initTalkCtrlDirect(iter, pMessageId, TVec3f(0.0f, 120.0f, 0.0f), nullptr)) {
        MR::registerKillFunc(getMsgCtrl(), TalkMessageFunc< Tico >(this, &Tico::killFunc));
        MR::setDistanceToTalk(mMsgCtrl, 350.0f);
    }

    _174 = MR::createTalkCtrlDirect(this, iter, "Tico_StarPiece0", TVec3f(0.0f, 120.0f, 0.0f), nullptr);
    if (_174 != nullptr) {
        MR::offRootNodeAutomatic(_174);
    }
}

void Tico::initRail(const JMapInfoIter& rIter) {
    MR::useStageSwitchReadA(this, rIter);
    if (!MR::isExistRail(this) || !MR::isValidSwitchDead(this)) {
        return;
    }

    TicoExtra& ext = extra(this);
    s32 speed;
    ext.mRailSpeed = MR::getRailArg0NoInit(this, &speed) ? static_cast< f32 >(speed) : 8.0f;
    _10C = ext.mRailSpeed;
    mParam._C = 0.0f;
    mParam._10 = 0.0f;
    MR::onCalcGravity(this);
    MR::calcGravity(this);
    MR::followRailPose(this, 0.99f, 1.0f);
    MR::invalidateClipping(this);

    if (MR::isValidSwitchAppear(this)) {
        if (_15C == 6) {
            setNerve(GET_NERVE(Tico, TicoNrvMoveRail));
        } else {
            setNerve(GET_NERVE(Tico, TicoNrvMoveRailForceTalk));
        }

        pushNerve(GET_NERVE(Tico, TicoNrvAppearRail));
    } else if (MR::isValidSwitchA(this)) {
        setNerve(GET_NERVE(Tico, TicoNrvWaitSwitchABeforeRail));
    } else {
        setNerve(GET_NERVE(Tico, TicoNrvWaitBeforeRail));
    }
}

namespace {
    // demo "spin driver, premiere apparition" (SJIS)
    const char cV1DemoSpin[] = "\203\130\203\163\203\223\203\150\203\211\203\103\203\157\217\211\217\157";
    // Acteur de demo simple (a la place de MR::createDemoObjWithAnimArc du G2, non lu).
    class V1TicoDemoBaby : public LiveActor {
    public:
        V1TicoDemoBaby() : LiveActor("\203\146\203\202\227\160\203\170\203\162\203\140\203\122") {}  // bebe Tico de demo (SJIS)
        virtual void init(const JMapInfoIter&) {
            initModelManagerWithAnm("TicoBaby", "TicoBabyAnim", false);
            MR::connectToSceneNpc(this);
            initEffectKeeper(0, nullptr, false);
            initSound(4, false);
            MR::invalidateClipping(this);
            makeActorDead();
        }
    };
}

void Tico::init(const JMapInfoIter& rIter) {
    s32 color = 0;
    MR::getJMapInfoArg0NoInit(rIter, &color);
    s32 behavior = 0;
    MR::getJMapInfoArg1NoInit(rIter, &behavior);
    _15C = behavior;
    initBase(rIter, color);

    bool keepUpright = false;
    MR::getJMapInfoArg5NoInit(rIter, &keepUpright);
    if (keepUpright) {
        extra(this).mKeepUpright = true;
        MR::onCalcGravity(this);
        MR::onCalcShadowAll(this);
    }

    bool noMessage = false;
    MR::getJMapInfoArg2NoInit(rIter, &noMessage);
    if (!noMessage && _15C != 2) {
        initMessage(rIter, "Tico");
    }

    MR::joinToGroupArray(this, rIter, mName, 32);

    if (_15C != 2) {
        MR::tryRegisterDemoCast(this, rIter);
    }
    else if (std::getenv("PETARI_V1")) {   // init de Tico (DOL), comportement 2 : Tico de la demo RideSpinDriver
        const s32 v1Cast = MR::getDemoCastID(rIter);
        bool v1Cam = false;
        if (v1Cast == 0) {   // 0x800209B0 : animation et camera de demo
            MR::registerDemoCast(this, cV1DemoSpin, rIter);
            v1Cam = DemoFunction::tryCreateDemoTalkAnimCtrlForSceneDirect(this, cV1DemoSpin, rIter, "DemoRideSpinDriver", nullptr, 0, 0);
        } else {
            MR::initTalkAnimDemoCast(this, rIter, cV1DemoSpin, "DemoRideSpinDriverBlue");
        }
        V1TicoDemoBaby* v1Baby = new V1TicoDemoBaby();
        v1Baby->initWithoutIter();
        v1Baby->mPosition.set(mPosition);
        MR::initTalkAnimDemoCast(v1Baby, rIter, cV1DemoSpin, "DemoRideSpinDriver");
        std::fprintf(stderr, "[v1-tico-spin] Tico de demo id=%d inscrit (%s), camera de demo : %s ; bebe Tico inscrit\n",
                     int(v1Cast), v1Cast == 0 ? "DemoRideSpinDriver" : "DemoRideSpinDriverBlue", v1Cam ? "oui" : "non");
    }

    if (MR::isDemoCast(this, "\203\175\203\212\203\111\212\347\230\146\220\257\225\317\211\273")) {
        setNerve(GET_NERVE(Tico, TicoNrvDemoWait));
    }

    switch (_15C) {
    case 1:
        setNerve(GET_NERVE(Tico, TicoNrvFall));
        break;
    case 3:
        setNerve(GET_NERVE(Tico, TicoNrvTalk));
        break;
    case 2:
        setNerve(GET_NERVE(Tico, TicoNrvDemoDummy));
        makeActorDead();
        break;
    case 6:
    case 8:
        initRail(rIter);
        break;
    case 7:
        if (MR::isValidSwitchAppear(this)) {
            pushNerve(GET_NERVE(Tico, TicoNrvAppear));
        }
        break;
    case 9:
        // DOL : GameSequenceFunction::hasRetryGalaxySequence ; sur Mac le drapeau de relance est dans la version MR.
        if (MR::hasRetryGalaxySequence()) {
            setNerve(GET_NERVE(Tico, TicoNrvTogglePlayerControl));
        } else {
            const JMapIdInfo& start = MR::getInitializeStartIdInfo();
            const JMapIdInfo& mario = MR::getCurrentMarioStartIdInfo();
            if (!(mario == start) && mMsgCtrl != nullptr) {
                mMsgCtrl->readMessage();
            }
        }
        break;
    default:
        break;
    }

    if (std::getenv("PETARI_DIAG_PLACEMENT")) {
        std::fprintf(stderr, "[diag-tico] behavior=%d color=%d msg=%d star=%d rail=%d railSpeed=%.1f dead=%d appear=%d swA=%d\n", int(_15C), int(color), mMsgCtrl != nullptr, _174 != nullptr, int(MR::isExistRail(this)), extra(this).mRailSpeed, int(MR::isValidSwitchDead(this)), int(MR::isValidSwitchAppear(this)), int(MR::isValidSwitchA(this)));
    }
}

void Tico::initAfterPlacement() {
    if (_15C == 1) {
        TVec3f hit(mPosition);
        TVec3f ray(mGravity);
        ray.scale(1000.0f);
        MR::getFirstPolyOnLineToMap(&hit, nullptr, mPosition, ray);
        MR::resetPosition(this, hit);
    }

    NPCActor::initAfterPlacement();
}

bool Tico::isReactionNerve() const {
    return isNerve(GET_NERVE(Tico, TicoNrvReaction)) || isNerve(GET_NERVE(Tico, TicoNrvDelight));
}

void Tico::calcAndSetBaseMtx() {
    MR::calcAndSetFloatBaseMtx(this, _16C);
}

void Tico::control() {
#ifdef PETARI_NATIVE
    MR::Native::publishActor("Luma", mPosition, -mGravity, isNerve(GET_NERVE(Tico, TicoNrvMeta)) ? 1 : 0, 0);
#endif
    TicoExtra& ext = extra(this);
    ext.mStarPieceHit = false;

    if (_178) {
        TVec3f trans;
        MR::extractMtxTrans(_178, &trans);
        MR::requestPointLight(this, trans, _17C, 0.998646f, -1);
    }

    if (isNerve(_180)) {
        NPCActor::control();
        return;
    }

    if (!MR::isTimeKeepDemoActive()) {
        MR::startLevelSound(this, "SE_SM_LV_TICO_WAIT");
    }

    _160.set(mPosition);
    _16C = MR::calcFloatOffset(this, _16C, 150.0f);

    if (ext.mKeepUpright) {
        TVec3f front;
        _A0.getZDir(front);
        const TVec3f up(-mGravity);
        MR::blendQuatUpFront(&_B0, up, front, 1.0f, 0.0f);
    }

    NPCActor::control();
}

bool Tico::receiveMsgPlayerAttack(u32 msg, HitSensor* pSender, HitSensor* pReceiver) {
    if (MR::isMsgStarPieceReflect(msg)) {
        return false;
    }

    if (MR::isMsgStarPieceAttack(msg)) {
        MR::limitedStarPieceHitSound();
        extra(this).mStarPieceHit = true;

        return true;
    }

    return NPCActor::receiveMsgPlayerAttack(msg, pSender, pReceiver);
}

bool Tico::tryReaction() {
    TicoExtra& ext = extra(this);

    if (ext.mStarPieceHit && _174 != nullptr) {
        pushNerve(GET_NERVE(Tico, TicoNrvDelight));

        return true;
    }

    if (ext.mEventDone && ext.mReactionTalk != nullptr && isSpinAttackedStart()) {
        pushNerve(GET_NERVE(Tico, TicoNrvReactionTalk));

        return true;
    }

    return MR::tryStartReactionAndPushNerve(this, GET_NERVE(Tico, TicoNrvReaction));
}

void Tico::setNerveMeta() {
    setNerve(_180);
}

void Tico::setNerveWait() {
    setNerve(mWaitNerve);
}

bool Tico::killFunc(u32) {
    setNerve(_180);

    return true;
}

bool Tico::eventFunc(u32) {
    extra(this).mEventDone = true;

    return true;
}

// branchFuncGameProgress 0x8004A040 lit la progression du jeu, vide en diagnostic. Aucun flux Tico du niveau
// n'a de branche de type 1 : cette fonction n'est pas appelée ici.
bool Tico::branchFunc(u32 id) {
    std::fprintf(stderr, "[diag-tico] branchFunc %u non porte\n", id);
    return false;
}

void Tico::exeReaction() {
    if (_D8) {
        MR::startSound(this, "SE_SM_NPC_TRAMPLED");
        MR::startSound(this, "SE_SV_TICO_TRAMPLED");
    }

    if (isPointingSe()) {
        MR::startDPDHitSound();
        MR::startSound(this, "SE_SV_TICO_POINT");
    }

    if (_DB) {
        MR::limitedStarPieceHitSound();
        MR::startSound(this, "SE_SM_BUTLER_ABSORB");
    }

    if ((_15C == 6 || _15C == 8) && (mCurNerve == GET_NERVE(Tico, TicoNrvMoveRail) || mCurNerve == GET_NERVE(Tico, TicoNrvMoveRailForceTalk))) {
        if (!isArrivedRailStart(this)) {
            MR::startMoveAction(this);
        }
    }

    MR::tryStartReactionAndPopNerve(this);
}

void Tico::exeDelight() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, _13C);
        MR::resetAndForwardNode(_174, MR::getRandom(0l, 5l));
    }

    MR::tryTalkForce(_174);

    if (MR::isActionEnd(this)) {
        popNerve();
    }
}

void Tico::exeReactionTalk() {
    TalkMessageCtrl* pTalk = extra(this).mReactionTalk;

    if (MR::isFirstStep(this)) {
        MR::startAction(this, _13C);
    }

    MR::tryTalkForce(pTalk);

    if (MR::isActionEnd(this)) {
        MR::forwardNode(pTalk);
        popNerve();
    }
}

void Tico::exeAppearRail() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Appear");

        s32 keepStart;
        if (_15C == 6 && !MR::getRailArg1NoInit(this, &keepStart)) {
            MR::moveCoordToNearestPos(this, *MR::getPlayerPos());
            MR::followRailPose(this, 0.99f, 1.0f);
        }
    }

    if (MR::isActionEnd(this)) {
        popNerve();
    }
}

void Tico::exeAppear() {
    if (MR::isFirstStep(this)) {
        std::fprintf(stderr, "[diag-tico] apparition behavior=%d\n", int(_15C));
        MR::startAction(this, "Appear");
    }

    if (MR::isActionEnd(this)) {
        popNerve();
    }
}

void Tico::exeNoReaction() {
    if (mMsgCtrl != nullptr) {
        if (MR::tryTalkNearPlayerAndStartTalkAction(this)) {
            setNerve(GET_NERVE(Tico, TicoNrvWait));
        }
    } else {
        MR::tryStartTurnAction(this);
    }
}

void Tico::exeTogglePlayerControl() {
    if (MR::isFirstStep(this)) {
        std::fprintf(stderr, "[diag-tico] reprise : controle de Mario retire\n");
    }

    if (MR::isStep(this, 3)) {
        MR::offPlayerControl();
    }

    if (MR::isOnGroundPlayer() && !GameSceneFunction::isExecScenarioOpeningCamera() && !GameSceneFunction::isExecScenarioStarter()) {
        // Dolphin (mort réelle) : Mario proche, le dialogue se rouvre seul et le contrôle revient à sa fermeture.
        if (!MR::isNearPlayer(this, 500.0f) || mMsgCtrl == nullptr) {
            MR::onPlayerControl(true);
        } else {
            extra(this).mRestoreControl = 1;
        }

        setNerve(GET_NERVE(Tico, TicoNrvWait));
    }
}

void Tico::exeWait() {
    TicoExtra& ext = extra(this);

    if (ext.mRestoreControl != 0) {
        const bool talking = MR::isTalkTalking(mMsgCtrl);
        if (talking) {
            ext.mRestoreControl = 2;
        }

        // Sortie de secours : sans dialogue au bout de 10 s, Mario ne doit pas rester bloqué.
        if ((ext.mRestoreControl == 2 && !talking) || (ext.mRestoreControl == 1 && ++ext.mRestoreWait >= 600)) {
            std::fprintf(stderr, "[diag-tico] controle rendu apres reprise, dialogue=%d\n", ext.mRestoreControl == 2);
            MR::onPlayerControl(true);
            ext.mRestoreControl = 0;
            if (std::getenv("PETARI_DIAG_TICO_ELOIGNE")) {
                const TVec3f away(-26171.0f, -5900.0f, -18881.0f);
                MR::setPlayerPos(away);
            }
        }
    }

    if (tryReaction()) {
        return;
    }

    if (mMsgCtrl != nullptr && isFlowMissing(this) && MR::isValidSwitchDead(this)) {
        if (MR::tryTalkNearPlayerAtEndAndStartTalkAction(this)) {
            std::fprintf(stderr, "[diag-meta] Tico fin de texte, flux absent\n");
            setNerve(_180);
        }

        return;
    }

    talkOrTurn(this);
}

void Tico::exeTalk() {
    if (tryReaction()) {
        return;
    }

    if (MR::tryTalkNearPlayerAtEndAndStartTalkAction(this)) {
        setNerve(GET_NERVE(Tico, TicoNrvMeta));
    }
}

void Tico::exeMeta() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Metamorphosis");
        std::fprintf(stderr, "[diag-meta] Tico behavior=%d debut\n", int(_15C));
    }

    if (MR::isActionEnd(this)) {
        TicoExtra& ext = extra(this);
        if (ext.mCamera != nullptr) {
            MR::endActorCamera(this, ext.mCamera, false, -1);
        }

        std::fprintf(stderr, "[diag-meta] Tico behavior=%d kill dead=%d\n", int(_15C), int(MR::isValidSwitchDead(this)));
        kill();
    }
}

void Tico::exeFall() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "Fall");
    }

    if (MR::isActionEnd(this)) {
        setNerve(GET_NERVE(Tico, TicoNrvFallRecover));
    }
}

void Tico::exeFallRecover() {
    if (MR::isFirstStep(this)) {
        MR::startAction(this, "FallRecover");
        const s32 frames = static_cast< s32 >(MR::getBckFrameMax(this));
        TVec3f toInit(_C0 - mPosition);
        toInit.scale(1.0f / static_cast< f32 >(frames));
        mVelocity.set(toInit);
    }

    MR::tryTalkForce(mMsgCtrl);

    if (MR::isActionEnd(this)) {
        mVelocity.zero();
        setToDefault();
        setNerve(GET_NERVE(Tico, TicoNrvWait));
    }
}

void Tico::exeDemoDummy() {
}

void Tico::exeDemoWait() {
    turnToPlayer(mParam._8, mParam._C, mParam._10);
}

void Tico::exeWaitSwitchABeforeRail() {
    if (!MR::isOnSwitchA(this)) {
        MR::tryStartTurnAction(this);
        return;
    }

    MR::invalidateClipping(this);
    if (_15C == 8) {
        setNerve(GET_NERVE(Tico, TicoNrvMoveRailForceTalk));
    } else {
        setNerve(GET_NERVE(Tico, TicoNrvWaitBeforeRail));
    }
}

void Tico::exeMoveRail() {
    if (tryReaction()) {
        return;
    }

    if (isArrivedRailStart(this)) {
        setNerve(GET_NERVE(Tico, TicoNrvWaitAfterRail));
        return;
    }

    const TicoExtra& ext = extra(this);
    const f32 nearest = MR::calcNearestRailCoord(this, *MR::getPlayerPos());
    const f32 difference = MR::calcDifferenceRailCoord(this, nearest);

    TVec3f ahead;
    MR::calcRailPosAtCoord(&ahead, this, 10.0f * ext.mRailSpeed + MR::getRailCoord(this));
    TVec2f screen;
    const bool visible = MR::calcScreenPosition(&screen, ahead) || MR::calcScreenPosition(&screen, mPosition);

    f32 rate = 1.0f;
    if (200.0f <= difference) {
        rate = visible ? 1.2f : 10.0f;
    }

    _10C = ext.mRailSpeed * rate;
    if (5.0f < __fabsf(MR::getRailCoordSpeed(this) - _10C)) {
        MR::setRailCoordSpeed(this, _10C);
    }

    if (difference <= -1200.0f) {
        setNerve(GET_NERVE(Tico, TicoNrvWaitBeforeRail));
    } else {
        MR::tryStartMoveTurnAction(this);
    }
}

void Tico::exeWaitAfterRail() {
    if (tryReaction()) {
        return;
    }

    if (MR::isFirstStep(this)) {
        setInitPose();
        tryForwardMessageArea(mMsgCtrl);
    }

    if (!MR::isNear(this, MR::getRailPointPosEnd(this), 10.0f)) {
        if (!MR::isActionStart(this, _11C)) {
            MR::startAction(this, _11C);
        }
        MR::followRailPose(this, _114, _114);
    } else if (!MR::isNearPlayer(this, 500.0f)) {
        talkOrTurn(this);
    } else {
        MR::followRailPose(this, _114, 1.0f);
        setNerve(GET_NERVE(Tico, TicoNrvMeta));
    }
}

void Tico::exeWaitBeforeRail() {
    if (tryReaction()) {
        return;
    }

    if (MR::isFirstStep(this)) {
        tryForwardMessageArea(mMsgCtrl);
    }

    const f32 nearest = MR::calcNearestRailCoord(this, *MR::getPlayerPos());
    if (-800.0f < MR::calcDifferenceRailCoord(this, nearest)) {
        setNerve(GET_NERVE(Tico, TicoNrvMoveRail));
    }

    if (!tryForwardMessageArea(mMsgCtrl)) {
        talkOrTurn(this);
    }
}

void Tico::exeMoveRailForceTalk() {
    if (tryReaction()) {
        return;
    }

    if (isArrivedRailStart(this)) {
        setNerve(GET_NERVE(Tico, TicoNrvWaitAfterRail));
        return;
    }

    MR::tryStartMoveTurnAction(this);
    if (mMsgCtrl != nullptr) {
        MR::tryTalkForce(mMsgCtrl);
    }
}
