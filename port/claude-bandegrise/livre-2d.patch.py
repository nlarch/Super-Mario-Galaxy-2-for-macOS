# Bande grise en haut de l'écran pendant les textes du livre (claude-bandegrise, 11 novembre 2026). À charger après
# bandes.patch.py (StoryBookDemo = StoryBookDemo-cadre2.src.cpp) ; place conseillée : juste avant def main(), après texte.patch.py.
# Cause (données) : StoryBookText.brlyt, panneau TextU > PicBaseU (810x72, 98 ou 124 selon WindowSize) + PicBaseFrameU (fondu
# de 16) : matériau sans étage TEV, C0 (0,0,0,0) / C1 (0,0,0,100), texture MyBase blanche -> noir à 100/255 sous le texte du haut.
# Même bande au centre (PicBaseC) et en bas (PicBaseD, PicBaseDemo). Elle existe aussi dans le jeu d'origine.
# Cause (DOL) : GameScene::draw (0x804518D0) -> 0x804524C0 : executeDrawList2DNormal (0x80458930, file 0x46 =
# connectToSceneLayout, donc StoryBookText), files 0x42, 0x50, 0x51, PUIS le livre (objet 0x89 : loadViewMtx, setFovy(15),
# file 0x26 opaque et translucide). Le papier du livre recouvre donc la bande ; seule la partie dans la fenêtre de la page reste
# (Dolphin e05 : ciel assombri de 12 % pendant le fondu du texte, papier intact). Le port dessinait le livre dans la capture 3D
# (DrawType_0x33, GameScene::draw3D), avant toutes les mises en page : bande grise sur le papier.
# Correctif : le livre est dessiné par un second adaptateur relié à DrawType_CameraCover, première file de GameScene::draw2D
# après executeDrawList2DNormal (place du livre au G2). La capture de page reste en 0x33 (G2 : capture 0x33 dans la passe 3D).
# Retour à l'ancien dessin : PETARI_V1_LIVRE_EN_3D=1. Trace unique : « [v1-livre] cadre dessine en 2D apres les mises en page ».
_B = PATCHES["StoryBookDemo"]
if not str(_B["source"]).endswith("StoryBookDemo-cadre2.src.cpp"):
    sys.exit("livre-2d : StoryBookDemo n'est pas cadre2 (charger après bandes.patch.py)")
_B["prefix"] = _B.get("prefix", b"") + b"#include <cstdlib>\n"
_B["edits"] = _B.get("edits", []) + [
    (b"    void drawBook();\n",
     b"    void drawBook();\n    void drawBook2D();\n"),
    (b"                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_0x33);\n",
     b"                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_0x33);\n"
     b"    // G2 0x804524C0 : livre dessine apres executeDrawList2DNormal (claude-bandegrise).\n"
     b"    MR::connectToScene(MR::createDrawAdaptor(\"StoryBookDraw2D\", MR::Functor(this, &V1StoryBookDemo::drawBook2D)),\n"
     b"                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_CameraCover);\n"),
    (b"    if (mCaptureRequest) captureNow();\n    drawBook();\n}\n",
     b"    if (mCaptureRequest) captureNow();\n    if (std::getenv(\"PETARI_V1_LIVRE_EN_3D\")) drawBook();\n}\n\n"
     b"void V1StoryBookDemo::drawBook2D() {\n"
     b"    static bool sTrace2D = false;\n"
     b"    if (std::getenv(\"PETARI_V1_LIVRE_EN_3D\")) return;\n"
     b"    drawBook();\n"
     b"    if (!sTrace2D) { sTrace2D = true; std::fprintf(stderr, \"[v1-livre] cadre dessine en 2D apres les mises en page\\n\"); }\n"
     b"}\n"),
]
