# Sons des objets : charge les jeux d'ondes que le jeu demande par acteur via SoundIdToInstList.
# Jeux lus dans SoundIdToInstList.bcsv et la table 0x80645B70 (claude-audio/data/wave-need.json).
# Charges a la premiere image d'un acteur suivi : un chargement pendant le demarrage bloque le jeu au menu.
_LEG2 = BASE / "orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src"
PATCHES["AudSceneMgr"] = {
    "source": _LEG2 / "Game/AudioLib/AudSceneMgr.cpp",
    "object": "AudSceneMgr.cpp.o",
    "recipe": "compile-audscenemgr.json",
    "edits": [
        (b"void AudSceneMgr::loadStageResource(const char* pSceneName, const char* pStageName) {\n",
         b"void AudG2LoadWaves(AudSceneMgr* mgr) {\n"
         b"    for (s32 ws : {19, 20, 57, 58, 59}) mgr->mSectionHeap->loadWaveArc(ws);\n"
         b"}\n\n"
         b"void AudSceneMgr::loadStageResource(const char* pSceneName, const char* pStageName) {\n"),
    ],
}
PATCHES["AudG2Action"]["prefix"] = PATCHES["AudG2Action"].get("prefix", b"") + b"class AudSceneMgr;\nvoid AudG2LoadWaves(AudSceneMgr*);\nnamespace AudWrap { AudSceneMgr* getSceneMgr(); }\n"
PATCHES["AudG2Action"]["edits"].append((b"    if (sLive.empty()) return;\n",
    b"    if (sLive.empty()) return;\n"
    b"    static bool g2Waves = false;\n"
    b"    if (!g2Waves) { g2Waves = true; AudG2LoadWaves(AudWrap::getSceneMgr()); }\n"))
# RestartObj : Before, After et Get sont pilotes par ActionSound, Shake par nom.
PATCHES["AudG2Action"]["edits"].append((b'"LiftFlower", "StarPieceCluster"};', b'"LiftFlower", "StarPieceCluster", "RestartObj"};'))
if "RestartObj" in PATCHES:
    PATCHES["RestartObj"]["prefix"] = PATCHES["RestartObj"].get("prefix", b"") + b"class LiveActor;\nbool AudG2ActionSound(const LiveActor*, const char*);\n"
    PATCHES["RestartObj"]["edits"].append((b'        MR::startAction(this, "Shake");\n', b'        MR::startAction(this, "Shake");\n        AudG2ActionSound(this, "Shake");\n'))
