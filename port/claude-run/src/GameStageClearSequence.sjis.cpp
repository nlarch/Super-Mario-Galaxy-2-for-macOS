#ifdef PETARI_NATIVE
#include <cstdlib>
#include <cstdio>
namespace NativeMarioFixture { void diagExitAfterStageClear(); }
#endif
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/Screen/GameStageClearSequence.cpp"
#include "Game/Screen/GameStageClearSequence.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/MapObj/PowerStar.hpp"
#include "Game/Screen/SimpleLayout.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "Game/Util/SequenceUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

namespace {
    static const s32 sClearDemoStopFrame = 10;
    static const s32 sLayoutStartStepPowerStar = 247;
    static const s32 sClearDemoWipeStepPowerStar = 340;
    static const s32 sClearDemoWipeFramePowerStar = 110;
    static const s32 sJingleStartStepPowerStar = 49;
    static const f32 sLayoutOffsetYPowerStar = 80.0f;
    static const s32 sLayoutStartStepGrandStar = 510;
    static const s32 sClearDemoWipeStepGrandStar = 670;
    static const s32 sJingleStartStepGrandStar = 55;
    static const f32 sLayoutOffsetYGrandStar = 20.0f;
    static const s32 sClearDemoWipeStepKoopaVs3 = 840;
    static const s32 sClearDemoWipeFrameKoopaVs3 = 60;
};  // namespace

namespace MR {
    void startStarGetJingle();
    void startGrandStarGetJingle();
}
void fn_8007AB30(s32);
#ifdef PETARI_NATIVE
#define requestChangeStage() MR::requestChangeStageAfterStageClear()
#else
void fn_804D6670();
#define requestChangeStage() fn_804D6670()
#endif

namespace NrvGameStageClearSequence {
    NEW_NERVE(GameStageClearSequencePowerStarGetDemo, GameStageClearSequence, PowerStarGetDemo);
    NEW_NERVE(GameStageClearSequenceGrandStarGetDemo, GameStageClearSequence, GrandStarGetDemo);
};  // namespace NrvGameStageClearSequence

GameStageClearSequence::GameStageClearSequence()
    : LayoutActor("\203\130\203\145\201\133\203\127\203\116\203\212\203\101\203\126\201\133\203\120\203\223\203\130", true), mEffectLayout(nullptr), mEffectFollowPos(0.0f, 0.0f) {
}

void GameStageClearSequence::init(const JMapInfoIter& rIter) {
    mEffectLayout = new SimpleEffectLayout("\203\130\203\136\201\133\216\346\223\276", "GetStar", 1, -1);
    mEffectLayout->initWithoutIter();

    MR::setFollowPos(&mEffectFollowPos, mEffectLayout, nullptr);
    MR::setFollowTypeAdd(mEffectLayout, nullptr);
    mEffectLayout->kill();

    initNerve(GET_NERVE(GameStageClearSequence, GameStageClearSequencePowerStarGetDemo));
    kill();
}

void GameStageClearSequence::startPowerStarGetDemo() {
    LayoutActor::appear();
    mEffectFollowPos.set(TVec2f(0.0f, ::sLayoutOffsetYPowerStar));
    MR::hidePane(mEffectLayout, "GetGrandStar");
    MR::showPane(mEffectLayout, "GetStar");
    setNerve(GET_NERVE(GameStageClearSequence, GameStageClearSequencePowerStarGetDemo));
}

void GameStageClearSequence::startGrandStarGetDemo() {
    LayoutActor::appear();
    mEffectFollowPos.set(TVec2f(0.0f, ::sLayoutOffsetYGrandStar));
    MR::hidePane(mEffectLayout, "GetStar");
    MR::showPane(mEffectLayout, "GetGrandStar");
    setNerve(GET_NERVE(GameStageClearSequence, GameStageClearSequenceGrandStarGetDemo));
}

void GameStageClearSequence::appearGetStarLayout() {
    mEffectLayout->appear();
    MR::startAnim(mEffectLayout, "GetStar", 0);
    MR::emitEffect(mEffectLayout, "GetStar");
}

void GameStageClearSequence::exePowerStarGetDemo() {
    fn_8007AB30(2);

    if (MR::isFirstStep(this)) {
        MR::stopStageBGM(2);
        MR::stopScene(::sClearDemoStopFrame);
        MR::deactivateDefaultGameLayout();
    }

    if (MR::isStep(this, ::sJingleStartStepPowerStar)) {
        MR::startStarGetJingle();
    }

    if (MR::isStep(this, ::sLayoutStartStepPowerStar)) {
        appearGetStarLayout();
    }

    if (MR::isStep(this, ::sClearDemoWipeStepPowerStar)) {
        MR::closeWipeCircle(::sClearDemoWipeFramePowerStar);
    }

    bool isWipeActive = MR::isWipeActive();

    if (MR::isGreaterStep(this, ::sClearDemoWipeStepPowerStar) && !isWipeActive) {
#ifdef PETARI_NATIVE
        if (std::getenv("PETARI_DIAG_PLACEMENT")) { std::fprintf(stderr,"[diag-clear] etoile obtenue, sortie du niveau\n"); std::fflush(stderr); NativeMarioFixture::diagExitAfterStageClear(); return; }
#endif
        requestChangeStage();
        kill();
    }
}

void GameStageClearSequence::exeGrandStarGetDemo() {
    if (MR::isFirstStep(this)) {
        MR::stopStageBGM(2);
        MR::stopScene(::sClearDemoStopFrame);
        MR::deactivateDefaultGameLayout();
    }

    fn_8007AB30(2);

    if (MR::isStep(this, ::sJingleStartStepGrandStar)) {
        MR::startGrandStarGetJingle();
    }

    if (MR::isStep(this, ::sLayoutStartStepGrandStar)) {
        appearGetStarLayout();
    }

    if (PowerStar::isCurrentStageKoopaVs3()) {
        if (MR::isStep(this, ::sClearDemoWipeStepKoopaVs3)) {
            MR::closeSystemWipeWhiteFade(::sClearDemoWipeFrameKoopaVs3);
        }

        bool isWipeActive = MR::isSystemWipeActive();

        if (MR::isGreaterStep(this, ::sClearDemoWipeStepKoopaVs3) && !isWipeActive) {
            requestChangeStage();
            kill();
        }
    } else {
        if (MR::isStep(this, ::sClearDemoWipeStepGrandStar)) {
            MR::closeWipeCircle();
        }

        bool isWipeActive = MR::isWipeActive();

        if (MR::isGreaterStep(this, ::sClearDemoWipeStepGrandStar) && !isWipeActive) {
            requestChangeStage();
            kill();
        }
    }
}
