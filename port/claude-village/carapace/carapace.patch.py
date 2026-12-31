# Prologue, démo « ピーチ誘拐 » (MeetKoopa) : Bowser qui parle mais dont on ne voit que la carapace (12 novembre 2026, partie de
# Nicolas sur c208, claude-run/partie-v1-20261111-233453). A charger après claude-v1/v1-demo-camera-livre.patch.py (qui crée
# PATCHES["DemoTalkAnimCtrl"]) et après claude-cadreluma/attente-parties.patch.py. Ne modifie aucun fichier livré : ajoute
# un edit à PATCHES["DemoTalkAnimCtrl"].
#
# Vu (copie de c208, A toutes les 200 images comme un joueur qui lit) : dans les parties où Bowser parle (クッパ会話,
# partie 4 ; クッパ、会話2, partie 7), la démo ne s'arrête pas sur le texte : elle file dans la partie suivante pendant que
# le texte est encore affiché. Après クッパ、会話2 vient クッパ消える : Bowser se retourne pour partir, et la caméra montre sa
# carapace pendant qu'il « parle ». Avec A toutes les 40 images (étape village), le défaut passe presque inaperçu.
# Sonde (sonde.patch.py, trace [v1-carapace]) : dans ces deux parties seulement, pause = 1 pendant une image puis 0.
#
# Cause : Bowser est le seul de la distribution à avoir un contrôleur de démo « pour la scène » (initForScene, avec caméra,
# claude-v1/v1-koopa-camera.patch.py). Le DemoTalkAnimCtrl du port est celui du G1 : dans une partie « Talk », updatePause
# met la démo en pause à (durée - 2) et la reprend dès qu'aucun message système n'est ouvert (isSystemTalking). Le texte du
# livre n'est pas un message système : la pause posée par attente-parties est levée à l'image suivante.
# DOL : dans le G2, cette fonction est 0x8013C160 (appelée par 0x8013BD30) : pause à (durée - 2) sur WaitUserInputFlag
# (+0x32, recopié par 0x8013C400), reprise quand ni message (0x80021190), ni fenêtre (0x80479C90), ni texte du livre
# (0x801475F0) ne vivent. C'est exactement ce que porte déjà attente-parties dans DemoExecutor::movement.
# Correctif : sous PETARI_V1 (et hors PETARI_V1_PARTIES_DIRECT, qui rend l'ancien comportement), l'updatePause du G1 n'est
# plus appelé ; la pause et la reprise restent celles d'attente-parties (0x8013C160). Désactivable : PETARI_V1_CARAPACE_G1=1.
# Supposé : aucune démo du prologue n'a besoin de la reprise du G1 sur message système (attente-parties ne compte que les
# textes du livre ; aucune démo du livre n'ouvre de message ni de fenêtre).
PATCHES["DemoTalkAnimCtrl"]["edits"] = PATCHES["DemoTalkAnimCtrl"]["edits"] + [
    (b'    if (_35 && _36) {\n        updatePause();\n    }\n',
     b'    // carapace.patch.py : au G2, la pause de partie est 0x8013C160 (attente-parties, DemoExecutor) ; pas la reprise du G1.\n'
     b'    if (_35 && _36 && !(std::getenv("PETARI_V1") && !std::getenv("PETARI_V1_PARTIES_DIRECT") && !std::getenv("PETARI_V1_CARAPACE_G1"))) {\n'
     b'        updatePause();\n'
     b'    }\n'),
]
