# titre-son : une seule musique du titre a l'ecran de fichiers en V1, comme G2. A brancher apres fichiers-son et sons9.
# G2 : TitleSequenceProduct n'a pas d'etape BgmPrepare (nerfs LogoFadein, LogoWait, LogoDisplay, Decide, Dead) et le DOL ne
# contient pas STM_TITLE. FileSelector::exeTitle (0x80251690) arme updateBgm (0x80251340) des le titre : SE_SY_LV_TITLE_BGM
# et _RHYTHM chaque image, arretes au choix du fichier (fn_80251E50). Le port jouait le flux STM_TITLE (G1) au titre, puis
# lancait la musique en sons systeme a TitleEnd : deux musiques a la suite, la seconde par-dessus le flux.
PATCHES["TitleSequenceProduct"]["prefix"] = PATCHES["TitleSequenceProduct"].get("prefix", b"") + b"#include <cstdlib>\nbool gV1TitreMusique = false;\n"
PATCHES["TitleSequenceProduct"]["edits"].append((b'        MR::startStageBGM("STM_TITLE", true);\n',
    b'        if (std::getenv("PETARI_V1")) gV1TitreMusique = true; else MR::startStageBGM("STM_TITLE", true);\n'))
PATCHES["FileSelector"]["prefix"] = PATCHES["FileSelector"].get("prefix", b"") + b"extern bool gV1TitreMusique;\n"
PATCHES["FileSelector"]["edits"].append((b"        MR::resetCameraMan();\n    }\n\n    mTitle->updateNerve();\n\n    if (mTitle->isActive()) {\n",
    b"        MR::resetCameraMan();\n    }\n\n    mTitle->updateNerve();\n"
    b"    if (std::getenv(\"PETARI_V1\") && gV1TitreMusique && !gV1MusiqueFichiers) {\n"
    b"        AudSceneMgr* scene = AudWrap::getSceneMgr();\n"
    b"        if (scene && scene->mSectionHeap && !scene->mSectionHeap->isWaveLoaded(48, 0)) scene->mSectionHeap->loadWaveArc(48);\n"
    b"        gV1MusiqueFichiers = true;\n"
    b"        std::fprintf(stderr, \"[v1-titre] musique du titre SE_SY_LV_TITLE_BGM (pas de flux STM_TITLE)\\n\");\n"
    b"    }\n\n"
    b"    if (mTitle->isActive()) {\n"))
