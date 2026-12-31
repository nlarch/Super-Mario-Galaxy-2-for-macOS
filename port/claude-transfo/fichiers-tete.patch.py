# Écran de fichiers : la tête du fichier choisi reste de face (12 novembre 2026, port-messages ; écart G2 de docs/ecarts-dolphin.md).
# A charger après la boucle des unités héritées de claude-run/patches.py (PORT défini). Ne modifie aucun fichier livré :
# compile FileSelectItem.cpp (source héritée du port) avec deux éditions.
#
# Vu dans le DOL :
#   - FileSelector, étape de confirmation du fichier (0x80251AB0) : turnToFront(40) (0x8024D000), puis aussitôt 0x8024CFE0,
#     qui coupe la rotation libre (drapeau +0x168 = 1, +0x158 = 1, vitesse +0x164 = 0). C'est le seul appel de turnToFront.
#   - FileSelectItem::updateRotate (0x8024D8F0) : le demi-tour vers la face (durée +0x16C > 0) passe même quand la rotation
#     libre est coupée ; seule la rotation libre (vitesse au moins 0,5 degré par image) teste le drapeau.
# Le port ne coupait jamais la rotation libre et sortait de updateRotate dès que le drapeau était posé. Après le demi-tour,
# la tête reprenait donc sa rotation lente et finissait vue de dos (Dolphin : de face, p02-fichier-tete.jpg).
# Correctif : turnToFront fait aussi le travail de 0x8024CFE0 (appelé juste après dans le G2), et le demi-tour passe avant le
# test du drapeau.
_FSI = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Map/FileSelectItem.cpp"
PATCHES.setdefault("FileSelectItem", {"source": _FSI, "object": "FileSelectItem.cpp.o", "edits": [],
                                      "extra_include": str(PORT / "include")})
PATCHES["FileSelectItem"]["edits"] = PATCHES["FileSelectItem"]["edits"] + [
    (b"void FileSelectItem::turnToFront(s32 angle) {\n    _168 = angle;\n    _16C = 0;\n}\n",
     b"void FileSelectItem::turnToFront(s32 angle) {\n    _168 = angle;\n    _16C = 0;\n"
     b"    // G2 0x8024CFE0, appele juste apres turnToFront (0x80251AB0) : rotation libre coupee, vitesse nulle.\n"
     b"    mIsInvalidRotate = true;\n    _154 = 1;\n    _160 = 0.0f;\n}\n"),
    (b"void FileSelectItem::updateRotate() {\n    if (mIsInvalidRotate) {\n        return;\n    }\n\n    const s32 duration = _168;\n",
     b"void FileSelectItem::updateRotate() {\n    const s32 duration = _168;\n"
     b"    // G2 0x8024D8F0 : le demi-tour vers la face passe meme rotation coupee.\n"
     b"    if (mIsInvalidRotate && duration <= 0) {\n        return;\n    }\n\n"),
]
# Après la création d'un fichier, le port suit le chemin du G1 (choix du Mii) et arrive à FileConfirm sans passer par
# FileConfirmStart : la tête n'était jamais tournée. Vu dans Dolphin (film de création de fichier, p02-fichier-tete.jpg) :
# après la création, l'écran de confirmation montre la tête de face. Supposé (chemin G2 de création non lu dans le DOL) :
# même demi-tour de 40 images que 0x80251AB0, posé à la première image de FileConfirm (sans effet visible si la tête est déjà de face ;
# coupe aussi la rotation libre, qui reprenait sinon après la création).
PATCHES["FileSelector"]["edits"] = PATCHES["FileSelector"]["edits"] + [
    (b'void FileSelector::exeFileConfirm() {\n    if (MR::isFirstStep(this)) {\n        FILE_SELECTOR_MILESTONE("FileSelector.FileConfirm");\n',
     b'void FileSelector::exeFileConfirm() {\n    if (MR::isFirstStep(this)) {\n        FILE_SELECTOR_MILESTONE("FileSelector.FileConfirm");\n'
     b'        if (_B4 && _B4->_168 <= 0) _B4->turnToFront(40);\n'),
]
