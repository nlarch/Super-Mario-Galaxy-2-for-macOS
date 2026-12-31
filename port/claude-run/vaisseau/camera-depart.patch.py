# Vaisseau, caméra (8 novembre) : MarioFaceEndStartPosCameraSetter porté (V1EndStartPosCameraSetter, fin de la caméra de départ).
# À charger après passages.patch.py (même point d'insertion que ChangeRoom dans NameObjFactory).
PATCHES["V1ShipEndStartPosCameraSetter"] = {"source": RUN / "vaisseau/MarioFaceEndStartPosCameraSetter.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1EndStartPosCameraSetter(const char*);\n"
_anc = b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "ChangeRoom")) {\n'
_n = 0
for _k, (_o, _v) in enumerate(PATCHES["NameObjFactory"]["edits"]):
    if _anc in _v:
        PATCHES["NameObjFactory"]["edits"][_k] = (_o, _v.replace(_anc,
            b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "MarioFaceEndStartPosCameraSetter")) {\n'
            b'                static const Name2CreateFunc v1EndStartPosCameraSetter = {"MarioFaceEndStartPosCameraSetter", createV1EndStartPosCameraSetter, nullptr};\n'
            b'                return &v1EndStartPosCameraSetter;\n'
            b'            }\n' + _anc)); _n += 1
if _n != 1:
    sys.exit("camera-depart : point d'insertion ChangeRoom introuvable (%d)" % _n)

# Effet de la démo d'arrivée absente (8 novembre) : dans le jeu, la démo tient la caméra d'événement dès l'arrivée, la caméra de jeu
# n'applique donc jamais le réglage de départ ; à la fin de la démo, updateNormal (DOL 0x80121A20) trouve un réglage courant vide et
# prend la caméra par défaut (setNullCamera), derrière Mario comme dans Dolphin (dv1/t6). Ici, le setter lève un drapeau avant
# MR::endStartPosCamera, et CameraManGame::endStartPosCamera oublie alors le réglage déjà appliqué (s:0005 au vrai retour).
_cmg = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Camera/CameraManGame.cpp",
    "object": "CameraManGame.cpp.o", "recipe": "compile-lms.json",
    "prefix": b"#include <cstdio>\n#include <cstdlib>\nbool gV1FinDepartSansReglage = false;\n",
    "edits": [(b"void CameraManGame::endStartPosCamera() {\n    mIsStartPosActive = false;\n    mInterpolateOffCounter = 0;\n}\n",
               b"void CameraManGame::endStartPosCamera() {\n    mIsStartPosActive = false;\n    mInterpolateOffCounter = 0;\n"
               b"    if (gV1FinDepartSansReglage) {\n        gV1FinDepartSansReglage = false;\n        mChunk = nullptr;\n"
               b"        std::fprintf(stderr, \"[v1-camera-depart] reglage de depart oublie : camera par defaut\\n\");\n    }\n}\n")],
}
if "CameraManGame" in PATCHES:
    PATCHES["CameraManGame"]["edits"] += _cmg["edits"]
    PATCHES["CameraManGame"]["prefix"] += b"bool gV1FinDepartSansReglage = false;\n"
else:
    PATCHES["CameraManGame"] = _cmg
# ChangeRoom (unité de cap-v1, claude-v1/etape8/ChangeRoom.src.cpp) : sa sphère de clipping (rayon 300 de son InitActor) est centrée
# sur son point de placement (0,0,200), au centre de la planète, alors que son modèle (la place à la rose des vents) est sur le pont,
# vers y=2100. Caméra tournée vers l'avant (zone c:0001, c188t3) : sphère hors champ, place non dessinée, trou noir sur le noyau.
# La sphère contient désormais la boîte englobante du modèle (8 novembre).
_cr = b'    MR::connectToSceneMapObj(this);\n    initSound(4, false);\n'
if not any(_cr == _o for _o, _v in PATCHES["ChangeRoom"]["edits"]):
    PATCHES["ChangeRoom"]["edits"].append((_cr, b'    MR::connectToSceneMapObj(this);\n    MR::setClippingTypeSphereContainsModelBoundingBox(this, 300.0f);\n    initSound(4, false);\n'))
