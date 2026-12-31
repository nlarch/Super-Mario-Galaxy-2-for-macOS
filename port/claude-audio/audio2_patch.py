# Deuxieme bloc audio : ActionSound et ActionBgmCtrl (voir docs/audio.md). Execute apres audio_patch.py.
PATCHES["AudG2Action"] = {"source": BASE / "claude-audio/AudG2Action.cpp", "object": "", "add": True,
                          "recipe": "compile-audbgmsetting.json", "edits": []}
_e = PATCHES["AudBgmSetting"]["edits"][0]
_n = _e[1]
for _a in (b"static unsigned char* readAll(", b"static bool findTable(", b"static const unsigned char* cell(",
           b"static int getInt(", b"static float getF(", b"static const char* getS("):
    assert _n.count(_a) == 1, _a
    _n = _n.replace(_a, _a[len(b"static "):])
PATCHES["AudBgmSetting"]["edits"][0] = (_e[0], _n)
_DECL = (b"class LiveActor;\nvoid AudG2ActionRegister(const LiveActor*, const char*);\n"
         b"void AudG2ActionTick(LiveActor*);\nbool AudG2ActionSound(const LiveActor*, const char*);\n")
PATCHES["LiveActor"] = {
    "source": LEG / "Game/LiveActor/LiveActor.cpp",
    "object": "LiveActor.cpp.o",
    "recipe": "compile-liveactor.json",
    "prefix": _DECL,
    "edits": [
        (b"    mModelManager->init(pModelName, pAnimName, a3);\n",
         b"    mModelManager->init(pModelName, pAnimName, a3);\n    AudG2ActionRegister(this, pModelName);\n"),
        (b"            mAnimKeeper->update();\n        }\n    }\n\n    if (MR::isCalcGravity(this)) {\n",
         b"            mAnimKeeper->update();\n        }\n        AudG2ActionTick(this);\n    }\n\n    if (MR::isCalcGravity(this)) {\n"),
    ],
}
PATCHES["DinoPackunBaby"]["prefix"] = _DECL
PATCHES["DinoPackunBaby"]["edits"] += [
    (b'    if (pEffect != nullptr && MR::isRegisteredEffect(this, pEffect)) {\n',
     b'    if (pEffect != nullptr) AudG2ActionSound(this, pEffect[3] == 0 ? "DamageShellHit" : "DamageBody");  // ActorHitReactionCtrl.bcsv, SoundName\n'
     b'    if (pEffect != nullptr && MR::isRegisteredEffect(this, pEffect)) {\n'),
    (b'    BOSS_LOG("Wander");\n    const bool dead = MR::updateActorState(this);\n',
     b'    BOSS_LOG("Wander");\n    const bool dead = MR::updateActorState(this);\n    if (MR::isStep(this, 20)) AudG2ActionSound(mHost, "WanderVoice");\n'),
    (b'    BOSS_LOG("Chase");\n    const bool dead = MR::updateActorState(this);\n',
     b'    BOSS_LOG("Chase");\n    const bool dead = MR::updateActorState(this);\n    if (MR::isStep(this, 3)) AudG2ActionSound(mHost, "ChaseVoice");\n'),
    (b'    BOSS_LOG("Land");\n    const bool dead = MR::updateActorState(this);\n',
     b'    BOSS_LOG("Land");\n    if (MR::isFirstStep(this)) AudG2ActionSound(mHost, "ChaseLand");\n    const bool dead = MR::updateActorState(this);\n'),
    (b'    if (MR::isFirstStep(this)) mHost->jumpWith(mDownJump);\n',
     b'    if (MR::isFirstStep(this)) mHost->jumpWith(mDownJump);\n    if (!mIsFirst) MR::stopStageBGM(0);  // 0x800B9DD0\n'),
    (b'        if (!startScene("DemoBattleStart", true)) return;\n',
     b'        if (!startScene("DemoBattleStart", true)) return;\n        MR::stopStageBGM(0);  // 0x800B7CB0\n'),
]
PATCHES["DinoPackunBaby"]["edits"].append((b'#include "Game/Util/ActorCameraUtil.hpp"\n', b'#include "Game/Util/ActorCameraUtil.hpp"\n#include "Game/Util/SoundUtil.hpp"\n'))
PATCHES["LiftFlower"]["prefix"] = _DECL
PATCHES["LiftFlower"]["edits"] += [
    (b'    initHitSensor(1);\n', b'    initSound(4, false);\n    initHitSensor(1);\n'),
    (b'    place(MR::calcNerveEaseOutRate(this, steps));\n', b'    AudG2ActionSound(this, "MoveUp");\n    place(MR::calcNerveEaseOutRate(this, steps));\n'),
    (b'    if (MR::isFirstStep(this)) MR::startAction(this, "DisappearSign");\n',
     b'    if (MR::isFirstStep(this)) { MR::startAction(this, "DisappearSign"); AudG2ActionSound(this, "DisappearSign"); }\n'),
    (b'        MR::startAction(this, "Appear");\n', b'        MR::startAction(this, "Appear");\n        MR::startSound(this, "SE_OJ_LIFT_FLOWER_EXPAND");\n'),
    (b'    place(1.0f);\n    if (MR::isGreaterStep(this, 30)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvSign));\n',
     b'    if (MR::isFirstStep(this)) AudG2ActionSound(this, "MoveStop");\n    place(1.0f);\n    if (MR::isGreaterStep(this, 30)) setNerve(GET_NERVE(LiftFlower, LiftFlowerNrvSign));\n'),
    (b'#include "Game/Util/ObjUtil.hpp"\n', b'#include "Game/Util/ObjUtil.hpp"\n#include "Game/Util/SoundUtil.hpp"\n'),
]
PATCHES["StarPieceCluster"]["prefix"] = _DECL
PATCHES["StarPieceCluster"]["edits"].append((b'        if (MR::isRegisteredEffect(this, "Break")) {\n',
    b'        AudG2ActionSound(this, "Break");\n        if (MR::isRegisteredEffect(this, "Break")) {\n'))
