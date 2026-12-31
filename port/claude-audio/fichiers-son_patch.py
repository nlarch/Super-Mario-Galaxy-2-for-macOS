# V1, ecran de fichiers : ondes de la musique. A brancher apres claude-v1/v1-fichiers.patch.py.
# SE_SY_LV_TITLE_BGM et SE_SY_LV_TITLE_BGM_RHYTHM jouent l'instrument S_T_TITLE_BGM (banque 118), dans le jeu d'ondes 48.
# G2 charge les ondes de chaque son de la liste sound_scenario_1 de FileSelectUseResource.arc (FUN_80087790 -> FUN_800879a0,
# via SoundIdToInstList), ces deux sons compris. Le port garde la table de scene de G1 (jeux 23, 26, 47) : jeu 48 absent,
# les deux sons tiennent leur poignee mais restent muets. On charge le jeu 48 a l'ouverture de l'ecran, sous PETARI_V1.
PATCHES["FileSelector"]["prefix"] = PATCHES["FileSelector"].get("prefix", b"") + \
    b'#include "Game/AudioLib/AudWrap.hpp"\n#include "Game/AudioLib/AudSceneMgr.hpp"\n#include "JSystem/JAudio2/JAUSectionHeap.hpp"\n'
PATCHES["FileSelector"]["edits"].append((
    b'        if (std::getenv("PETARI_V1")) gV1MusiqueFichiers = true; else MR::startStageBGM("MBGM_FILE_SELECT", false);\n',
    b'        if (std::getenv("PETARI_V1")) {\n'
    b'            gV1MusiqueFichiers = true;\n'
    b'            AudSceneMgr* scene = AudWrap::getSceneMgr();\n'
    b'            if (scene && scene->mSectionHeap && !scene->mSectionHeap->isWaveLoaded(48, 0)) {\n'
    b'                const bool ok = scene->mSectionHeap->loadWaveArc(48);\n'
    b'                std::fprintf(stderr, "[v1-fichiers] ondes 48 (S_T_TITLE_BGM) chargement=%d\\n", int(ok));\n'
    b'            }\n'
    b'        } else MR::startStageBGM("MBGM_FILE_SELECT", false);\n'))
