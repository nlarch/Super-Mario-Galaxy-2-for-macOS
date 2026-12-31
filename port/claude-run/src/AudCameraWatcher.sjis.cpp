#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "Game/AudioLib/AudMicWrap.hpp"
#include "Game/Scene/GameSceneFunction.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include <revolution/mtx.h>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/GameAudio/AudCameraWatcher.cpp"
#include "Game/GameAudio/AudCameraWatcher.hpp"
#include "Game/AudioLib/AudEffector.hpp"
#include "Game/AudioLib/AudSystem.hpp"
#include "Game/AudioLib/AudWrap.hpp"
#include "Game/Scene/SceneFunction.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

AudCameraWatcher::AudCameraWatcher() : NameObj("AudCameraWatcher"), _C(0) {
}

void AudCameraWatcher::playAtmosphereSE() {
    if (MR::isCameraInWater()) {
        MR::startAtmosphereLevelSE("SE_AT_LV_UNDER_WATER");
        AudWrap::getSystem()->mAudEffector->setCutoff(3);
        MR::setStageBGMStateBit(2);
        return;
    }
    AudWrap::getSystem()->mAudEffector->setCutoff(127);
}

void AudCameraWatcher::init(const JMapInfoIter& rIter) {
    MR::connectToScene(this, MR::MovementType_AudCameraWatcher, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_None);
}

float gAudG2MicFarScale = 1.0f;
static float sAudG2MicDist = 0.0f;
void AudCameraWatcher::movement() {
    AudSystem* sys = AudWrap::getSystem();
    if (sys->mAudience.mSetting.mNearDistance != 300.0f || sys->mAudience.mSetting.mBehindDolbyZ != 4000.0f) {
        sys->mAudience.mSetting.mNearDistance = 300.0f;
        sys->mAudience.mSetting.mBehindDolbyZ = 4000.0f;
        sys->mAudience.updateSetting();
        std::fprintf(stderr, "[audio-micro] reglages G2 : proche 300, behindDolbyZ 4000\n");
    }
    sys->setFarCamera(false);
    const TVec3f& joueur = *MR::getPlayerCenterPos();
    if (!MR::isDemoActive() && !GameSceneFunction::isExecScenarioOpeningCamera() && !GameSceneFunction::isExecScenarioStarter()
        && !MR::isFirstPersonCamera()) {
        Mtx m;
        PSMTXCopy(const_cast< TPos3f& >(MR::getCameraInvViewMtx()), m);
        const f32 t = MR::getFovy() >= 20.0f ? 0.45f : 0.45f * 0.5f;
        const f32 cx = m[0][3], cy = m[1][3], cz = m[2][3];
        const f32 d = (joueur.x - cx) * m[0][0] + (joueur.y - cy) * m[1][0] + (joueur.z - cz) * m[2][0];
        const f32 px = joueur.x - m[0][0] * d, py = joueur.y - m[1][0] * d, pz = joueur.z - m[2][0] * d;
        const f32 mx = px + t * (cx - px), my = py + t * (cy - py), mz = pz + t * (cz - pz);
        m[0][3] = mx; m[1][3] = my; m[2][3] = mz;
        Mtx vue;
        PSMTXInverse(m, vue);
        sAudG2MicDist = std::sqrt((mx - joueur.x) * (mx - joueur.x) + (my - joueur.y) * (my - joueur.y) + (mz - joueur.z) * (mz - joueur.z));
        MR::setMicMtx(vue, 0);
        const f32 r = sAudG2MicDist / 1300.0f;
        gAudG2MicFarScale = r > 0.0f ? std::sqrt(r) : r;
    } else {
        MR::setMicMtx(const_cast< TPos3f& >(MR::getCameraViewMtx()), 0);
        const TVec3f& micro = AudMicWrap::getMicPos();
        sAudG2MicDist = std::sqrt((micro.x - joueur.x) * (micro.x - joueur.x) + (micro.y - joueur.y) * (micro.y - joueur.y) + (micro.z - joueur.z) * (micro.z - joueur.z));
        gAudG2MicFarScale = 1.0f;
    }
    if (std::getenv("PETARI_AUDIO_TRACE")) {
        static int n = 0;
        if (n++ % 120 == 0) std::fprintf(stderr, "[audio-micro] distance micro-joueur=%.0f facteur=%.3f demo=%d\n", sAudG2MicDist, gAudG2MicFarScale, int(MR::isDemoActive()));
    }

    playAtmosphereSE();
}
