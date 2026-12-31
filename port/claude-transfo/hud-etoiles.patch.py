# Icône du compteur d'étoiles (ATH) au vaisseau et sur la carte (11 novembre 2026, session port-messages, bogue de Nicolas sur c203).
# A charger n'importe où après la table PATCHES de claude-run/patches.py (unité nouvelle, aucun autre patch ne la touche).
# Ne modifie aucun fichier livré : compile layout-integration-v35/StarPieceCounter.sjis.cpp avec une seule édition.
#
# Vu dans le DOL, StarPieceCounter::exeAppear 0x80498CA0 :
#   - compteur au coin (le cas courant) : sur le vaisseau ou une carte (MR::isStageMarioFaceShipOrWorldMap, 0x80056AF0),
#     montre PicTStarPieceR (icône arc-en-ciel MyIconTotalStarPiece, total des étoiles) et cache PicNStarPieceR ;
#     ailleurs l'inverse (icône violette MyIconStarPiece).
#   - compteur au centre (mode Tico gourmand) : même choix entre PicTStarPiece et PicNStarPiece, avec le même test.
# Le port (source du G1) ne traitait pas le cas du coin : les deux icônes R étaient dessinées, la violette par-dessus,
# donc violette partout. Au centre il testait MR::isStageAstroLocation (observatoire du G1) au lieu du test du G2.
# Dolphin, vaisseau : claude-run/captures/dv1/t2.png (icône arc-en-ciel, « x15 »).
PATCHES["StarPieceCounter"] = {
    "source": BASE / "orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/layout-integration-v35/StarPieceCounter.sjis.cpp",
    "object": "StarPieceCounter.o",
    "recipe": "compile-sdi.json",
    # Déclaré comme le fait CoinCounter (même unité de mise en page) ; défini dans le port (_ZN2MR30isStageMarioFaceShipOrWorldMapEv).
    "prefix": b"namespace MR { bool isStageMarioFaceShipOrWorldMap(); }\n",
    "extra_include": str(BASE / "orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/layout-integration-v35/include"),
    "edits": [
        (b'            if (MR::isStageAstroLocation()) {\n'
         b'                MR::showPaneRecursive(this, "PicTStarPiece");\n'
         b'                MR::hidePaneRecursive(this, "PicNStarPiece");\n'
         b'            } else {\n'
         b'                MR::showPaneRecursive(this, "PicNStarPiece");\n'
         b'                MR::hidePaneRecursive(this, "PicTStarPiece");\n'
         b'            }\n',
         b'            if (MR::isStageMarioFaceShipOrWorldMap()) {  // G2 0x80498CA0\n'
         b'                MR::showPaneRecursive(this, "PicTStarPiece");\n'
         b'                MR::hidePaneRecursive(this, "PicNStarPiece");\n'
         b'            } else {\n'
         b'                MR::showPaneRecursive(this, "PicNStarPiece");\n'
         b'                MR::hidePaneRecursive(this, "PicTStarPiece");\n'
         b'            }\n'),
        (b'            MR::showPaneRecursive(this, "StarPieceCounter");\n'
         b'            MR::hidePaneRecursive(this, "TSPieceCounter");\n',
         b'            MR::showPaneRecursive(this, "StarPieceCounter");\n'
         b'            MR::hidePaneRecursive(this, "TSPieceCounter");\n'
         b'            // G2 0x80498CA0 : icone total (arc-en-ciel) au vaisseau et sur la carte, sinon icone normale.\n'
         b'            if (MR::isStageMarioFaceShipOrWorldMap()) {\n'
         b'                MR::showPaneRecursive(this, "PicTStarPieceR");\n'
         b'                MR::hidePaneRecursive(this, "PicNStarPieceR");\n'
         b'            } else {\n'
         b'                MR::showPaneRecursive(this, "PicNStarPieceR");\n'
         b'                MR::hidePaneRecursive(this, "PicTStarPieceR");\n'
         b'            }\n'),
    ],
}
