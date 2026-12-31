# V1 étape 7 : carte WorldMap01Galaxy, curseur, verrous (galaxies-v1.txt), choix de IslandFleetGalaxy et retour au vaisseau.
# Sous PETARI_V1 seulement. À exécuter depuis patches.py après les patchs V1 déjà intégrés (vaisseau, transfo).
PATCHES["WorldMapV1"] = {"source": BASE / "claude-carte/WorldMapV1.src.cpp", "object": "", "add": True, "edits": [],
                         "extra_include": str(WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/libs/JSystem/include")}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1WorldMap(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "WorldMap01Model")) {\n'
    b'                static const Name2CreateFunc v1Map = {"WorldMap01Model", createV1WorldMap, "WorldMap01Model"};\n'
    b'                return &v1Map;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
# « To Starship Mario » : retour au vaisseau, scénario 1, sans nouvelle étoile ni sauvegarde.
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'void v1AllerAuVaisseau() {\n',
     b'void v1RetourAuVaisseau() {\n'
     b'    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;\n'
     b'    if(!controller||controller->isExistRequest())return;\n'
     b'    gV1SceneOrdinaire=false;started.store(false);\n'
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("MarioFaceShipGalaxy");\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n'
     b'    std::fprintf(stderr,"[v1] retour de la carte au vaisseau\\n");\n'
     b'}\n'
     b'void v1AllerAuVaisseau() {\n'),
]
# Test seulement : PETARI_V1_SCENARIO_AUTO=IMAGE choisit la première étoile à cette image de l'attente de sélection, comme A sans pointeur.
PATCHES["ScenarioSelectLayout"]["edits"].append((
    b'    if (trySelect()) {\n        std::fprintf(stderr, "[scenario] choix scenario=%d\\n", int(mSelectedScenarioNo));\n',
    b'    if (trySelect() || (std::getenv("PETARI_V1_SCENARIO_AUTO") && MR::isStep(this, std::atoi(std::getenv("PETARI_V1_SCENARIO_AUTO"))) && (mSelectedScenarioNo = 1) > 0)) {\n'
    b'        std::fprintf(stderr, "[scenario] choix scenario=%d\\n", int(mSelectedScenarioNo));\n'))
