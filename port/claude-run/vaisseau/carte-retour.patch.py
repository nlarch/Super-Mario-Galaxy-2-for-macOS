# Retour de la carte au vaisseau (8 novembre) : scénario 2, plus 1. DOL 0x804D63F0 : vers MarioFaceShipGalaxy avec un scénario non
# fixé (-1, cas de la carte), le jeu prend 2 ; le scénario 1 ne sert qu'au retour d'un niveau avec une étoile neuve (retour-niveau).
# Avec 1, Nicolas retrouvait au retour de la carte le vaisseau d'avant la transformation (sonde carte1-c188, capture 90 s).
# À charger après claude-carte/carte.patch.py.
_av = b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n    controller->requestChangeScene();\n    std::fprintf(stderr,"[v1] retour de la carte au vaisseau\\n");\n'
_ap = b'    controller->mNextSceneControlInfo.mScenarioNo=2;controller->mNextSceneControlInfo.mSelectedScenarioNo=2;\n    controller->requestChangeScene();\n    std::fprintf(stderr,"[v1] retour de la carte au vaisseau, scenario 2\\n");\n'
_n = 0
for _k, (_o, _v) in enumerate(PATCHES["NativeMarioFixture"]["edits"]):
    if _av in _v:
        PATCHES["NativeMarioFixture"]["edits"][_k] = (_o, _v.replace(_av, _ap)); _n += 1
if _n != 1:
    sys.exit("carte-retour : retour de la carte introuvable (%d)" % _n)

# Palliatif de la carte (Mario caché, caméra fixe) retiré le 8 novembre : remplacé par claude-v1/v1-carte-dessin.patch.py de cap-v1
# (copie de l'ancienne version : carte-retour.patch.py.avec-palliatif).
