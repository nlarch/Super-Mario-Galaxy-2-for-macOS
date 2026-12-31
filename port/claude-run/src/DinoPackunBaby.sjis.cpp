class LiveActor;
void AudG2ActionRegister(const LiveActor*, const char*);
void AudG2ActionTick(LiveActor*);
bool AudG2ActionSound(const LiveActor*, const char*);
// Port de DinoPackunBaby (Galaxy 2 uniquement), d'après 0x800B78F0-0x800BB5F0.
// Paramètres lus dans ActorParam.bcsv et ActorStateWalk.bcsv de l'archive.
// Éclosion, transformation et mort jouées dans de vraies démos, avec leur caméra animée (.canm).
// Absents de cette version : sons, musique, empreintes, ItemGenerator.
#include <cstdio>
#include <cstdlib>
#include "Game/Enemy/AnimScaleController.hpp"
#include "Game/LiveActor/ActorCameraInfo.hpp"
#include "Game/LiveActor/ActorStateBase.hpp"
#include "Game/LiveActor/ActorStateKeeper.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/LiveActor/PartsModel.hpp"
#include "Game/LiveActor/Spine.hpp"
#include "Game/MapObj/PowerStar.hpp"
#include "Game/MapObj/PowerStarHolder.hpp"
#include "Game/NPC/EventDirector.hpp"
#include "Game/Player/MarioAccess.hpp"
#include "Game/Scene/SceneFunction.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/ActorShadowUtil.hpp"
#include "Game/Util/ActorStateUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/EffectUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/JointUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/StringUtil.hpp"

namespace {
    struct ParamMove { f32 speed, gravity, friction, turn; };
    struct ParamJump { f32 h, v; };
    struct ParamSight { f32 dist, h, v; };

    // Lignes d'ActorParam.bcsv dont le nom est en japonais, dans l'ordre de la table.
    enum { RowWanderFind = 21, RowJump1 = 22, RowJump2 = 23, RowJumpSpeed1 = 24, RowJumpSpeed2 = 25, RowLand1 = 26, RowLand2 = 27,
           RowShellDamage = 28, RowEscapeJump = 29, RowDown = 30, RowWanderSight = 31, RowChaseSight = 32, RowEscapeSight = 33,
           RowLandNext2 = 34, RowDownDeath2 = 35 };

    f32 paramAt(const JMapInfo* pCsv, const char* pCol, s32 row) {
        f32 v = 0.0f;
        MR::getCsvDataF32(&v, pCsv, pCol, row);
        return v;
    }

    bool findRow(const JMapInfo* pCsv, const char* pCol, const char* pName, s32* pRow) {
        const s32 num = MR::getCsvDataElementNum(pCsv);
        for (s32 i = 0; i < num; i++) {
            const char* s = nullptr;
            MR::getCsvDataStr(&s, pCsv, pCol, i);
            if (s != nullptr && MR::isEqualString(s, pName)) {
                *pRow = i;
                return true;
            }
        }
        return false;
    }

    ParamMove* readMove(const JMapInfo* pCsv, const char* pName) {
        s32 row = 0;
        if (pName == nullptr || pName[0] == '\0' || !findRow(pCsv, "ParamName", pName, &row)) return nullptr;
        ParamMove* p = new ParamMove;
        p->speed = paramAt(pCsv, "Param00", row);
        p->gravity = paramAt(pCsv, "Param01", row);
        p->friction = paramAt(pCsv, "Param02", row);
        p->turn = paramAt(pCsv, "Param03", row);
        return p;
    }

    ParamJump readJump(const JMapInfo* pCsv, s32 row) {
        ParamJump p = {paramAt(pCsv, "Param00", row), paramAt(pCsv, "Param01", row)};
        return p;
    }

    ParamSight readSight(const JMapInfo* pCsv, s32 row) {
        ParamSight p = {paramAt(pCsv, "Param00", row), paramAt(pCsv, "Param01", row), paramAt(pCsv, "Param02", row)};
        return p;
    }

    s32 readStep(const JMapInfo* pCsv, s32 row) {
        return static_cast<s32>(paramAt(pCsv, "Param00", row));
    }
}

namespace MR {
    void declareCameraRegisterVec(const NameObj*, u32, TVec3f*);
    void hideMaterial(const LiveActor*, const char*);
}

class DinoPackunBaby;

// 0x800BAF40 : carapace articulée sur le dos, remplacée par un modèle qui se brise.
class DinoShell : public PartsModel {
public:
    DinoShell(LiveActor* pHost, const char* pName, const char* pModel, const char* pPos)
        : PartsModel(pHost, pName, pModel, nullptr, MR::DrawBufferType_Enemy, false), mBreak(nullptr) {
        loadFixedPosition(pPos);
        mBreakMtx.identity();
    }

    virtual void init(const JMapInfoIter& rIter) override {
        PartsModel::init(rIter);
        mBreak = MR::createModelObjMapObj("\203\126\203\106\203\213\211\363\202\352", "DinoPackunBabyShellBreak", mBreakMtx.toMtxPtr());
        mBreak->mScale.set(2.0f, 2.0f, 2.0f);
        mBreak->makeActorDead();
    }

    // 0x800BB0B0
    virtual void kill() override {
        LiveActor::kill();
        TVec3f up;
        up.set(-mGravity.x, -mGravity.y, -mGravity.z);
        MR::makeMtxUpNoSupportPos(&mBreakMtx, up, mPosition);
        mBreak->makeActorAppeared();
        MR::startAction(mBreak, "Break");
    }

    // 0x800BB130
    void startBreakDemo(const char* pAction) {
        followHost();
        mBreak->makeActorAppeared();
        MR::startAction(mBreak, pAction);
    }

    // 0x800BB1A0
    void followHost() {
        mBreakMtx.set(mHost->getBaseMtx());
    }

    void updateBreak() {
        if (!MR::isDead(mBreak) && MR::isActionEnd(mBreak)) mBreak->makeActorDead();
    }

    ModelObj* mBreak;
    TPos3f mBreakMtx;
};

// 0x800BB2F0 : marche pilotée par une ligne d'ActorStateWalk.bcsv.
class DinoWalkState : public ActorStateBase<DinoPackunBaby> {
public:
    DinoWalkState(DinoPackunBaby* pHost, const char* pName);
    virtual void init() override;
    virtual void appear() override;
    void exeWalk();

    const char* mStateName;
    const char* mAction;
    s32 mStep;
    ParamMove* mWalk;
    ParamMove* mEscape;
    bool mBreakCrystal;
};

// 0x800B8E20 : un combat complet, première ou seconde phase.
class DinoBattleState : public ActorStateBase<DinoPackunBaby> {
public:
    DinoBattleState(DinoPackunBaby* pHost, bool isFirst);
    virtual void init() override;
    virtual void appear() override;
    virtual void control() override;

    void attackSensor(HitSensor* pOwn, HitSensor* pOther);
    bool receiveMsgPlayerAttack(u32 msg, HitSensor* pOther, HitSensor* pOwn);
    void addWalk(const char* pWalk, const Nerve* pNerve, const char* pName);
    bool landedAfterJump();

    void exeWander();
    void exeSearch();
    void exeNotice();
    void exeChase();
    void exeJumpSign();
    void exeJump();
    void exeLand();
    void exeAttackSuccess();
    void exeDamageShell();
    void exeDamageShellLand();
    void exeEscapeStart();
    void exeEscapeLand();
    void exeEscape();
    void exeEscapeTurnStart();
    void exeEscapeTurn();
    void exeDown();
    void exeDownLand();

    bool mIsFirst;
    bool mAttackSuccess;
    s32 mWanderFind;
    s32 mJumpTime;
    ParamJump mJumpSpeed;
    s32 mLandToChase;
    s32 mLandToNext;
    s32 mDownToDeath;
    ParamJump mShellDamage;
    ParamJump mEscapeJump;
    ParamJump mDownJump;
    ParamSight mWanderSight;
    ParamSight mChaseSight;
    ParamSight mEscapeSight;
};

class DinoPackunBaby : public LiveActor {
public:
    DinoPackunBaby(const char* pName);
    virtual void init(const JMapInfoIter& rIter) override;
    virtual void initAfterPlacement() override;
    virtual void control() override;
    virtual void calcAndSetBaseMtx() override;
    virtual void attackSensor(HitSensor* pOwn, HitSensor* pOther) override;
    virtual bool receiveMsgPlayerAttack(u32 msg, HitSensor* pOther, HitSensor* pOwn) override;

    void hitReaction(const char* pEffect, s32 stop, HitSensor* pOther, HitSensor* pOwn);
    void moveToPlayer(const ParamMove& rParam, bool breakCrystal);
    void moveFromPlayer(const ParamMove& rParam, bool breakCrystal);
    bool isPlayerInSight(const ParamSight& rSight) const;
    bool isPlayerInFront() const;
    void jumpWith(const ParamJump& rJump);
    bool breakShell(DinoShell* pShell, const char* pSensor, HitSensor* pOwn);
    bool breakAllShell();
    void restoreShell();
    bool isShellSensor(HitSensor* pSensor);
    bool isAllShellAlive() const;
    bool isAllShellDead() const;

    void autoTest();
    void startShellAction(const char* pAction);
    void startPetal(const char* pAction, const char* pMaterial);
    bool startScene(const char* pName, bool puppet);
    void endScene(const char* pName);
    bool isSceneEnd() const;

    void exeWaitPlayer();
    void exeDemoBattleStart();
    void exeBattle1st();
    void exeDemoPowerUp();
    void exeBattle2nd();
    void exeDemoDeath();

    TVec3f mFront;
    DinoBattleState* mBattle1st;
    DinoBattleState* mBattle2nd;
    DinoShell* mShellLeft;
    DinoShell* mShellRight;
    DinoShell* mShellHip;
    DinoShell* mShellCenter;
    PartsModel* mShellTail;
    AnimScaleController* mScaleCtrl;
    ModelObj* mPetal;
    ModelObj* mEgg;
    ModelObj* mDemoEgg;
    TVec3f mDemoPos;
    TVec3f mDemoFront;
    TVec3f mLastPos;
    ActorCameraInfo* mCameraInfo;
    bool mScenePlaying;
    bool mAutoBehind;
    s32 mAutoStep;
};

namespace NrvDinoPackunBaby {
    NEW_NERVE(DinoPackunBabyNrvWaitPlayer, DinoPackunBaby, WaitPlayer);
    NEW_NERVE(DinoPackunBabyNrvDemoBattleStart, DinoPackunBaby, DemoBattleStart);
    NEW_NERVE(DinoPackunBabyNrvBattle1st, DinoPackunBaby, Battle1st);
    NEW_NERVE(DinoPackunBabyNrvDemoPowerUp, DinoPackunBaby, DemoPowerUp);
    NEW_NERVE(DinoPackunBabyNrvBattle2nd, DinoPackunBaby, Battle2nd);
    NEW_NERVE(DinoPackunBabyNrvDemoDeath, DinoPackunBaby, DemoDeath);
}

namespace NrvDinoWalkState {
    NEW_NERVE(DinoWalkStateNrvWalk, DinoWalkState, Walk);
}

namespace NrvDinoBattleState {
    NEW_NERVE(DinoBattleStateNrvWander, DinoBattleState, Wander);
    NEW_NERVE(DinoBattleStateNrvSearch, DinoBattleState, Search);
    NEW_NERVE(DinoBattleStateNrvNotice, DinoBattleState, Notice);
    NEW_NERVE(DinoBattleStateNrvChase, DinoBattleState, Chase);
    NEW_NERVE(DinoBattleStateNrvAttackJumpSign, DinoBattleState, JumpSign);
    NEW_NERVE(DinoBattleStateNrvAttackJump, DinoBattleState, Jump);
    NEW_NERVE(DinoBattleStateNrvAttackJumpLand, DinoBattleState, Land);
    NEW_NERVE(DinoBattleStateNrvAttack2ndJumpSign, DinoBattleState, JumpSign);
    NEW_NERVE(DinoBattleStateNrvAttack2ndJump, DinoBattleState, Jump);
    NEW_NERVE(DinoBattleStateNrvAttack2ndJumpLand, DinoBattleState, Land);
    NEW_NERVE(DinoBattleStateNrvAttackSuccess, DinoBattleState, AttackSuccess);
    NEW_NERVE(DinoBattleStateNrvDamageShell, DinoBattleState, DamageShell);
    NEW_NERVE(DinoBattleStateNrvDamageShellLand, DinoBattleState, DamageShellLand);
    NEW_NERVE(DinoBattleStateNrvEscapeStart, DinoBattleState, EscapeStart);
    NEW_NERVE(DinoBattleStateNrvEscapeLand, DinoBattleState, EscapeLand);
    NEW_NERVE(DinoBattleStateNrvEscape, DinoBattleState, Escape);
    NEW_NERVE(DinoBattleStateNrvEscapeTurnStart, DinoBattleState, EscapeTurnStart);
    NEW_NERVE(DinoBattleStateNrvEscapeTurn, DinoBattleState, EscapeTurn);
    NEW_NERVE(DinoBattleStateNrvDown, DinoBattleState, Down);
    NEW_NERVE(DinoBattleStateNrvDownLand, DinoBattleState, DownLand);
}

#define BATTLE_NERVE(n) static_cast<const Nerve*>(GET_NERVE(DinoBattleState, DinoBattleStateNrv##n))
#define BOSS_NERVE(n) GET_NERVE(DinoPackunBaby, DinoPackunBabyNrv##n)
#define BOSS_LOG(s) do { if (MR::isFirstStep(this)) std::fprintf(stderr, "[diag-boss] %s %s\n", mIsFirst ? "1er" : "2e", s); } while (0)

DinoWalkState::DinoWalkState(DinoPackunBaby* pHost, const char* pName)
    : ActorStateBase<DinoPackunBaby>(pName, pHost), mStateName(pName), mAction(nullptr), mStep(-1), mWalk(nullptr), mEscape(nullptr), mBreakCrystal(false) {
    mIsDead = true;
}

// 0x800BB360
void DinoWalkState::init() {
    initNerve(GET_NERVE(DinoWalkState, DinoWalkStateNrvWalk));
    const JMapInfo* walk = MR::tryCreateCsvParser(mHost, "ActorStateWalk.bcsv");
    const JMapInfo* param = MR::tryCreateCsvParser(mHost, "ActorParam.bcsv");
    s32 row = 0;
    if (walk == nullptr || param == nullptr || !findRow(walk, "StateName", mStateName, &row)) {
        std::fprintf(stderr, "[diag-boss] ligne absente %s\n", mStateName);
        return;
    }
    const char* s = nullptr;
    MR::getCsvDataStrOrNULL(&mAction, walk, "ActionName", row);
    MR::getCsvDataS32(&mStep, walk, "StateStep", row);
    MR::getCsvDataStrOrNULL(&s, walk, "ParamWalkToPlayer", row);
    mWalk = readMove(param, s);
    s = nullptr;
    MR::getCsvDataStrOrNULL(&s, walk, "ParamEscapeFromPlayer", row);
    mEscape = readMove(param, s);
    s = nullptr;
    MR::getCsvDataStrOrNULL(&s, walk, "IsBreakCrystal", row);
    mBreakCrystal = s != nullptr && s[0] == 'o';
}

void DinoWalkState::appear() {
    mIsDead = false;
    setNerve(GET_NERVE(DinoWalkState, DinoWalkStateNrvWalk));
}

// 0x800BB4C0
void DinoWalkState::exeWalk() {
    if (MR::isFirstStep(this) && mAction != nullptr) MR::startAction(mHost, mAction);
    if (mWalk != nullptr) mHost->moveToPlayer(*mWalk, mBreakCrystal);
    if (mEscape != nullptr) mHost->moveFromPlayer(*mEscape, mBreakCrystal);
    if (mStep > 0 && MR::isGreaterEqualStep(this, mStep)) kill();
}

DinoBattleState::DinoBattleState(DinoPackunBaby* pHost, bool isFirst)
    : ActorStateBase<DinoPackunBaby>(isFirst ? "Battle1st" : "Battle2nd", pHost), mIsFirst(isFirst), mAttackSuccess(false), mWanderFind(0), mJumpTime(0),
      mLandToChase(0), mLandToNext(0), mDownToDeath(0) {
    mIsDead = true;
}

void DinoBattleState::addWalk(const char* pWalk, const Nerve* pNerve, const char* pName) {
    MR::initActorState(this, new DinoWalkState(mHost, pWalk), pNerve, pName);
}

// 0x800B8F40
void DinoBattleState::init() {
    initNerve(mIsFirst ? BATTLE_NERVE(Wander) : BATTLE_NERVE(Chase));
    MR::initActorStateKeeper(this, 24);
    if (mIsFirst) {
        addWalk("Wander", BATTLE_NERVE(Wander), "Wander");
        addWalk("Search", BATTLE_NERVE(Search), "Search");
    }
    addWalk("Notice", BATTLE_NERVE(Notice), "Notice");
    if (mIsFirst) {
        addWalk("Chase1st", BATTLE_NERVE(Chase), "Chase");
        addWalk("AttackJumpSign1st", BATTLE_NERVE(AttackJumpSign), "AttackJumpSign");
        addWalk("AttackJump1st", BATTLE_NERVE(AttackJump), "AttackJump");
        addWalk("AttackJumpLand1st", BATTLE_NERVE(AttackJumpLand), "AttackJumpLand");
    } else {
        addWalk("Chase2nd", BATTLE_NERVE(Chase), "Chase");
        addWalk("AttackJumpSign2nd", BATTLE_NERVE(AttackJumpSign), "AttackJumpSign");
        addWalk("AttackJump2nd", BATTLE_NERVE(AttackJump), "AttackJump");
        addWalk("AttackJumpLand2nd", BATTLE_NERVE(AttackJumpLand), "AttackJumpLand");
        addWalk("Attack2ndJumpSign2nd", BATTLE_NERVE(Attack2ndJumpSign), "Attack2ndJumpSign");
        addWalk("AttackJump2nd", BATTLE_NERVE(Attack2ndJump), "Attack2ndJump");
        addWalk("AttackJumpLand2nd", BATTLE_NERVE(Attack2ndJumpLand), "Attack2ndJumpLand");
    }
    addWalk("AttackSuccess", BATTLE_NERVE(AttackSuccess), "AttackSuccess");
    addWalk("DamageShell", BATTLE_NERVE(DamageShell), "DamageShell");
    addWalk("DamageShellLand", BATTLE_NERVE(DamageShellLand), "DamageShellLand");
    addWalk(mIsFirst ? "EscapeStart1st" : "EscapeStart2nd", BATTLE_NERVE(EscapeStart), "EscapeStart");
    addWalk("EscapeLand", BATTLE_NERVE(EscapeLand), "EscapeLand");
    addWalk(mIsFirst ? "Escape1st" : "Escape2nd", BATTLE_NERVE(Escape), "Escape");
    addWalk("EscapeTurnStart", BATTLE_NERVE(EscapeTurnStart), "EscapeTurnStart");
    addWalk("EscapeTurn", BATTLE_NERVE(EscapeTurn), "EscapeTurn");
    addWalk("Down", BATTLE_NERVE(Down), "Down");
    addWalk("DownLand", BATTLE_NERVE(DownLand), "DownLand");

    const JMapInfo* p = MR::tryCreateCsvParser(mHost, "ActorParam.bcsv");
    mWanderFind = readStep(p, RowWanderFind);
    mJumpTime = readStep(p, mIsFirst ? RowJump1 : RowJump2);
    mJumpSpeed = readJump(p, mIsFirst ? RowJumpSpeed1 : RowJumpSpeed2);
    mLandToChase = readStep(p, mIsFirst ? RowLand1 : RowLand2);
    mLandToNext = readStep(p, RowLandNext2);
    mDownToDeath = readStep(p, RowDownDeath2);
    mShellDamage = readJump(p, RowShellDamage);
    mEscapeJump = readJump(p, RowEscapeJump);
    mDownJump = readJump(p, RowDown);
    mWanderSight = readSight(p, RowWanderSight);
    mChaseSight = readSight(p, RowChaseSight);
    mEscapeSight = readSight(p, RowEscapeSight);
    std::fprintf(stderr, "[diag-boss] params %d %d %.0f %.0f %d %.0f\n", mWanderFind, mJumpTime, mJumpSpeed.h, mJumpSpeed.v, mLandToChase, mWanderSight.dist);
}

// 0x800B9650
void DinoBattleState::appear() {
    mIsDead = false;
    if (mIsFirst) {
        MR::startAction(mHost, "WanderNoInterpole");
        setNerve(BATTLE_NERVE(Wander));
    } else {
        MR::startAction(mHost, "ChaseNoInterpole");
        setNerve(BATTLE_NERVE(Chase));
    }
}

// 0x800BA610
void DinoBattleState::control() {
    if (mIsFirst || !MR::isRegisteredEffect(mHost, "AngrySmoke")) return;
    if (isNerve(BATTLE_NERVE(Notice)) || isNerve(BATTLE_NERVE(Chase)) || isNerve(BATTLE_NERVE(Wander))) {
        if (!MR::isEffectValid(mHost, "AngrySmoke")) MR::emitEffect(mHost, "AngrySmoke");
    } else {
        MR::tryDeleteEffect(mHost, "AngrySmoke");
    }
}

// 0x800B96D0
void DinoBattleState::exeWander() {
    BOSS_LOG("Wander");
    const bool dead = MR::updateActorState(this);
    if (MR::isStep(this, 20)) AudG2ActionSound(mHost, "WanderVoice");
    if (MR::isGreaterEqualStep(this, mWanderFind) && mHost->isPlayerInSight(mWanderSight)) {
        setNerve(BATTLE_NERVE(Notice));
    } else if (dead) {
        setNerve(BATTLE_NERVE(Search));
    }
}

// 0x800B97F0
void DinoBattleState::exeSearch() {
    BOSS_LOG("Search");
    const bool dead = MR::updateActorState(this);
    if (mHost->isPlayerInSight(mWanderSight)) {
        setNerve(BATTLE_NERVE(Notice));
    } else if (dead) {
        setNerve(BATTLE_NERVE(Wander));
    }
}

// 0x800B9860
void DinoBattleState::exeNotice() {
    BOSS_LOG("Notice");
    MR::updateActorState(this);
    if (MR::isActionEnd(mHost)) setNerve(BATTLE_NERVE(Chase));
}

// 0x800B98B0
void DinoBattleState::exeChase() {
    BOSS_LOG("Chase");
    const bool dead = MR::updateActorState(this);
    if (MR::isStep(this, 3)) AudG2ActionSound(mHost, "ChaseVoice");
    if (mHost->isPlayerInSight(mChaseSight)) {
        if (MR::isGreaterEqualStep(this, mJumpTime)) setNerve(BATTLE_NERVE(AttackJumpSign));
    } else if (dead) {
        setNerve(BATTLE_NERVE(AttackJumpSign));
    }
}

// 0x800B9970
void DinoBattleState::exeJumpSign() {
    BOSS_LOG("JumpSign");
    if (MR::updateActorState(this)) {
        setNerve(isNerve(BATTLE_NERVE(Attack2ndJumpSign)) ? BATTLE_NERVE(Attack2ndJump) : BATTLE_NERVE(AttackJump));
    }
}

// 0x800B82E0
bool DinoBattleState::landedAfterJump() {
    bool hit = false;
    if (MR::isBinded(mHost) && MR::sendMsgEnemyAttackToBindedSensor(mHost, mHost->getSensor("Body"))) hit = true;
    MR::updateActorState(this);
    return !hit && MR::isOnGround(mHost);
}

// 0x800B99E0
void DinoBattleState::exeJump() {
    BOSS_LOG("Jump");
    if (MR::isFirstStep(this)) mHost->jumpWith(mJumpSpeed);
    if (landedAfterJump()) {
        mHost->hitReaction(nullptr, 0, nullptr, nullptr);
        if (mAttackSuccess) {
            setNerve(BATTLE_NERVE(AttackSuccess));
        } else {
            setNerve(isNerve(BATTLE_NERVE(Attack2ndJump)) ? BATTLE_NERVE(Attack2ndJumpLand) : BATTLE_NERVE(AttackJumpLand));
        }
    }
}

// 0x800B9AA0
void DinoBattleState::exeLand() {
    BOSS_LOG("Land");
    if (MR::isFirstStep(this)) AudG2ActionSound(mHost, "ChaseLand");
    const bool dead = MR::updateActorState(this);
    if (!mIsFirst && !isNerve(BATTLE_NERVE(Attack2ndJumpLand)) && MR::isGreaterEqualStep(this, mLandToNext)) {
        setNerve(BATTLE_NERVE(Attack2ndJumpSign));
    } else if (MR::isGreaterEqualStep(this, mLandToChase) && mHost->isPlayerInSight(mWanderSight)) {
        setNerve(BATTLE_NERVE(Notice));
    } else if (dead) {
        setNerve(mIsFirst ? BATTLE_NERVE(Wander) : BATTLE_NERVE(Chase));
    }
}

// 0x800B9B90
void DinoBattleState::exeAttackSuccess() {
    BOSS_LOG("AttackSuccess");
    if (MR::isFirstStep(this)) mAttackSuccess = false;
    if (MR::updateActorState(this)) setNerve(mIsFirst ? BATTLE_NERVE(Wander) : BATTLE_NERVE(Chase));
}

// 0x800BAA10
void DinoBattleState::exeDamageShell() {
    BOSS_LOG("DamageShell");
    if (landedAfterJump()) setNerve(BATTLE_NERVE(DamageShellLand));
}

// 0x800B9C10
void DinoBattleState::exeDamageShellLand() {
    BOSS_LOG("DamageShellLand");
    MR::updateActorState(this);
    if (MR::isActionEnd(mHost)) setNerve(BATTLE_NERVE(Notice));
}

// 0x800B9C60
void DinoBattleState::exeEscapeStart() {
    BOSS_LOG("EscapeStart");
    if (MR::isFirstStep(this)) MR::onSwitchB(mHost);
    if (landedAfterJump()) setNerve(BATTLE_NERVE(EscapeLand));
}

// 0x800B9CC0
void DinoBattleState::exeEscapeLand() {
    BOSS_LOG("EscapeLand");
    MR::updateActorState(this);
    if (MR::isActionEnd(mHost)) setNerve(BATTLE_NERVE(Escape));
}

// 0x800B9D10
void DinoBattleState::exeEscape() {
    BOSS_LOG("Escape");
    MR::updateActorState(this);
    if (mHost->isPlayerInSight(mEscapeSight)) setNerve(BATTLE_NERVE(EscapeTurnStart));
}

// 0x800B9D60
void DinoBattleState::exeEscapeTurnStart() {
    BOSS_LOG("EscapeTurnStart");
    if (MR::isLessEqualStep(this, 30)) MR::turnDirectionFromPlayerDegree(mHost, &mHost->mFront, 6.0f);
    MR::updateActorState(this);
    if (MR::isActionEnd(mHost)) setNerve(BATTLE_NERVE(EscapeTurn));
}

// 0x800BA970
void DinoBattleState::exeEscapeTurn() {
    BOSS_LOG("EscapeTurn");
    if (MR::updateActorState(this)) setNerve(BATTLE_NERVE(Escape));
}

// 0x800B9DD0
void DinoBattleState::exeDown() {
    BOSS_LOG("Down");
    if (MR::isFirstStep(this)) mHost->jumpWith(mDownJump);
    if (!mIsFirst) MR::stopStageBGM(0);  // 0x800B9DD0
    // Le moteur G1 annule la vitesse de chute dans la marche : le rebond se teste avant.
    const bool landed = !MR::isFirstStep(this) && MR::reboundVelocityFromCollision(mHost, 0.0f, 3.0f, 1.0f);
    MR::updateActorState(this);
    if (!mIsFirst && MR::isGreaterEqualStep(this, mDownToDeath)) {
        MR::zeroVelocity(mHost);
        kill();
        return;
    }
    if (MR::isBinded(mHost) && MR::sendMsgEnemyAttackToBindedSensor(mHost, mHost->getSensor("Body"))) return;
    if (landed) {
        mHost->hitReaction(nullptr, 0, nullptr, nullptr);
        MR::zeroVelocity(mHost);
        setNerve(BATTLE_NERVE(DownLand));
    }
}

// 0x800B9F00
void DinoBattleState::exeDownLand() {
    BOSS_LOG("DownLand");
    if (MR::isFirstStep(this)) mHost->startPetal("DownLand", "DinoPackunBabyPetalMat1_v");
    MR::updateActorState(this);
    if (MR::isActionEnd(mHost)) {
        mHost->mPetal->makeActorDead();
        kill();
    }
}

// 0x800B9F70
void DinoBattleState::attackSensor(HitSensor* pOwn, HitSensor* pOther) {
    const bool attacking = isNerve(BATTLE_NERVE(Chase)) || isNerve(BATTLE_NERVE(Notice)) || isNerve(BATTLE_NERVE(AttackJumpSign)) || isNerve(BATTLE_NERVE(AttackJump)) ||
                           isNerve(BATTLE_NERVE(Attack2ndJumpSign)) || isNerve(BATTLE_NERVE(Attack2ndJump)) || isNerve(BATTLE_NERVE(AttackJumpLand)) ||
                           isNerve(BATTLE_NERVE(DamageShellLand));
    if (attacking && MR::isSensorPlayerOrRide(pOther) && MR::isSensorEnemyAttack(pOwn) && MR::sendMsgEnemyAttackStrong(pOther, pOwn)) {
        MR::zeroVelocity(mHost);
        if (isNerve(BATTLE_NERVE(AttackJump)) || isNerve(BATTLE_NERVE(Attack2ndJump))) {
            mAttackSuccess = true;
        } else {
            setNerve(BATTLE_NERVE(AttackSuccess));
        }
        return;
    }
    if (MR::isSensorEnemyAttack(pOwn) && MR::isSensorMapObj(pOther)) MR::sendMsgEnemyAttack(pOther, pOwn);
    if ((pOwn == mHost->getSensor("Body") || pOwn == mHost->getSensor("HeadAttack") || pOwn == mHost->getSensor("LegL") || pOwn == mHost->getSensor("LegR")) &&
        !MR::isPlayerHipDropFalling()) {
        MR::sendMsgPush(pOther, pOwn);
    }
}

// 0x800BA180
bool DinoBattleState::receiveMsgPlayerAttack(u32 msg, HitSensor* pOther, HitSensor* pOwn) {
    if (MR::isMsgStarPieceAttack(msg)) {
        MR::zeroVelocity(mHost);
        mHost->mScaleCtrl->startHitReaction();
        return true;
    }
    if (isNerve(BATTLE_NERVE(EscapeStart)) || isNerve(BATTLE_NERVE(DamageShell)) || isNerve(BATTLE_NERVE(Down))) return false;

    const bool spin = MR::isMsgPlayerSpinAttack(msg);
    const bool hip = MR::isMsgPlayerHipDrop(msg);
    const bool inFront = mHost->isPlayerInFront();
    const bool escaping = isNerve(BATTLE_NERVE(EscapeLand)) || isNerve(BATTLE_NERVE(Escape)) || isNerve(BATTLE_NERVE(EscapeTurnStart)) || isNerve(BATTLE_NERVE(EscapeTurn));

    if (((spin && !inFront) || hip) && escaping && pOwn == mHost->getSensor("Body")) {
        std::fprintf(stderr, "[diag-boss] coup au corps, a terre\n");
        mHost->hitReaction("HitBare", 20, pOther, pOwn);
        setNerve(BATTLE_NERVE(Down));
        return true;
    }

    if (spin && !inFront) {
        if (mHost->breakShell(mHost->mShellLeft, "ShellLeft", pOwn) || mHost->breakShell(mHost->mShellRight, "ShellRight", pOwn) ||
            mHost->breakShell(mHost->mShellHip, "ShellHip", pOwn)) {
            if (!mHost->isAllShellDead()) {
                std::fprintf(stderr, "[diag-boss] carapace cassee\n");
                mHost->hitReaction("Hit", 15, pOther, pOwn);
                MR::setVelocitySeparateHV(mHost, pOther, pOwn, mShellDamage.h, mShellDamage.v);
                setNerve(BATTLE_NERVE(DamageShell));
            } else {
                std::fprintf(stderr, "[diag-boss] toutes les carapaces cassees\n");
                mHost->breakAllShell();
                mHost->hitReaction("Hit", 15, pOther, pOwn);
                MR::setVelocitySeparateHV(mHost, pOther, pOwn, mEscapeJump.h, mEscapeJump.v);
                setNerve(BATTLE_NERVE(EscapeStart));
            }
            return true;
        }
        const bool bare = (pOwn == mHost->getSensor("BodyLeft") && MR::isDead(mHost->mShellLeft)) || (pOwn == mHost->getSensor("BodyRight") && MR::isDead(mHost->mShellRight)) ||
                          (pOwn == mHost->getSensor("BodyHip") && MR::isDead(mHost->mShellHip));
        if (bare && !escaping && !isNerve(BATTLE_NERVE(DownLand)) && !mHost->isAllShellAlive()) {
            std::fprintf(stderr, "[diag-boss] peau touchee\n");
            mHost->breakAllShell();
            MR::setVelocitySeparateHV(mHost, pOther, pOwn, mEscapeJump.h, mEscapeJump.v);
            mHost->hitReaction("HitBareAndShell", 15, pOther, pOwn);
            setNerve(BATTLE_NERVE(EscapeStart));
            return true;
        }
    }

    if (hip && mHost->isShellSensor(pOwn) && mHost->breakAllShell()) {
        std::fprintf(stderr, "[diag-boss] carapaces cassees par rodeo\n");
        MR::setVelocitySeparateHV(mHost, pOther, pOwn, mEscapeJump.h, mEscapeJump.v);
        mHost->hitReaction("Hit", 15, pOther, pOwn);
        setNerve(BATTLE_NERVE(EscapeStart));
        return true;
    }
    return false;
}

DinoPackunBaby::DinoPackunBaby(const char* pName)
    : LiveActor(pName), mFront(0.0f, 0.0f, 1.0f), mBattle1st(nullptr), mBattle2nd(nullptr), mShellLeft(nullptr), mShellRight(nullptr), mShellHip(nullptr), mShellCenter(nullptr),
      mShellTail(nullptr), mScaleCtrl(nullptr), mPetal(nullptr), mEgg(nullptr), mDemoEgg(nullptr), mDemoPos(0.0f, 0.0f, 0.0f), mDemoFront(0.0f, 0.0f, 1.0f), mLastPos(0.0f, 0.0f, 0.0f), mCameraInfo(nullptr), mScenePlaying(false), mAutoBehind(false), mAutoStep(0) {
}

// 0x800B7980
void DinoPackunBaby::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    initModelManagerWithAnm("DinoPackunBaby", nullptr, false);
    MR::connectToSceneEnemy(this);
    MR::initLightCtrl(this);
    initBinder(100.0f, 100.0f, 0);
    initEffectKeeper(0, nullptr, false);
    initSound(14, false);
    MR::onCalcGravity(this);
    // Le jeu attend d'etre a l'ecran ; sans la scene d'intro, le combat doit demarrer meme hors champ.
    MR::invalidateClipping(this);
    MR::needStageSwitchReadA(this, rIter);
    MR::needStageSwitchWriteB(this, rIter);
    MR::calcFrontVec(&mFront, this);
    mCameraInfo = new ActorCameraInfo(rIter);
    MR::initAnimCamera(this, mCameraInfo, "DemoBattleStart");
    MR::initAnimCamera(this, mCameraInfo, "DemoPowerUp");
    MR::initAnimCamera(this, mCameraInfo, "DemoDeath");

    // InitSensor.bcsv, dans l'ordre de la table.
    initHitSensor(13);
    MR::addHitSensorMapObj(this, "Message", 0, 0.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorAtJointEnemy(this, "Body", "Shell", 8, 200.0f, TVec3f(0.0f, -10.0f, -10.0f));
    MR::addHitSensorAtJointMapObj(this, "BodyLeft", "Shell", 8, 180.0f, TVec3f(100.0f, 0.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "BodyRight", "Shell", 8, 180.0f, TVec3f(-100.0f, 0.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "BodyHip", "Shell", 8, 130.0f, TVec3f(0.0f, -160.0f, 30.0f));
    MR::addHitSensorEnemyAttack(this, "BodyAttack", 8, 150.0f, TVec3f(0.0f, 150.0f, -100.0f));
    MR::addHitSensorAtJointEnemyAttack(this, "HeadAttack", "Head", 8, 200.0f, TVec3f(250.0f, 0.0f, -50.0f));
    MR::addHitSensorAtJointMapObj(this, "ShellLeft", "Shell", 8, 180.0f, TVec3f(80.0f, 10.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "ShellRight", "Shell", 8, 180.0f, TVec3f(-80.0f, 10.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "ShellHip", "Shell", 8, 200.0f, TVec3f(0.0f, -100.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "ShellCenter", "Shell", 8, 180.0f, TVec3f(0.0f, 0.0f, -100.0f));
    MR::addHitSensorAtJointEnemySimple(this, "LegL", "FootL1", 8, 80.0f, TVec3f(0.0f, 0.0f, 0.0f));
    MR::addHitSensorAtJointMapObj(this, "LegR", "FootR1", 8, 80.0f, TVec3f(0.0f, 0.0f, 0.0f));

    MR::initShadowFromCSV(this, "Shadow");
    MR::declareCameraRegisterVec(this, 0, &mPosition);

    initNerve(BOSS_NERVE(WaitPlayer));
    mBattle1st = new DinoBattleState(this, true);
    mBattle2nd = new DinoBattleState(this, false);
    mBattle1st->init();
    mBattle2nd->init();

    mShellLeft = new DinoShell(this, "\203\126\203\106\203\213", "DinoPackunBabyShellLeft", "PosShellLeft");
    mShellLeft->initWithoutIter();
    mShellRight = new DinoShell(this, "\203\126\203\106\203\213", "DinoPackunBabyShellRight", "PosShellRight");
    mShellRight->initWithoutIter();
    mShellHip = new DinoShell(this, "\203\126\203\106\203\213", "DinoPackunBabyShellHip", "PosShellHip");
    mShellHip->initWithoutIter();
    mShellCenter = new DinoShell(this, "\203\126\203\106\203\213", "DinoPackunBabyShellCenter", "PosShellCenter");
    mShellCenter->initWithoutIter();
    mShellTail = MR::createPartsModelEnemy(this, "\220\113\224\366", "DinoPackunBabyShellTail", MR::getJointMtx(this, "Shell"));
    mShellTail->makeActorDead();
    mPetal = MR::createModelObjEnemy("\211\324\202\321\202\347", "DinoPackunBabyPetal", getBaseMtx());
    mPetal->makeActorDead();
    mEgg = MR::createModelObjMapObj("\227\221", "DinoPackunBabyEgg", getBaseMtx());
    mDemoEgg = MR::createModelObjEnemy("\203\146\203\202\227\160\227\221", "DinoPackunBabyShellDemo", getBaseMtx());
    mDemoEgg->makeActorDead();
    // GeneralPos de la carte : le boss est placé sur son point de démo, Mario à (-44.82,-943.66,1015.96) de lui.
    mDemoPos.set(mPosition);
    mDemoFront.set(mFront);

    mScaleCtrl = new AnimScaleController(new AnimScaleParam());
    MR::hideModel(this);
    MR::declarePowerStar(this);
    std::fprintf(stderr, "[diag-boss] pret, etoile declaree par %s\n", mName);
    makeActorAppeared();
}

// initEventSystemAfterPlacement cache l'étoile de la mission : rien à faire ici, sinon vérifier son état.
void DinoPackunBaby::initAfterPlacement() {
    PowerStar* star = PowerStarFunction::findPowerStar(MR::getCurrentScenarioNo());
    std::fprintf(stderr, "[diag-boss] scenario %d etoile %p\n", MR::getCurrentScenarioNo(), star);
    if (star == nullptr) return;
    std::fprintf(stderr, "[diag-boss] etoile mIsInDemo=%d morte=%d\n", int(star->mIsInDemo), int(MR::isDead(star)));
}

// Essai sans manette : PETARI_DIAG_BOSS_AUTO simule un coup toutes les 240 images.
void DinoPackunBaby::autoTest() {
    DinoBattleState* state = isNerve(BOSS_NERVE(Battle1st)) ? mBattle1st : isNerve(BOSS_NERVE(Battle2nd)) ? mBattle2nd : nullptr;
    if (state == nullptr || ++mAutoStep % 240 != 0) return;
    mAutoBehind = true;
    const char* targets[] = {"ShellLeft", "ShellRight", "ShellHip"};
    bool done = false;
    for (s32 i = 0; i < 3 && !done; i++) {
        if (!MR::isDead(i == 0 ? mShellLeft : i == 1 ? mShellRight : mShellHip)) {
            done = state->receiveMsgPlayerAttack(ACTMES_PLAYER_PUNCH, getSensor("Body"), getSensor(targets[i]));
        }
    }
    if (!done) state->receiveMsgPlayerAttack(ACTMES_PLAYER_PUNCH, getSensor("BodyLeft"), getSensor("Body"));
    mAutoBehind = false;
    std::fprintf(stderr, "[diag-boss] auto coup, reussi=%d pos=%.0f,%.0f,%.0f sol=%d\n", int(done), mPosition.x, mPosition.y, mPosition.z, int(MR::isOnGround(this)));
}

void DinoPackunBaby::control() {
    static const bool autoTestOn = std::getenv("PETARI_DIAG_BOSS_AUTO") != nullptr;
    if (autoTestOn) {
        autoTest();
        if (isNerve(BOSS_NERVE(Battle1st)) || isNerve(BOSS_NERVE(Battle2nd))) MR::setPlayerPos(TVec3f(mPosition.x - mFront.x * 800.0f - mGravity.x * 250.0f, mPosition.y - mFront.y * 800.0f - mGravity.y * 250.0f, mPosition.z - mFront.z * 800.0f - mGravity.z * 250.0f));
    }
    const f32 moved = mPosition.distance(mLastPos);
    if (moved > 60.0f && !isNerve(BOSS_NERVE(WaitPlayer))) std::fprintf(stderr, "[diag-saut] %.0f unites depuis %.0f,%.0f,%.0f vers %.0f,%.0f,%.0f step=%d\n", moved, mLastPos.x, mLastPos.y, mLastPos.z, mPosition.x, mPosition.y, mPosition.z, getNerveStep());
    mLastPos.set(mPosition);
    static s32 trace = 0;
    if (autoTestOn && trace % 120 == 0) {
        TVec3f joint;
        MR::copyJointPos(this, "Shell", &joint);
        std::fprintf(stderr, "[diag-shell] joint=%.0f,%.0f,%.0f gauche=%.0f,%.0f,%.0f mort=%d droite=%.0f,%.0f,%.0f mort=%d hanche mort=%d centre=%.0f,%.0f,%.0f mort=%d cache=%d\n", joint.x, joint.y, joint.z, mShellLeft->mPosition.x, mShellLeft->mPosition.y, mShellLeft->mPosition.z, int(MR::isDead(mShellLeft)), mShellRight->mPosition.x, mShellRight->mPosition.y, mShellRight->mPosition.z, int(MR::isDead(mShellRight)), int(MR::isDead(mShellHip)), mShellCenter->mPosition.x, mShellCenter->mPosition.y, mShellCenter->mPosition.z, int(MR::isDead(mShellCenter)), int(MR::isHiddenModel(mShellCenter)));
    }
    if (++trace % 300 == 0) std::fprintf(stderr, "[diag-boss] t=%d pos=%.0f,%.0f,%.0f vit=%.1f,%.1f,%.1f sol=%d step=%d\n", trace, mPosition.x, mPosition.y, mPosition.z, mVelocity.x, mVelocity.y, mVelocity.z, int(MR::isOnGround(this)), getNerveStep());
    mScaleCtrl->update();
    mScale.set(mScaleCtrl->_C);
    mShellLeft->updateBreak();
    mShellRight->updateBreak();
    mShellHip->updateBreak();
    mShellCenter->updateBreak();
}

// 0x800B84C0
void DinoPackunBaby::startShellAction(const char* pAction) {
    MR::startAction(mShellLeft, pAction);
    MR::startAction(mShellRight, pAction);
    MR::startAction(mShellHip, pAction);
    MR::startAction(mShellCenter, pAction);
}

// 0x800B8B10, 0x800B8B70
void DinoPackunBaby::startPetal(const char* pAction, const char* pMaterial) {
    mPetal->makeActorAppeared();
    MR::startAction(mPetal, pAction);
    MR::hideMaterial(this, pMaterial);
}

void DinoPackunBaby::calcAndSetBaseMtx() {
    TVec3f up;
    up.set(-mGravity.x, -mGravity.y, -mGravity.z);
    TPos3f mtx;
    MR::makeMtxUpFrontPos(&mtx, up, mFront, mPosition);
    MR::setBaseTRMtx(this, mtx);
    MR::setBaseScale(this, mScale);
}

// 0x800B7EC0
void DinoPackunBaby::attackSensor(HitSensor* pOwn, HitSensor* pOther) {
    if (isNerve(BOSS_NERVE(Battle1st))) mBattle1st->attackSensor(pOwn, pOther);
    if (isNerve(BOSS_NERVE(Battle2nd))) mBattle2nd->attackSensor(pOwn, pOther);
}

// 0x800B7F40
bool DinoPackunBaby::receiveMsgPlayerAttack(u32 msg, HitSensor* pOther, HitSensor* pOwn) {
    if (isNerve(BOSS_NERVE(Battle1st))) return mBattle1st->receiveMsgPlayerAttack(msg, pOther, pOwn);
    if (isNerve(BOSS_NERVE(Battle2nd))) return mBattle2nd->receiveMsgPlayerAttack(msg, pOther, pOwn);
    return false;
}

// Table ActorHitReactionCtrl.bcsv, sans la vibration ni le son.
void DinoPackunBaby::hitReaction(const char* pEffect, s32 stop, HitSensor* pOther, HitSensor* pOwn) {
    if (pEffect != nullptr) AudG2ActionSound(this, pEffect[3] == 0 ? "DamageShellHit" : "DamageBody");  // ActorHitReactionCtrl.bcsv, SoundName
    if (pEffect != nullptr && MR::isRegisteredEffect(this, pEffect)) {
        MR::emitEffectHitBetweenSensors(this, pOther, pOwn, 0.0f, pEffect);
    }
    if (stop > 0) MR::stopSceneForDefaultHit(stop);
}

// 0x800B81E0
void DinoPackunBaby::moveToPlayer(const ParamMove& rParam, bool breakCrystal) {
    MR::moveAndTurnToPlayer(this, &mFront, rParam.speed, rParam.gravity, rParam.friction, rParam.turn);
    if (breakCrystal) MR::sendMsgEnemyAttackToBindedSensor(this, getSensor("Message"));
}

// 0x800B8260
void DinoPackunBaby::moveFromPlayer(const ParamMove& rParam, bool breakCrystal) {
    MR::escapeFromPlayer(this, &mFront, rParam.speed, rParam.gravity, rParam.friction, rParam.turn);
    if (breakCrystal) MR::sendMsgEnemyAttackToBindedSensor(this, getSensor("Message"));
}

// 0x800B8370
bool DinoPackunBaby::isPlayerInSight(const ParamSight& rSight) const {
    return MR::isInSightFanPlayer(this, mFront, rSight.dist, rSight.h, rSight.v);
}

// 0x800B8390
bool DinoPackunBaby::isPlayerInFront() const {
    if (mAutoBehind) return false;
    TVec3f dir(*MR::getPlayerPos());
    dir.sub(mPosition);
    MR::normalizeOrZero(&dir);
    return dir.dot(mFront) > 0.0f;
}

// 0x800127A0
void DinoPackunBaby::jumpWith(const ParamJump& rJump) {
    mVelocity.set(mFront.x * rJump.h - mGravity.x * rJump.v, mFront.y * rJump.h - mGravity.y * rJump.v, mFront.z * rJump.h - mGravity.z * rJump.v);
}

// 0x800B8520, 0x800B85C0, 0x800B8660
bool DinoPackunBaby::breakShell(DinoShell* pShell, const char* pSensor, HitSensor* pOwn) {
    if (MR::isDead(pShell)) return false;
    if (pOwn != nullptr && pOwn != getSensor(pSensor)) return false;
    pShell->kill();
    if (pShell == mShellHip) mShellTail->makeActorAppeared();
    MR::invalidateHitSensor(this, pSensor);
    return true;
}

// 0x800B8720
bool DinoPackunBaby::breakAllShell() {
    const bool left = breakShell(mShellLeft, "ShellLeft", nullptr);
    const bool right = breakShell(mShellRight, "ShellRight", nullptr);
    const bool hip = breakShell(mShellHip, "ShellHip", nullptr);
    mShellTail->kill();
    if (!MR::isDead(mShellCenter)) mShellCenter->kill();
    return left || right || hip;
}

// 0x800B8890
void DinoPackunBaby::restoreShell() {
    mShellLeft->makeActorAppeared();
    mShellRight->makeActorAppeared();
    mShellHip->makeActorAppeared();
    mShellCenter->makeActorAppeared();
    mShellTail->makeActorDead();
    MR::validateHitSensor(this, "ShellLeft");
    MR::validateHitSensor(this, "ShellRight");
    MR::validateHitSensor(this, "ShellHip");
}

// 0x800B8A60
bool DinoPackunBaby::isShellSensor(HitSensor* pSensor) {
    return pSensor == getSensor("ShellLeft") || pSensor == getSensor("ShellRight") || pSensor == getSensor("ShellHip") || pSensor == getSensor("ShellCenter");
}

// 0x800B8950
bool DinoPackunBaby::isAllShellAlive() const {
    return !MR::isDead(mShellLeft) && !MR::isDead(mShellRight) && !MR::isDead(mShellHip);
}

// 0x800B89F0
bool DinoPackunBaby::isAllShellDead() const {
    return MR::isDead(mShellLeft) && MR::isDead(mShellRight) && MR::isDead(mShellHip);
}

// 0x800B8190
void DinoPackunBaby::exeWaitPlayer() {
    static const bool autoTestOn = std::getenv("PETARI_DIAG_BOSS_AUTO") != nullptr;
    if (MR::isOnSwitchA(this) || (autoTestOn && MR::isGreaterStep(this, 500))) {
        std::fprintf(stderr, "[diag-boss] switch A, debut du combat\n");
        MR::invalidateClipping(this);
        setNerve(BOSS_NERVE(DemoBattleStart));
    }
}

// 0x800B8C40 : démo, boss remis sur son point, caméra animée. La coupe de caméra masque le replacement.
bool DinoPackunBaby::startScene(const char* pName, bool puppet) {
    if (!(puppet ? MR::tryStartDemoMarioPuppetable(this, pName) : MR::tryStartDemo(this, pName))) return false;
    std::fprintf(stderr, "[diag-boss] scene %s, demo acceptee apres %d images\n", pName, getNerveStep());
    mScenePlaying = true;
    MR::zeroVelocity(this);
    mPosition.set(mDemoPos);
    mFront.set(mDemoFront);
    MR::startAnimCameraTargetSelf(this, mCameraInfo, pName, 0, 1.0f);
    MR::requestMovementOn(mDemoEgg);
    MR::requestMovementOn(mPetal);
    MR::requestMovementOn(mShellLeft);
    MR::requestMovementOn(mShellRight);
    MR::requestMovementOn(mShellHip);
    MR::requestMovementOn(mShellCenter);
    MR::requestMovementOn(mShellLeft->mBreak);
    MR::requestMovementOn(mShellRight->mBreak);
    MR::requestMovementOn(mShellHip->mBreak);
    MR::requestMovementOn(mShellCenter->mBreak);
    MR::startAction(this, pName);
    return true;
}

// 0x800B8D20
void DinoPackunBaby::endScene(const char* pName) {
    std::fprintf(stderr, "[diag-boss] fin %s step=%d\n", pName, getNerveStep());
    mScenePlaying = false;
    MR::endDemo(this, pName);
    MR::endAnimCamera(this, mCameraInfo, pName, 0, true);
}

bool DinoPackunBaby::isSceneEnd() const {
    return MR::isGreaterStep(this, 1) && (MR::isActionEnd(this) || MR::isGreaterStep(this, 900));
}

// 0x800B7CB0, 0x800BAC80, 0x800BAD20 : éclosion, Mario tombe sur l'œuf.
void DinoPackunBaby::exeDemoBattleStart() {
    if (!mScenePlaying) {
        if (!startScene("DemoBattleStart", true)) return;
        MR::stopStageBGM(0);  // 0x800B7CB0
        setNerve(BOSS_NERVE(DemoBattleStart));
        mEgg->makeActorDead();
        MR::showModel(this);
        MR::calcGravity(this);
        if (std::getenv("PETARI_BOSS_DEMO_ANCIEN")) MR::setPlayerPos(mDemoPos);
        else MR::setPlayerPos("\203\170\203\162\201\133\203\146\203\102\203\155\203\160\203\142\203\116\203\223\203\146\203\202\210\312\222\165");  // 0x800B8C40, demo marionnette
        std::fprintf(stderr, "[boss-demo] eclosion : Mario pose (%s)\n", std::getenv("PETARI_BOSS_DEMO_ANCIEN") ? "ancien" : "point nomme");
        MR::startBckPlayer("DemoBattleStartDinoPackunBaby", static_cast<const char*>(nullptr));
        mDemoEgg->makeActorAppeared();
        MR::startAction(mDemoEgg, "DemoBattleStart");
        startShellAction("DemoBattleStart");
        return;
    }
    if (isSceneEnd()) {
        endScene("DemoBattleStart");
        mDemoEgg->makeActorDead();
        startShellAction("Wait");
        if (std::getenv("PETARI_BOSS_DEMO_ANCIEN")) MR::setPlayerPosAndWait(TVec3f(mDemoPos.x - 44.82f, mDemoPos.y - 943.66f, mDemoPos.z + 1015.96f));
        else MR::setPlayerPos("\203\166\203\214\203\103\203\204\201\133\203\146\203\202\210\312\222\165\201\151\203\170\203\162\201\133\203\146\203\102\203\155\203\160\203\142\203\116\203\223\220\355\201\152");  // 0x800BAD20, fin de demo
        setNerve(BOSS_NERVE(Battle1st));
    }
}

// 0x800B8130
void DinoPackunBaby::exeBattle1st() {
    if (MR::updateActorState(this, mBattle1st)) setNerve(BOSS_NERVE(DemoPowerUp));
}

// 0x800B7D10, 0x800BAD20 : transformation, la coquille se reconstruit à l'image 40.
void DinoPackunBaby::exeDemoPowerUp() {
    if (!mScenePlaying) {
        if (!startScene("DemoPowerUp", false)) return;
        setNerve(BOSS_NERVE(DemoPowerUp));
        MR::offSwitchB(this);
        if (std::getenv("PETARI_BOSS_DEMO_ANCIEN")) MR::setPlayerPos(TVec3f(mDemoPos.x - 44.82f, mDemoPos.y - 943.66f, mDemoPos.z + 1015.96f));
        else MR::setPlayerPos("\203\166\203\214\203\103\203\204\201\133\203\146\203\202\210\312\222\165\201\151\203\170\203\162\201\133\203\146\203\102\203\155\203\160\203\142\203\116\203\223\220\355\201\152");  // 0x800B8C40, demo sans marionnette
        mShellLeft->startBreakDemo("DemoPowerUp");
        mShellRight->startBreakDemo("DemoPowerUp");
        mShellHip->startBreakDemo("DemoPowerUp");
        mShellCenter->startBreakDemo("DemoPowerUp");
        return;
    }
    mShellLeft->followHost();
    mShellRight->followHost();
    mShellHip->followHost();
    mShellCenter->followHost();
    if (MR::isStep(this, 40)) restoreShell();
    if (isSceneEnd()) {
        endScene("DemoPowerUp");
        startShellAction("Wait");
        setNerve(BOSS_NERVE(Battle2nd));
    }
}

// 0x800B7D70
void DinoPackunBaby::exeBattle2nd() {
    if (MR::isFirstStep(this)) restoreShell();
    if (MR::updateActorState(this, mBattle2nd)) setNerve(BOSS_NERVE(DemoDeath));
}

// 0x800B7DD0 : scène de mort, puis l'étoile.
void DinoPackunBaby::exeDemoDeath() {
    if (!mScenePlaying) {
        if (!startScene("DemoDeath", false)) return;
        setNerve(BOSS_NERVE(DemoDeath));
        if (std::getenv("PETARI_BOSS_DEMO_ANCIEN")) MR::setPlayerPos(TVec3f(mDemoPos.x - 44.82f, mDemoPos.y - 943.66f, mDemoPos.z + 1015.96f));
        else MR::setPlayerPos("\203\166\203\214\203\103\203\204\201\133\203\146\203\202\210\312\222\165\201\151\203\170\203\162\201\133\203\146\203\102\203\155\203\160\203\142\203\116\203\223\220\355\201\152");  // 0x800B8C40, demo sans marionnette
        startPetal("DemoDeath", "DinoPackunBabyPetalMat2_v");
        return;
    }
    if (isSceneEnd()) {
        endScene("DemoDeath");
        MR::offSwitchB(this);
        mPetal->makeActorDead();
        EventFunction::getPowerStarHolder()->requestAppearPowerStar(MR::getCurrentScenarioNo(), nullptr, false);
        kill();
    }
}

NameObj* createDiagDinoPackunBaby(const char* pName) {
    // AppearPowerStarObj de ScenarioData.bcsv : le nom de l'acteur doit être celui-ci pour retenir l'étoile.
    return new DinoPackunBaby("\203\170\203\162\201\133\203\146\203\102\203\155\203\160\203\142\203\116\203\223");
}
