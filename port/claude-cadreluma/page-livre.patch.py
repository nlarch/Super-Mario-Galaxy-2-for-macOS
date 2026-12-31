# Pages du livre du prologue : icône A et lignes alignées comme au G2 (12 novembre 2026, claude-cadreluma).
# À charger après claude-cadreluma/fin-livre-libre.patch.py.
#
# Écarts (docs/ecarts-dolphin.md, p03-livre-page.jpg ; films claude-ecarts d-prologue-1 f-0099..0108, p-prologue 227..236) :
# 1. Dolphin montre A en bas à droite de chaque page de la démo d'ouverture (« Now, let me tell you… », « Shimmering
#    stardust… », lettre de Peach). Le port n'en montre aucun.
# 2. Dolphin aligne les lignes à gauche dans un bloc centré ; le port centre chaque ligne.
# (L'étoile filante n'est pas un écart : elle est animée de la même façon des deux côtés, haut droite -> bas gauche ; le
# relevé compare deux instants différents.)
#
# DOL, 1 (icône A) :
# - 0x80141340 (OpeningDemoObj, attente de A) -> 0x801477D0 -> 0x804A0430 (StoryBookText, bouton seul) : comme le port,
#   requestMovementOn(icône) puis nerf WaitButton ; c'est ce nerf qui ouvre l'icône (openWithoutMessage).
# - 0x80459240 executeStopCategoriesDemoCommon (SceneNameObjMovementController) appelle 0x80147390 : si le livre existe
#   (isExistSceneObj 0x89), requestMovementOn(livre) (0x8004B800) et requestMovementOn(texte du livre, +0x94) (0x80339860).
#   Au G2, le texte du livre bouge donc pendant toutes les démos. Le port (SMG1) n'a pas cet appel : pendant la démo
#   d'ouverture, StoryBookText reste suspendu, son nerf WaitButton ne tourne pas, l'icône ne s'ouvre jamais.
#   (Dans les démos du livre, MeetTicoBaby et suivantes, prologue-attente et attente-parties remettaient déjà le texte en
#   mouvement à la main : c'est pourquoi A y était visible.)
# DOL, 2 (alignement) :
# - nw4r::lyt::TextBox::TextBox 0x805A97B0 : octet +0x55 du bloc txt1 (textAlignment) & 3 -> bits 5-6 de +0x101.
# - DrawSelf 0x805A9DA0 : par ligne, décalage = (largeur du bloc - largeur de la ligne) x m, avec m = 0 (1, gauche),
#   0,5 (2, centre), 1 (3, droite), sinon selon la position horizontale (0, synchronisé).
#   Le TextBox du port ne lit pas cet octet (Init le met à 0) et MakeDrawFlag ne suit que la position horizontale.
#   PrologueText.brlyt : TxtText00/01 et ShaText00/01, textPosition 4 (centre), textAlignment 1 (gauche).
#
# Port :
# - SceneNameObjMovementController (unité nouvelle, legacy-sjis build-v2) : executeStopCategoriesDemoCommon appelle
#   v1LivreMouvementDemo (0x80147390) après pauseOffTalkDirector, comme au G2 (après 0x8037A370).
# - StoryBookDemo : v1LivreMouvementDemo = livre de l'étape courante -> requestMovementOn(livre) et texte du livre.
# - lyt_textBox (unité ajoutée au lien, remplace le membre de libpetari_game_libraries.a) : textAlignment lu dans le bloc ;
#   MakeDrawFlag : 1 -> gauche, 2 -> centre, 3 -> droite, 0 -> position horizontale (comme avant).
#   Ce changement vaut pour toutes les mises en page dont l'alignement diffère de la position : c'est le comportement du G2.
# Retours à l'ancien comportement : PETARI_V1_LIVRE_FIGE_DEMO=1 (texte du livre suspendu par les démos),
# PETARI_TEXTE_SANS_ALIGNEMENT=1 (alignement ignoré).

_SB = PATCHES["StoryBookDemo"]
if not any(b"v1LivreAttendDemo" in n for _, n in _SB.get("edits", [])):
    sys.exit("page-livre : charger après fin-livre-libre.patch.py")
_SB["edits"] = _SB["edits"] + [
    (b"void v1LivreTournerPageDemo() {\n",
     b"// 0x80147390 (appele par executeStopCategoriesDemoCommon 0x80459240) : livre et texte du livre restent en mouvement.\n"
     b"void v1StoryBookTextMouvement(V1StoryBookText*);\n"
     b"void v1LivreMouvementDemo() {\n"
     b"    if (!v1LivreExiste() || std::getenv(\"PETARI_V1_LIVRE_FIGE_DEMO\")) return;\n"
     b"    MR::requestMovementOn(sBook);\n"
     b"    if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);\n"
     b"    static bool sDit = false;\n"
     b"    if (!sDit) { sDit = true; std::fprintf(stderr, \"[v1-page] arret de demo : livre et texte du livre gardes en mouvement (0x80147390)\\n\"); }\n"
     b"}\n"
     b"void v1LivreTournerPageDemo() {\n"),
]

# 3. Ciel de la page (nuage au centre dans le port, à droite dans Dolphin) : PeachPrologueSky.arc contient
#    PeachPrologueSky.btk (matériau 0 : échelle U 1,6 et défilement U 1 -> -1 ; matériau 1 : défilement U 2 -> -2 ; 12 000
#    images, en boucle). Le ModelObj du G2 démarre les animations du nom du modèle (0x8023C540 -> initActor -> 0x8000CDAC
#    tryStartAllAnim, comme pour le tuyau, claude-village/tuyau) ; le ModelObj du port ne le fait pas : texture à l'échelle 1,
#    immobile, d'où le nuage déplacé.
_O = PATCHES["OpeningDemoObj"]
_O["edits"] = _O.get("edits", []) + [
    (b"    mCiel->appear();\n",
     b"    MR::tryStartAllAnim(mCiel, \"PeachPrologueSky\");  // page-livre : G2 initActor 0x8000CDAC (btk du ciel)\n"
     b"    mCiel->appear();\n"),
]

# Remplace l'approximation de claude-village/koopa/texte.patch.py (requestMovementOn du texte à l'ouverture d'un texte de
# démo) par la logique du G2 ci-dessus (à chaque arrêt de démo) ; la trace de texte.patch.py est gardée.
_T = PATCHES["StoryBookText"]
_n = len(_T["edits"])
_T["edits"] = [(a, n) for a, n in _T["edits"] if b"PETARI_V1_TEXTE_SANS_MOUVEMENT" not in n]
if len(_T["edits"]) != _n - 1:
    sys.exit("page-livre : approximation de texte.patch.py introuvable (charger après claude-village/koopa/texte.patch.py)")

_LEG = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src"
PATCHES["SceneNameObjMovementController"] = {
    "source": _LEG / "Game/Scene/SceneNameObjMovementController.cpp",
    "object": "SceneNameObjMovementController.cpp.o",
    "prefix": b"void v1LivreMouvementDemo();\n",
    "edits": [
        (b"        MR::pauseOffTalkDirector();\n",
         b"        MR::pauseOffTalkDirector();\n"
         b"        v1LivreMouvementDemo();  // G2 0x80459240 -> 0x80147390\n"),
    ],
}

PATCHES["LytTextBox"] = {
    "source": _LEG / "nw4r/lyt/lyt_textBox.cpp",
    "object": "",
    "add": True,
    "edits": [
        (b"#include <cstdio>\n", b"#include <cstdio>\n#include <cstdlib>\n"),
        (b"            mTextPosition = pBlock->textPosition;\n",
         b"            mTextPosition = pBlock->textPosition;\n"
         b"            mBits.textAlignment = pBlock->textAlignment & 3;  // G2 0x805A97B0 : octet +0x55 & 3\n"),
        (b"        u32 TextBox::MakeDrawFlag() const {\n            u32 flag = 0;\n",
         b"        u32 TextBox::MakeDrawFlag() const {\n            u32 flag = 0;\n"
         b"            // G2 0x805A9DA0 : alignement des lignes 1 gauche, 2 centre, 3 droite ; 0 suit la position horizontale.\n"
         b"            static const bool sSansAlignement = std::getenv(\"PETARI_TEXTE_SANS_ALIGNEMENT\") != nullptr;\n"
         b"            if (!sSansAlignement && GetTextAlignment() != 0) {\n"
         b"                if (GetTextAlignment() == 2) flag |= 1;\n"
         b"                else if (GetTextAlignment() == 3) flag |= 2;\n"
         b"                return flag;\n"
         b"            }\n"),
    ],
}
