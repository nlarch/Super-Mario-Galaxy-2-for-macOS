# sons8 : micro audio et distance d'ecoute de G2. A brancher apres sons7.
# Le port gardait AudCameraWatcher::movement de G1 : micro sur la camera, distance lointaine x3 en vue serree (fovy < 20).
# G2 (AudCameraWatcher::movement, 0x802214C0, decompile dans claude-audio/rea/cw.c) :
#  - hors demo, ouverture de scenario, ScenarioStarter et vue subjective : le micro garde l'orientation de la camera mais sa
#    position passe a JMAVECLerp(P, C, 0.45) (0.225 si fovy < 20), ou C est la camera et P le centre du joueur ramene dans le
#    plan vertical de la camera (composante laterale retiree). Distance micro-joueur d -> facteur sqrt(d / 1300)
#    (fn_80079DD0, champ +0x54 de l'auditeur) qui multiplie la distance lointaine dans calcVolume_ et calcDeltaPriority_.
#  - sinon : micro sur la camera, facteur 1.
#  - reglages du micro (setMicEnv, 0x80084930) : distance proche 300 et behindDolbyZ 4000 (600 et 6000 dans G1).
# L'auditeur lit le facteur par AudAudience.hpp modifie (claude-audio/sons8/inc), pris par AudSystem.cpp seul.
if PATCHES["AudSystem"].get("extra_include"):
    raise SystemExit("sons8 : AudSystem a deja un extra_include (" + str(PATCHES["AudSystem"]["extra_include"]) + ")")
PATCHES["AudSystem"]["extra_include"] = str(BASE / "claude-audio/sons8/inc")
PATCHES["AudCameraWatcher"] = {
    "source": LEG / "Game/GameAudio/AudCameraWatcher.cpp",
    "object": "AudCameraWatcher.cpp.o",
    "prefix": b'#include <cmath>\n#include <cstdio>\n#include <cstdlib>\n',
    "edits": [(
        b'void AudCameraWatcher::movement() {\n'
        b'    MR::setMicMtx(const_cast< TPos3f& >(MR::getCameraViewMtx()), 0);\n'
        b'\n'
        b'    // They could\'ve just done something like setFarCamera(MR::getFovy() < 20.0f), but oh well.\n'
        b'    if (MR::getFovy() < 20.0f) {\n'
        b'        AudWrap::getSystem()->setFarCamera(true);\n'
        b'    } else {\n'
        b'        AudWrap::getSystem()->setFarCamera(false);\n'
        b'    }\n'
        b'\n'
        b'    playAtmosphereSE();\n'
        b'}\n',
        b'float gAudG2MicFarScale = 1.0f;\n'
        b'static float sAudG2MicDist = 0.0f;\n'
        b'void AudCameraWatcher::movement() {\n'
        b'    AudSystem* sys = AudWrap::getSystem();\n'
        b'    if (sys->mAudience.mSetting.mNearDistance != 300.0f || sys->mAudience.mSetting.mBehindDolbyZ != 4000.0f) {\n'
        b'        sys->mAudience.mSetting.mNearDistance = 300.0f;\n'
        b'        sys->mAudience.mSetting.mBehindDolbyZ = 4000.0f;\n'
        b'        sys->mAudience.updateSetting();\n'
        b'        std::fprintf(stderr, "[audio-micro] reglages G2 : proche 300, behindDolbyZ 4000\\n");\n'
        b'    }\n'
        b'    sys->setFarCamera(false);\n'
        b'    const TVec3f& joueur = *MR::getPlayerCenterPos();\n'
        b'    if (!MR::isDemoActive() && !GameSceneFunction::isExecScenarioOpeningCamera() && !GameSceneFunction::isExecScenarioStarter()\n'
        b'        && !MR::isFirstPersonCamera()) {\n'
        b'        Mtx m;\n'
        b'        PSMTXCopy(const_cast< TPos3f& >(MR::getCameraInvViewMtx()), m);\n'
        b'        const f32 t = MR::getFovy() >= 20.0f ? 0.45f : 0.45f * 0.5f;\n'
        b'        const f32 cx = m[0][3], cy = m[1][3], cz = m[2][3];\n'
        b'        const f32 d = (joueur.x - cx) * m[0][0] + (joueur.y - cy) * m[1][0] + (joueur.z - cz) * m[2][0];\n'
        b'        const f32 px = joueur.x - m[0][0] * d, py = joueur.y - m[1][0] * d, pz = joueur.z - m[2][0] * d;\n'
        b'        const f32 mx = px + t * (cx - px), my = py + t * (cy - py), mz = pz + t * (cz - pz);\n'
        b'        m[0][3] = mx; m[1][3] = my; m[2][3] = mz;\n'
        b'        Mtx vue;\n'
        b'        PSMTXInverse(m, vue);\n'
        b'        sAudG2MicDist = std::sqrt((mx - joueur.x) * (mx - joueur.x) + (my - joueur.y) * (my - joueur.y) + (mz - joueur.z) * (mz - joueur.z));\n'
        b'        MR::setMicMtx(vue, 0);\n'
        b'        const f32 r = sAudG2MicDist / 1300.0f;\n'
        b'        gAudG2MicFarScale = r > 0.0f ? std::sqrt(r) : r;\n'
        b'    } else {\n'
        b'        MR::setMicMtx(const_cast< TPos3f& >(MR::getCameraViewMtx()), 0);\n'
        b'        const TVec3f& micro = AudMicWrap::getMicPos();\n'
        b'        sAudG2MicDist = std::sqrt((micro.x - joueur.x) * (micro.x - joueur.x) + (micro.y - joueur.y) * (micro.y - joueur.y) + (micro.z - joueur.z) * (micro.z - joueur.z));\n'
        b'        gAudG2MicFarScale = 1.0f;\n'
        b'    }\n'
        b'    if (std::getenv("PETARI_AUDIO_TRACE")) {\n'
        b'        static int n = 0;\n'
        b'        if (n++ % 120 == 0) std::fprintf(stderr, "[audio-micro] distance micro-joueur=%.0f facteur=%.3f demo=%d\\n", sAudG2MicDist, gAudG2MicFarScale, int(MR::isDemoActive()));\n'
        b'    }\n'
        b'\n'
        b'    playAtmosphereSE();\n'
        b'}\n')]}
PATCHES["AudCameraWatcher"]["prefix"] += (b'#include "Game/AudioLib/AudMicWrap.hpp"\n#include "Game/Scene/GameSceneFunction.hpp"\n'
    b'#include "Game/Util/DemoUtil.hpp"\n#include "Game/Util/PlayerUtil.hpp"\n#include <revolution/mtx.h>\n')
