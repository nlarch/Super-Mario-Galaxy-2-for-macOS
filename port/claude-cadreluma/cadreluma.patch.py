sys.exit("cadreluma : RETIRE le 11 nov. (livre-2d.patch.py est juste, voir LIVRAISON.md)")
# Cadre du livre pendant le gros plan du Luma (11 novembre, claude-cadreluma). À charger après claude-audio/prologue-son2_patch.py
# (dernier patch qui modifie StoryBookDemo) ; il suppose la source StoryBookDemo-cadre2 (cadre.patch.py puis bandes.patch.py).
#
# Écart (noté sur p4z, avant cadre.patch.py ; à revoir sur le build courant) : pendant DemoMeetTicoBaby (page 2, Mario et le
# Luma en gros plan), page pâle et scène hors du cadre ; Dolphin e05 : scène dans la page.
#
# Cause (DOL) : ordre de dessin du livre.
# - G2 0x804518D0 : 0x80452170 (passe 3D : ... catégorie 0x33 « 絵本用キャプチャ » = capture si l'objet de scène 0x89 existe,
#   0x40, ...) puis 0x804524C0 : 0x80458930 (projection orthogonale 0x800213A0, files 0x29 et 0x2A, catégories 0x49 0x46 0x4E
#   0x47 0x4D 0x4B 0x4C 0x56 0x57 ; supposé : effets d'image et particules d'après-effet, faute de table de noms), catégories 0x42 0x50 0x51, PUIS le livre (file 0x26 à
#   fovy 15), puis 0x5C, 0x48 et la 2D. Le livre est donc dessiné après les effets d'image et les particules d'après-effet.
# - Port (StoryBookDemo-cadre2) : l'adaptateur DrawType_0x33 fait la capture ET dessine le livre. Dans GameScene::draw3D, après
#   0x33 viennent executeDrawImageEffect (bloom, BloomModel, ImageEffect), EffectDrawAfterImageEffect, 0x24 (MarioActor::drawIndirect)
#   et 0x3B : tout cela se dessine PAR-DESSUS la page. Le Luma est un modèle à bloom et sème des étincelles : la page pâlit et
#   les effets débordent du cadre (hypothèse à confirmer par la capture : Bowser et l'anneau, sans Luma au premier plan, sont justes).
# - Matériaux du livre (StoryBook.bdl, MAT3) : test Z actif (LEQUAL) sur les six matériaux, écriture Z sur les pages : comme au G2,
#   le livre reste comparé à la profondeur de la scène ; rien à changer là.
# - Caméra de la démo (DemoMeetTicoBaby.canm, 955 images) : champ fixe 37,85, caméra à 216-412 de la cible : pas de champ
#   particulier, le setFovy(15) de cadre.patch.py suffit.
#
# Correctif : la capture reste à DrawType_0x33 (avant les effets, comme la catégorie 0x33 du G2) ; le livre est dessiné par un
# second adaptateur relié à DrawType_0x3B, la dernière catégorie de GameScene::draw3D avant clearZBuffer, donc après les effets
# d'image et les particules, comme 0x804524C0.
# Supposé : l'ordre relatif du livre et de 0x24/0x3B (drawIndirect de Mario) ; au G2, ces deux catégories du port n'ont pas de
# correspondance identifiée dans 0x804524C0.
_SB = PATCHES["StoryBookDemo"]
if not str(_SB["source"]).endswith("StoryBookDemo-cadre2.src.cpp"):
    sys.exit("cadreluma : StoryBookDemo n'est pas cadre2 (charger après bandes.patch.py)")
_SB.setdefault("edits", [])
_SB["edits"] += [
    (b"                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_0x33);\n}\n",
     b"                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_0x33);\n"
     b"    // cadreluma : livre dessine apres les effets d'image (G2 0x804524C0), derniere categorie de draw3D.\n"
     b"    MR::connectToScene(MR::createDrawAdaptor(\"StoryBookDraw\", MR::Functor(this, &V1StoryBookDemo::drawBook)),\n"
     b"                       -1, MR::CalcAnimType_None, MR::DrawBufferType_None, MR::DrawType_0x3B);\n"
     b"}\n"),
    (b"    if (mCaptureRequest) captureNow();\n    drawBook();\n}\n",
     b"    if (mCaptureRequest) captureNow();\n}\n"),
]
