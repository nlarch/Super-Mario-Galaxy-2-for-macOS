# titre-attente (8 novembre, integration) : a charger juste apres claude-audio/titre-son_patch.py.
# titre-son ne lance plus STM_TITLE en V1 (G2 n'a pas d'etape BgmPrepare : nerfs LogoFadein, LogoWait, LogoDisplay, Decide, Dead),
# mais exeBgmPrepare attendait encore MR::isPreparedStageBgm(), jamais vrai sans flux : titre fige apres TitleSequence.BgmPrepare
# sur c189 (p-creer, boucle, prologue). En V1, on passe donc tout de suite au logo, comme G2.
PATCHES["TitleSequenceProduct"]["edits"].append((b"    if (MR::isPreparedStageBgm()) {\n        setNerve(GET_NERVE_ANON(TitleSequenceProductLogoFadein));\n",
    b"    if (gV1TitreMusique || MR::isPreparedStageBgm()) {\n        setNerve(GET_NERVE_ANON(TitleSequenceProductLogoFadein));\n"))
