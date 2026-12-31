# Musiques de V1 d'apres le DOL G2 : choix de l'etoile et prise de l'etoile. A brancher apres claude-scenario/scenario.patch.py.
# 1. ScenarioSelectLayout::exeAppearStar (0x8048ECC0) : avec 0 ou 1 etoile (MR::isUseScenarioSelectMusicZeroStars/OneStar,
#    GameDataFunction::calcCurrentPowerStarNum), G2 appelle MR::startDepartBGM (0x8001B930), qui lance BGM_SMG2_EV_DEPART01
#    seulement s'il ne joue pas deja (startStageBGMIfNotPlaying). Sinon BGM_SMG2_COURSESELECT02. Le port lancait toujours la seconde.
PATCHES["ScenarioSelectLayout"]["edits"].append((
    b'        if (NativeStationedG2::active()) MR::startStageBGM("BGM_SMG2_COURSESELECT02", false);\n',
    b'        if (NativeStationedG2::active()) {\n'
    b'            const s32 etoiles = GameDataFunction::calcCurrentPowerStarNum();\n'
    b'            const char* bgm = etoiles == 0 || etoiles == 1 ? "BGM_SMG2_EV_DEPART01" : "BGM_SMG2_COURSESELECT02";\n'
    b'            const bool deja = etoiles <= 1 && MR::isPlayingStageBgmName(bgm);\n'
    b'            if (!deja) MR::startStageBGM(bgm, false);\n'
    b'            std::fprintf(stderr, "[audio-v1] choix d\'etoile etoiles=%d musique=%s deja=%d\\n", int(etoiles), bgm, int(deja));\n'
    b'        }\n'))
# 2. Prise de l'etoile : le GameStageClearSequence lie (portage G2) appelle MR::startStarGetJingle a l'image 49, mais le stub de
#    PortagesMac lancait BGM_CLEAR (G1). G2 (0x8005BA90 et 0x8005BAB0) joue un son systeme : SE_SY_STAR_GET_JINGLE (instrument
#    S_T_STAR_GET_JINGLE, jeu d'ondes 6, charge au demarrage) et, pour la grande etoile, SE_SY_GRAND_STAR_GET_JINGLE.
PATCHES["PortagesMac"]["prefix"] = PATCHES["PortagesMac"].get("prefix", b"") + b"#include <cstdio>\n"
PATCHES["PortagesMac"]["edits"] += [
    (b'    void startStarGetJingle() { MR::startSubBGM("BGM_CLEAR", false); }\n',
     b'    void startStarGetJingle() { MR::startSystemSE("SE_SY_STAR_GET_JINGLE", -1, -1); std::fprintf(stderr, "[audio-v1] SE_SY_STAR_GET_JINGLE\\n"); }\n'),
    (b'    void startGrandStarGetJingle() { MR::startSubBGM("BGM_GRAND_STAR_GET", false); }\n',
     b'    void startGrandStarGetJingle() { MR::startSystemSE("SE_SY_GRAND_STAR_GET_JINGLE", -1, -1); }\n'),
]
