# Prologue, lettre de Peach -> page 1 (11 novembre 2026). A charger apres claude-transfo/prologue-demos.patch.py.
# Ne modifie aucun fichier livre ; ajoute l'unite DemoPlayerKeeper (source du port, edits actifs seulement sous PETARI_V1).
# Ecart vu (claude-v1/p203, film fl-d2 contre Dolphin captures/seq/pro-0257, pro-0258) : apres la page tournee, le port montre
# Mario debout sur la page du chateau pendant environ 1 s, puis il disparait et sort du tuyau ; Dolphin montre la page vide
# jusqu'au tuyau.
# Cause : colonne « Visible » (hachage JMap 0x7f0a8852) de la fiche Player des demos G2, absente du DemoPlayerKeeper SMG1 du port.
# Preuve (DOL) :
#  - constructeur 0x80139480 (__ct__16DemoPlayerKeeper) : lignes de 16 octets, PartName, PosName, BckName, puis Visible
#    (getCsvDataS32 0x8004C7D0) si la colonne existe (hasCsvItem 0x8004CC60), sinon -1 ;
#  - execution 0x80139800 : PosName (setPlayerPosOnGroundAndWait), BckName, puis Visible 0 -> MR::hidePlayer (0x80050FD0),
#    1 -> MarioAccess::show (0x803B5FB0), -1 -> rien.
# Donnees du disque (DemoLetterFromPeachPlayer) : partie « 空 » Visible 0, sous-partie « マリオ表示 » (pas 10 de « マリオ出現 »)
# Visible 1. Les autres demos du prologue n'ont que -1.
_DEMO25_VIS = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/demo-profile-v25"
_DEMOSRC_VIS = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Demo"
assert "DemoPlayerKeeper" not in PATCHES, "v1-demo-visible : DemoPlayerKeeper deja dans PATCHES"
PATCHES["DemoPlayerKeeper"] = {
    "source": _DEMOSRC_VIS / "DemoPlayerKeeper.cpp",
    "object": "DemoPlayerKeeper.cpp.o",
    "extra_include": str(_DEMO25_VIS / "include"),
    "prefix": b"#include <cstdio>\n#include <cstdlib>\n",
    "edits": [
        (b'DemoPlayerKeeper::DemoPlayerKeeper(const DemoExecutor* pExecutor)',
         b'namespace {\n'
         b'    // Colonne Visible du G2, rangee a part pour garder la structure DemoPlayerInfo du port.\n'
         b'    struct V1VisibleJoueur { const DemoPlayerInfo* info; s32 visible; };\n'
         b'    V1VisibleJoueur sV1Visibles[256];\n'
         b'    int sV1NbVisibles = 0;\n'
         b'    s32 v1VisibleJoueur(const DemoPlayerInfo* info) {\n'
         b'        for (int i = 0; i < sV1NbVisibles; ++i) if (sV1Visibles[i].info == info) return sV1Visibles[i].visible;\n'
         b'        return -1;\n'
         b'    }\n'
         b'}\n\n'
         b'DemoPlayerKeeper::DemoPlayerKeeper(const DemoExecutor* pExecutor)'),
        (b'        MR::getCsvDataStrOrNULL(&playerinfo->mBckName, map, "BckName", i);\n',
         b'        MR::getCsvDataStrOrNULL(&playerinfo->mBckName, map, "BckName", i);\n'
         b'        if (std::getenv("PETARI_V1") && map != nullptr && map->searchItemInfo("Visible") >= 0) {\n'
         b'            s32 visible = -1;\n'
         b'            MR::getCsvDataS32(&visible, map, "Visible", i);\n'
         b'            if (visible != -1) {\n'
         b'                if (sV1NbVisibles >= 256) OSPanic(__FILE__, __LINE__, "trop de lignes Visible (256)");\n'
         b'                sV1Visibles[sV1NbVisibles].info = playerinfo; sV1Visibles[sV1NbVisibles].visible = visible; ++sV1NbVisibles;\n'
         b'            }\n'
         b'        }\n'),
        (b'    if (pPlayerInfo->mBckName != nullptr) {\n        MR::startBckPlayer(pPlayerInfo->mBckName);\n    }\n',
         b'    if (pPlayerInfo->mBckName != nullptr) {\n        MR::startBckPlayer(pPlayerInfo->mBckName);\n    }\n'
         b'    const s32 v1Visible = v1VisibleJoueur(pPlayerInfo);\n'
         b'    if (v1Visible == 0) MR::hidePlayer();\n'
         b'    else if (v1Visible == 1) MR::showPlayer();\n'
         b'    if (v1Visible != -1) std::fprintf(stderr, "[v1-demo-visible] Mario %s (Visible %d)\\n", v1Visible ? "montre" : "cache", int(v1Visible));\n'),
    ],
}
