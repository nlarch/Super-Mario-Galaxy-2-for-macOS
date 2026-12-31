# V1 étape 6 : vaisseau scénario 1. Sous PETARI_V1 seulement.
# À exécuter depuis patches.py après v1-etape5.patch.py.
# Saut de test : PETARI_V1_VAISSEAU=IMAGE va de l'écran de fichiers au vaisseau, sans étoile ni sauvegarde.
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'void v1AllerAuVaisseau() {\n',
     b'void v1VaisseauSansEtoile() {\n'
     b'    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;\n'
     b'    if(!controller||controller->isExistRequest())return;\n'
     b'    gV1SceneOrdinaire=false;started.store(false);\n'
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("MarioFaceShipGalaxy");\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n'
     b'    std::fprintf(stderr,"[v1] saut de test vers le vaisseau\\n");\n'
     b'}\n'
     b'void v1AllerAuVaisseau() {\n'),
    (b'        if(saut&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau(',
     b'        {static unsigned iv=0;const char* sv=std::getenv("PETARI_V1_VAISSEAU");if(sv&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++iv==unsigned(std::atoi(sv))){v1VaisseauSansEtoile();return;}}\n'
     b'        {static unsigned it=0;if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"MarioFaceShipGalaxy")&&++it%120==1){const TVec3f& p=*MR::getPlayerPos();std::fprintf(stderr,"[v1-vaisseau] image=%u mario=%.0f,%.0f,%.0f\\n",it,p.x,p.y,p.z);}}\n'
     b'        if(saut&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau('),
    (b'void v1AllerAuNiveau(bool selection);\nvoid v1AllerAuVaisseau();\n',
     b'void v1AllerAuNiveau(bool selection);\nvoid v1AllerAuVaisseau();\nvoid v1VaisseauSansEtoile();\n'),
]
# Décor du vaisseau : au scénario 1, la planète affichée est MarioFacePlanetPrevious (MarioFaceShipPlanet attend l'interrupteur 0).
# Créés en PlanetMap (modèle et collision de leur archive, chemin déjà éprouvé au niveau) : AutoMakeMapObj du DOL est absent du code G1 lié, et le SimpleMapObj lié ne sert qu'AsteroidB.
_V1D = b'std::getenv("PETARI_V1")'
_DECOR = [(b"MarioFacePlanetPrevious", b"PlanetMap"), (b"MarioFaceShipChimney", b"PlanetMap"), (b"MarioFaceShipJet", b"PlanetMap"),
          (b"MarioFaceShipPlanetCore", b"PlanetMap"), (b"MarioFaceShipRudder", b"PlanetMap")]
_bloc = b''
for _n, _c in _DECOR:
    _bloc += (b'            if (' + _V1D + b' && MR::isEqualString(pName, "' + _n + b'")) {\n'
              b'                static const Name2CreateFunc v1' + _n + b' = {"' + _n + b'", createNameObj< ' + _c + b' >, "' + _n + b'"};\n'
              b'                return &v1' + _n + b';\n'
              b'            }\n')
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (' + _V1D + b' && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    _bloc + b'            if (' + _V1D + b' && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
