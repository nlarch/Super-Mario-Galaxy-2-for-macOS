# V1 étape 8 : saut de test au vaisseau scénario 2. PETARI_V1_VAISSEAU_SCENARIO=N choisit le scénario du saut PETARI_V1_VAISSEAU (1 sans la variable).
# À exécuter depuis patches.py après v1-etape6.patch.py.
# DOL : fn_804D63F0 (0x804D63F0) demande MarioFaceShipGalaxy au point de départ 0, scénario -1 changé en 2 ; c'est le cas par défaut
# après l'écran de fichiers (requestChangeStageAfterFileSelect 0x804D62C0) et après une étoile (fn_804D6670).
PATCHES["NativeMarioFixture"]["edits"].append((
    b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
    b'    controller->requestChangeScene();\n'
    b'    std::fprintf(stderr,"[v1] saut de test vers le vaisseau\\n");\n',
    b'    {const char* sc=std::getenv("PETARI_V1_VAISSEAU_SCENARIO");int n=sc?std::atoi(sc):1;if(n<1||n>4)n=1;\n'
    b'     controller->mNextSceneControlInfo.mScenarioNo=n;controller->mNextSceneControlInfo.mSelectedScenarioNo=n;\n'
    b'     controller->requestChangeScene();\n'
    b'     std::fprintf(stderr,"[v1] saut de test vers le vaisseau scenario %d\\n",n);}\n'))
# Preuve du scénario chargé : la trace de démarrage de scène donne aussi le scénario.
PATCHES["NativeMarioFixture"]["edits"].append((
    b'std::fprintf(stderr,"[v1] scene %s demarre\\n",controller->mCurrSceneControlInfo.mStage);',
    b'std::fprintf(stderr,"[v1] scene %s demarre\\n",controller->mCurrSceneControlInfo.mStage);'
    b'std::fprintf(stderr,"[v1] scenario %d\\n",int(controller->mCurrSceneControlInfo.mScenarioNo));'))
# Compositions natives hors du premier niveau. Elles ne connaissent que les objets d'IslandFleetGalaxy ; sous PETARI_V1, requested() ne les
# coupait qu'après la création d'une StarPiece (StarPiece.sjis.cpp), si bien qu'au vaisseau scénario 2 EarthenPipe puis YoshiFruit,
# placés avant, plantaient. La coupure se fait maintenant avant le premier objet placé de toute autre galaxie, au même endroit du
# chargement que l'ancienne : plus tôt, le chargement des fichiers de scène et l'entrée du placement exigent encore la composition.
# v1HorsPremierNiveau est défini dans le namespace NativeMarioFixture, comme v1VaisseauSansEtoile.
PATCHES["PlacementInfoOrdered"]["prefix"] = (b'extern bool gV1SceneOrdinaire;\nnamespace NativeMarioFixture { bool v1HorsPremierNiveau(); }\n'
                                             + PATCHES["PlacementInfoOrdered"].get("prefix", b""))
PATCHES["PlacementInfoOrdered"]["edits"].append((
    b'    MR::startInitLiveActorSystemInfo();\n\n    s32 count = getUsedArrayNum();\n',
    b'    MR::startInitLiveActorSystemInfo();\n    if (::NativeMarioFixture::v1HorsPremierNiveau()) gV1SceneOrdinaire = true;\n\n    s32 count = getUsedArrayNum();\n'))
PATCHES["NativeMarioFixture"]["edits"].append((
    b'void v1VaisseauSansEtoile() {\n',
    b'bool v1HorsPremierNiveau(){\n'
    b'    if(!std::getenv("PETARI_V1"))return false;\n'
    b'    auto* c=SingletonHolder<GameSystem>::get()?SingletonHolder<GameSystem>::get()->mSceneController:nullptr;if(!c)return false;\n'
    b'    const char* s=*c->mNextSceneControlInfo.mStage?c->mNextSceneControlInfo.mStage:c->mCurrSceneControlInfo.mStage;\n'
    b'    const unsigned l=s?unsigned(std::strlen(s)):0u;\n'
    b'    const bool hors=v1Ordinaire(s)&&l>6&&!std::strcmp(s+l-6,"Galaxy");static const char* vu=nullptr;\n'
    b'    if(hors&&vu!=s){vu=s;std::fprintf(stderr,"[v1] compositions natives inactives sur %s\\n",s);}\n'
    b'    return hors;\n'
    b'}\n'
    b'void v1VaisseauSansEtoile() {\n'))
