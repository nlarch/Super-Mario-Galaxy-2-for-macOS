#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/PowerStar.hpp"
#pragma once

#include "Game/LiveActor/LiveActor.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>

class ActorCameraInfo;
class ModelObj;
class NameObjArchiveListCollector;
class PowerStarAppearPoint;

class PowerStar : public LiveActor {
public:
    PowerStar(const char*);

    virtual ~PowerStar();
    virtual void init(const JMapInfoIter&);
    virtual void initAfterPlacement();
    virtual void appear();
    virtual void makeActorAppeared();
    virtual void control();
    virtual void calcAndSetBaseMtx();
    virtual bool receiveMsgPlayerAttack(u32, HitSensor*, HitSensor*);
    virtual bool receiveOtherMsg(u32, HitSensor*, HitSensor*);

    void requestAppear();
    void setDemoAppearPos(const TVec3f&);
    bool isEndAppearDemo() const;
    void offAppearDemo();
    static void setupColor(LiveActor*, const NameObj*, s32);
    static void setupColorAtResultSequence(LiveActor*, bool);
    static void requestPointLight(const LiveActor*, const NameObj*, s32);
    static void requestPointLightAtResultSequence(const LiveActor*);
    static f32 getPowerStarWaitRotateSpeed();
    static s32 getBtpFrameCurrentStage(s32);
    static bool isCurrentStageKoopaVs3();
    static void initShadowPowerStar(LiveActor*, bool, f32 = -1.0f);
    static void makeArchiveList(NameObjArchiveListCollector*, const JMapInfoIter&);
    void initMapToolInfo(const JMapInfoIter&);
    void initModel(const JMapInfoIter&);
    void initSensorGrandStar();
    void initShadow(const JMapInfoIter&);
    void initPosture();
    void endAppearDemo();
    PowerStarAppearPoint* getNearestAppearPoint(const TVec3f&) const;
    LiveActor* getAppearCameraActor();
    ActorCameraInfo* getAppearCameraInfo() const;
    void requestAppearOrWait();
    void calcAppearDemoRiseTrans(TVec3f*, f32) const;
    void processWait(f32);
    const char* getStarGetAnimCameraName() const;
    void applyAppearDemoRiseTrans(const TVec3f&, f32, f32);
    void endAppearDemoMove();
    void calcStageClearDemoMtx();
    void startExistLevelSound();
    void beginAppearDemo();
    void exeWaitStartAppear();
    void exeAppearDemoRise();
    void exeAppearDemoMove();
    void exeAppearDemoBossRise();
    void exeAppearDemoBossMove();
    void exeWait();
    void exeStageClearDemo();

    inline bool isGrandStar() {
        return mIsGrandStar;
    }

    /* 0x090 */ s32 mPowerStarId;
    /* 0x094 */ bool mIsInDemo;
    /* 0x098 */ TVec3f mAppearPosition;
    /* 0x0A4 */ TVec3f mInitRotation;
    /* 0x0B0 */ TVec3f mInitPosition;
    /* 0x0BC */ TPos3f _B8;
    /* 0x0EC */ TPos3f mBaseMtx;
    /* 0x11C */ ModelObj* mPowerStarModelObj;
    /* 0x120 */ ModelObj* mPeachModelObj;
    /* 0x124 */ ModelObj* mTicoBabyModelObj;
    /* 0x128 */ ModelObj* mSupportTicoModelObj;
    /* 0x12C */ union { bool mIsSkipAppearDemo; u8 _11C; };  // _11C : nom G1, utilisé par PowerStarHolder
    /* 0x12D */ bool mIsAppearBoss;
    /* 0x130 */ s32 mColorFrame;
    /* 0x134 */ bool mIsGrandStar;
    /* 0x135 */ bool mIsGreenStar;
    /* 0x136 */ bool mIsGravityRise;
    /* 0x137 */ bool mIsKeepRotate;
    /* 0x138 */ bool mIsMapToolDemoPos;
    /* 0x13C */ ActorCameraInfo* mCameraInfo;
    /* 0x140 */ PowerStarAppearPoint* mCameraActor;
    /* 0x144 */ TPos3f _144;
    /* 0x174 */ bool mIsAwake;
};
