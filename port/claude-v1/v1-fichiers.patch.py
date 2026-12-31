# V1, écran de fichiers : musique et message du panneau d'information, d'après le comportement du DOL G2.
# Écrit d'après le comportement, sans transcription. Sous PETARI_V1 seulement.
#
# Musique (FileSelector::updateBgm, 0x80251340) : G2 ne lance pas de musique de scène. Chaque image, l'écran tient
# deux sons système en boucle, SE_SY_LV_TITLE_BGM et sa couche rythmique SE_SY_LV_TITLE_BGM_RHYTHM ; le volume de
# la couche va vers 100 quand la caméra est au point proche (un fichier visé), vers 0 sinon, en 60 images.
# Le port G1 lançait MBGM_FILE_SELECT, absent de G2 : écran muet.
PATCHES["FileSelector"]["prefix"] = PATCHES["FileSelector"].get("prefix", b"") + b"#include <cstdlib>\nstatic bool gV1MusiqueFichiers = false;\n"
PATCHES["FileSelector"]["edits"] += [
    (b'void FileSelector::updateBgm() {\n    if (mCameraController == nullptr) {\n        return;\n    }\n',
     b'void FileSelector::updateBgm() {\n    if (mCameraController == nullptr) {\n        return;\n    }\n'
     b'    if (std::getenv("PETARI_V1")) {\n'
     b'        static s32 volume = 0, cible = 0, reste = 0;\n'
     b'        if (!gV1MusiqueFichiers) return;\n'
     b'        s32 c = mCameraController->isToOrAtNearPoint() ? 100 : 0;\n'
     b'        if (c != cible) { cible = c; reste = 60; }\n'
     b'        if (reste > 0) { volume += (cible - volume) / reste; reste--; }\n'
     b'        MR::startSystemLevelSE("SE_SY_LV_TITLE_BGM", -1, -1);\n'
     b'        MR::startSystemLevelSE("SE_SY_LV_TITLE_BGM_RHYTHM", volume, -1);\n'
     b'        static bool vu = false; if (!vu) { vu = true; std::fprintf(stderr, "[v1-fichiers] musique SE_SY_LV_TITLE_BGM\\n"); }\n'
     b'        return;\n'
     b'    }\n'),
    (b'        MR::startStageBGM("MBGM_FILE_SELECT", false);\n',
     b'        if (std::getenv("PETARI_V1")) gV1MusiqueFichiers = true; else MR::startStageBGM("MBGM_FILE_SELECT", false);\n'),
    (b'        MR::startSystemSE("SE_SY_FILE_SELECTED");\n',
     b'        MR::startSystemSE("SE_SY_FILE_SELECTED");\n        gV1MusiqueFichiers = false;\n'),
]

# Message du panneau (FileSelectInfo::setMessage, 0x8046DE90 ; FileSelector::setFileInfo, 0x802503B0) :
# plus de 241 étoiles -> FileInfo_Message_08 ; fin des 120 étoiles vue -> FileInfo_Message_07 ;
# sinon FileInfo_Message_0N, N = plus haute grande étoile obtenue (6 à 1), 0 sans grande étoile.
# Simplifié : la sauvegarde Mac ne lit pas encore les grandes étoiles ; la V1 n'en donne aucune, N = 0.
PATCHES["FileSelectInfo"] = {
    "source": _LEG / "src/Game/Screen/FileSelectInfo.cpp",
    "object": "FileSelectInfo.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
    "edits": [(b'        MR::hidePane(this, "BrosIcon");\n    }\n}\n',
               b'        MR::hidePane(this, "BrosIcon");\n    }\n'
               b'    if (std::getenv("PETARI_V1")) {\n'
               b'        const s32 grandeEtoile = 0;\n'
               b'        char id[32];\n'
               b'        if (mStarNum > 241) std::snprintf(id, sizeof(id), "FileInfo_Message_08");\n'
               b'        else if (mIsViewCompleteEnding) std::snprintf(id, sizeof(id), "FileInfo_Message_07");\n'
               b'        else std::snprintf(id, sizeof(id), "FileInfo_Message_%02d", int(grandeEtoile));\n'
               b'        MR::setTextBoxLayoutMessageRecursive(this, "Message", id);\n'
               b'        std::fprintf(stderr, "[v1-fichiers] message %s etoiles=%d\\n", id, int(mStarNum));\n'
               b'        // Couronne (setCompleteness, 0x8046DDE0) : cachee sous les paliers ; >241 etoiles -> _02,\n'
               b'        // drapeau du fichier (0x80250F50, non identifie ; ici la fin complete vue) -> _01, >119 -> _00.\n'
               b'        if (mStarNum > 241) MR::setTextBoxLayoutMessageRecursive(this, "Complete", "FileInfo_Complete_02");\n'
               b'        else if (mIsViewCompleteEnding) MR::setTextBoxLayoutMessageRecursive(this, "Complete", "FileInfo_Complete_01");\n'
               b'        else if (mStarNum > 119) MR::setTextBoxLayoutMessageRecursive(this, "Complete", "FileInfo_Complete_00");\n'
               b'        if (mStarNum > 241 || mIsViewCompleteEnding || mStarNum > 119) MR::showPane(this, "Complete"); else MR::hidePane(this, "Complete");\n'
               b'        // Compteur de vies perdues (setMissCounter, 0x8046DD70) : seulement au-dela de 241 etoiles.\n'
               b'        if (mStarNum > 241) { MR::setTextBoxNumberRecursive(this, "MissCounter", mMissNum); MR::showPane(this, "MissCounter"); }\n'
               b'        else MR::hidePane(this, "MissCounter");\n'
               b'    }\n'
               b'}\n')],
}

# Icônes du choix d'icône : le port les laisse vivantes dès leur création, d'où une colonne d'icônes à gauche
# de l'écran de fichiers. Dans le vrai jeu (capture e02), aucune icône n'est visible hors du choix d'icône ;
# elles n'apparaissent qu'à l'ouverture d'une page (Page::refresh les place sur Mii01-Mii16).
PATCHES["MiiSelectIcon"] = {
    "source": _LEG / "src/Game/Screen/MiiSelectIcon.cpp",
    "object": "MiiSelectIcon.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "prefix": b"#include <cstdlib>\n",
    "edits": [(b'    MR::connectToScene(this, movementType, calcAnimType, MR::DrawBufferType_None, drawType);\n}\n',
               b'    MR::connectToScene(this, movementType, calcAnimType, MR::DrawBufferType_None, drawType);\n'
               b'    if (std::getenv("PETARI_V1")) kill();\n}\n')],
}

# Nombre d'étoiles (FileSelectInfo::reflectInfo, 0x8046DCD0) : G2 passe le nombre en argument du texte du panneau
# « Star » (son message porte l'icône d'étoile), au lieu de remplacer tout le texte par le nombre seul.
PATCHES["FileSelectInfo"]["edits"].append((
    b'    MR::setTextBoxNumberRecursive(this, "Star", mStarNum);\n',
    b'    if (std::getenv("PETARI_V1")) MR::setTextBoxArgNumberRecursive(this, "Star", mStarNum, 0);\n'
    b'    else MR::setTextBoxNumberRecursive(this, "Star", mStarNum);\n'))

# Icône de confirmation : vivante dès sa création, sans texture posée, elle s'affichait à gauche de l'écran
# de fichiers. Comme les icônes du choix, elle reste cachée jusqu'à son appear (confirmation d'icône).
PATCHES["MiiConfirmIcon"] = {
    "source": _LEG / "src/Game/Screen/MiiConfirmIcon.cpp",
    "object": "MiiConfirmIcon.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "prefix": b"#include <cstdlib>\n",
    "edits": [(b'    initNerve(GET_NERVE_ANON(MiiConfirmIconNrvAppear));\n}\n',
               b'    initNerve(GET_NERVE_ANON(MiiConfirmIconNrvAppear));\n'
               b'    if (std::getenv("PETARI_V1")) kill();\n}\n')],
}
