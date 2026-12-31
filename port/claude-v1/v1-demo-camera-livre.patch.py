# Prologue, fin des démos qui attendent le livre (11 novembre 2026, débrief de Nicolas sur c204, partie
# claude-run/partie-v1-20261111-124158 : « après l'enlèvement de Peach, Mario se téléporte, surtout quand la page tourne ;
# devant l'étoile de propulsion, ses mouvements sont bizarres »).
# A charger après claude-transfo/prologue-attente.patch.py (unité DemoExecutor, attente du livre). Ne modifie aucun fichier
# livré ; ajoute l'unité DemoTalkAnimCtrl (source du port) et des edits actifs seulement sous PETARI_V1.
#
# Vu (film Dolphin claude-v1/captures/seq/fin-0503 à fin-0516, démo RideSpinDriver) : pendant l'attente du bouton A de la
# dernière partie (« Now! Let's go after them! », A affiché environ 3 s), la caméra de démo reste sur le gros plan de l'étoile
# et du Luma ; la page tourne ensuite sur Mario au bas du pont.
# Port (c205, claude-v1/p205, partie sf-c205, captures claude-v1/captures/fin) : dès la fin du temps de la dernière partie,
# vue fixe du pont pendant l'attente, avec Mario déjà replacé par 終了処理 (pas 119, dernier pas) ; même chose après Bowser
# dans la partie de Nicolas (image 10681 : caméra de nouveau derrière Mario, déjà replacé, avant l'appui A).
# Cause dans le port : DemoTalkAnimCtrl::updateDemo termine la caméra de démo (endAnimCamera, resetView) au dernier pas de la
# dernière partie ; prologue-attente met ensuite la démo en pause pour le livre, mais la caméra de démo est déjà rendue.
# DOL : 0x80137A70 (fin du temps, dernière partie avec texte du livre) suspend la démo pour le livre ; 0x80137860 ne termine la
# démo qu'à la fin du tournage. Supposé, non lu dans le DOL : où le G2 rend la caméra de démo pendant ce passage (le test de
# dernier pas 0x80138C70 et la fin de caméra 0x8013C290 sont les mêmes que dans le port). On reproduit ce que montre Dolphin :
# la caméra de démo est gardée (en pause, DemoTalkAnimCtrl::updateCamera) pendant l'attente, et rendue quand le livre prend la
# main (A, fermeture et tournage), avant la capture de la page suivante.
# Non porté : requestMovementOff de la distribution et de Mario pendant l'attente (0x80137A70) et leur reprise (0x80137860,
# 0x80051520).
_DEMO25_CAM = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/demo-profile-v25"
_DEMOSRC_CAM = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Demo"
assert "DemoTalkAnimCtrl" not in PATCHES, "v1-demo-camera-livre : DemoTalkAnimCtrl deja dans PATCHES"
PATCHES["DemoTalkAnimCtrl"] = {
    "source": _DEMOSRC_CAM / "DemoTalkAnimCtrl.cpp",
    "object": "DemoTalkAnimCtrl.cpp.o",
    "extra_include": str(_DEMO25_CAM / "include"),
    "prefix": b"#include <cstdio>\n#include <cstdlib>\n#include \"Game/Demo/DemoExecutor.hpp\"\n"
              b"#include \"Game/Demo/DemoActionKeeper.hpp\"\n#include \"Game/Demo/DemoTimeKeeper.hpp\"\n#include \"Game/Util/StringUtil.hpp\"\n",
    "edits": [
        (b'bool DemoTalkAnimCtrl::updateDemo() {\n',
         b'namespace {\n'
         b'    // Meme test que prologue-attente (0x80137A70) : la derniere partie porte une action de texte du livre (16, 17, 19).\n'
         b'    bool v1DemoAttendLivre(const char* pExecutorName) {\n'
         b'        DemoExecutor* e = pExecutorName != nullptr ? DemoFunction::findDemoExecutor(pExecutorName) : nullptr;\n'
         b'        if (e == nullptr || e->mActionKeeper == nullptr || e->mTimeKeeper == nullptr || e->mTimeKeeper->mNumPartInfos <= 0) return false;\n'
         b'        const char* der = e->mTimeKeeper->mMainPartInfos[e->mTimeKeeper->mNumPartInfos - 1].mPartName;\n'
         b'        for (s32 i = 0; i < e->mActionKeeper->mNumInfos; i++) {\n'
         b'            const DemoActionInfo* inf = e->mActionKeeper->mInfoArray[i];\n'
         b'            if (der != nullptr && inf->mPartName != nullptr && MR::isEqualString(inf->mPartName, der)\n'
         b'                && (inf->mActionType == 16 || inf->mActionType == 17 || inf->mActionType == 19)) return true;\n'
         b'        }\n'
         b'        return false;\n'
         b'    }\n'
         b'}\n\n'
         b'bool DemoTalkAnimCtrl::updateDemo() {\n'),
        (b'    if (DemoFunction::isDemoSuspendOrLastPartLastStep()) {\n        if (mHaveCamera) {\n            endCamera();\n        }\n',
         b'    if (DemoFunction::isDemoSuspendOrLastPartLastStep()) {\n'
         b'        if (mHaveCamera) {\n'
         b'            if (std::getenv("PETARI_V1") && v1DemoAttendLivre(_C)) {\n'
         b'                std::fprintf(stderr, "[v1-camera-livre] %s : camera de demo gardee pendant l\'attente du livre\\n", _C);\n'
         b'            } else {\n'
         b'                endCamera();\n'
         b'            }\n'
         b'        }\n'),
    ],
}

# Le livre prend la main (etat 1 -> 2 de prologue-attente : A, fermeture, tournage) : la camera de demo gardee est rendue.
PATCHES["DemoExecutor"]["edits"].append((
    b'        if (v1a.etat == 1 && occ) { v1a.etat = 2; std::fprintf(stderr, \"[v1-attente] %s : livre occupe (fermeture ou tournage)\\n\", mSheetName); }\n',
    b'        if (v1a.etat == 1 && occ) { v1a.etat = 2; std::fprintf(stderr, \"[v1-attente] %s : livre occupe (fermeture ou tournage)\\n\", mSheetName);\n'
    b'            for (DemoTalkAnimCtrl** c = mTalkAnimCtrl.begin(); c != mTalkAnimCtrl.end(); ++c) if ((*c)->mHaveCamera) {\n'
    b'                (*c)->endCamera();\n'
    b'                std::fprintf(stderr, \"[v1-camera-livre] %s : camera de demo rendue (livre occupe)\\n\", mSheetName);\n'
    b'            }\n'
    b'        }\n'))
