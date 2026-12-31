# Prologue, étoile de propulsion présente avant la transformation du Luma (débrief de Nicolas sur c204, 11 novembre 2026,
# partie claude-run/partie-v1-20261111-124158). À charger après claude-transfo/prologue-demos.patch.py (unité DemoActionKeeper).
# Ne modifie aucun fichier livré ; edits actifs seulement sous PETARI_V1.
#
# Cause : les tests « la démo fera apparaître / appellera un foncteur / posera un nerf sur cet acteur » du port gardent la
# numérotation SMG1 des actions (0 apparition, 2 foncteur, 3 nerf). Les fiches G2 utilisent 1, 3 et 4 (prologue-demos l'a déjà
# corrigé pour l'exécution des actions, pas pour ces tests). La SuperSpinDriver de la démo « スピンドライバ初出 » (action 1 à la
# sous-partie « スピンドライバ出現 », pas 90 de « 黄チコ変身 ») n'était donc pas reconnue comme apparaissant par la démo : son
# initAppearState la faisait apparaître dès le chargement, au lieu de la laisser morte jusqu'à l'action.
# Preuve (DOL) : DemoActionKeeper 0x80134AC0 -> isRegisteredDemoAction(acteur, 1) ; 0x80134AD0 -> (acteur, 3) ;
# 0x80134AE0 -> (acteur, 4) ; appelés par DemoDirector 0x80137F50 / 0x80137F70 / 0x80137F90, eux-mêmes par
# DemoFunction::isRegisteredDemoActionAppear 0x80138E90 et isRegisteredDemoActionNerve 0x80138F10.
_DAK = PATCHES["DemoActionKeeper"]
_DAK["prefix"] = _DAK.get("prefix", b"") + b"#include <cstdlib>\n"
_DAK["edits"] += [
    (b'    return isRegisteredDemoAction(pActor, 0);\n',
     b'    return isRegisteredDemoAction(pActor, std::getenv("PETARI_V1") ? 1 : 0);   // G2 0x80134AC0\n'),
    (b'    return isRegisteredDemoAction(pActor, 2);\n',
     b'    return isRegisteredDemoAction(pActor, std::getenv("PETARI_V1") ? 3 : 2);   // G2 0x80134AD0\n'),
    (b'    return isRegisteredDemoAction(pActor, 3);\n',
     b'    return isRegisteredDemoAction(pActor, std::getenv("PETARI_V1") ? 4 : 3);   // G2 0x80134AE0\n'),
]
