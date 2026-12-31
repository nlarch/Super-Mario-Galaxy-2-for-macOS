# Sons d'objets muets (retour de Nicolas sur c184, V1 et normal). A brancher apres sons4_patch.py.
# 1. Etoile : le portage G2 de PowerStar joue tous ses sons par MR::startActionSound (apparition AppearBossFormer et
#    AppearBossLatter, SyPowStarAppear, bourdonnement OjLvPowStarExist, SyStarGet), mais PortagesMac en faisait un stub vide.
#    On le branche sur le lecteur ActionSound (AudG2ActionSound : ligne ObjName + TriggerName, type de son de la table),
#    et PowerStar rejoint la liste des acteurs suivis.
PATCHES["AudG2Action"]["edits"].append((b'"StarPieceCluster", "RestartObj", "PetitPorter"};',
                                        b'"StarPieceCluster", "RestartObj", "PetitPorter", "PowerStar"};'))
PATCHES["PortagesMac"]["prefix"] = PATCHES["PortagesMac"].get("prefix", b"") + b"class LiveActor;\nbool AudG2ActionSound(const LiveActor*, const char*);\n"
PATCHES["PortagesMac"]["edits"].append((
    b'    void startActionSound(const LiveActor*, const char*, s32, s32, s32) {}\n',
    b'    void startActionSound(const LiveActor* pActor, const char* pTrigger, s32, s32, s32) { AudG2ActionSound(pActor, pTrigger); }\n'))
# 2. Ondes : d'apres SoundIdToInstList, SE_OJ_PETIT_PORTER_START_WARP et _INVALIDATED demandent le jeu 26 ;
#    SE_SY_PETIT_PORTER_HURRYUP, SE_BM_BD_PAKKUN_DEMO_SHAKE et SE_OJ_P_STAR_APPEAR_LONG_ST demandent le jeu 51.
#    Aucun des deux n'etait charge dans le niveau.
PATCHES["AudSceneMgr"]["edits"].append((b"    for (s32 ws : {19, 20, 55, 57, 58, 59}) mgr->mSectionHeap->loadWaveArc(ws);\n",
                                        b"    for (s32 ws : {19, 20, 26, 51, 55, 57, 58, 59}) mgr->mSectionHeap->loadWaveArc(ws);\n"))
