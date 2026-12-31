# Sons du parcours normal, suite : PetitPorter (ActionSound), effets musicaux ME muets remplaces par leur son.
# Moments des sons de PetitPorter : 0x802D8AD0 (Rotate), 0x802D8D10 (WarpStart, MarioDisappear a 30),
# 0x802D8F30 (TimerStart a 25), 0x802D9020 (TimerNearlyUp a temps-51, TimerEnd a temps-1), 0x802D9120.
PATCHES["AudG2Action"]["edits"].append((b'"StarPieceCluster", "RestartObj"};', b'"StarPieceCluster", "RestartObj", "PetitPorter"};'))
PATCHES["AudG2Action"]["edits"].append((b'    if (r.st == 2) MR::startSystemSE(r.label.c_str());\n',
    b'    if (r.st == 3) MR::startSystemLevelSE(r.label.c_str());\n    else if (r.st == 2) MR::startSystemSE(r.label.c_str());\n'))
_P = PATCHES["PetitPorter"]
_P["prefix"] = _P.get("prefix", b"") + b"class LiveActor;\nbool AudG2ActionSound(const LiveActor*, const char*);\n"
_P["edits"] += [
    (b'    if (MR::isFirstStep(this)) MR::startAction(this, "Wait");\n',
     b'    if (MR::isFirstStep(this)) MR::startAction(this, "Wait");\n    AudG2ActionSound(this, "Rotate");\n'),
    (b'    if (MR::isFirstStep(this)) MR::startAction(this, "WaitActive");\n',
     b'    if (MR::isFirstStep(this)) MR::startAction(this, "WaitActive");\n    AudG2ActionSound(this, "Rotate");\n'),
    (b'        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));\n        MR::stopStageBGM(0);\n    }\n    if (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240)) {\n        MR::hidePlayer();\n        MR::setPlayerPos(mWarp);\n',
     b'        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));\n        AudG2ActionSound(this, "WarpStart");\n        MR::stopStageBGM(0);\n    }\n'
     b'    if (MR::isStep(this, 30)) AudG2ActionSound(this, "MarioDisappear");\n'
     b'    if (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240)) {\n        MR::hidePlayer();\n        MR::setPlayerPos(mWarp);\n'),
    (b'    if (MR::isGreaterStep(this, 1) && (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240))) {\n        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvAway));\n',
     b'    if (MR::isStep(this, 25)) AudG2ActionSound(this, "TimerStart");\n'
     b'    if (MR::isGreaterStep(this, 1) && (MR::isBckStoppedPlayer() || MR::isGreaterStep(this, 240))) {\n        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvAway));\n'),
    (b'    if (MR::isPlayerDead()) return;\n    if (MR::isGreaterEqualStep(this, mTime - 1)) {\n',
     b'    if (MR::isPlayerDead()) return;\n    AudG2ActionSound(this, "TimerLv");\n'
     b'    if (MR::isStep(this, mTime - 51)) AudG2ActionSound(this, "TimerNearlyUp");\n'
     b'    if (MR::isStep(this, mTime - 1)) AudG2ActionSound(this, "TimerEnd");\n'
     b'    if (MR::isGreaterEqualStep(this, mTime - 1)) {\n'),
    (b'        MR::hidePlayer();\n        MR::setPlayerPos(mReturn);\n',
     b'        MR::hidePlayer();\n        AudG2ActionSound(this, "MarioDisappear");\n        MR::setPlayerPos(mReturn);\n'),
]
# Effets musicaux ME : muets dans le port (ME_COIN_APPEAR_S 549 seul contre 2949 pour son SE) ; on joue le SE prevu par le jeu.
PATCHES["SoundUtil"]["edits"].append((b'        if (hasME()) {\n            startSystemME("ME_DPD_HIT");\n',
    b'        if (false && hasME()) {\n            startSystemME("ME_DPD_HIT");\n'))
PATCHES["SuperSpinDriver"]["edits"].append((b'        if (MR::hasME()) {\n            MR::startSystemME("ME_MAGIC_L");\n',
    b'        if (false && MR::hasME()) {\n            MR::startSystemME("ME_MAGIC_L");\n'))
PATCHES["SuperSpinDriver"]["edits"].append((b'if(MR::hasME())MR::startSystemME("ME_MAGIC_L");else ', b'if(false&&MR::hasME())MR::startSystemME("ME_MAGIC_L");else '))
