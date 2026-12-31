# V1 étape 5 : étoile -> sauvegarde -> vaisseau. Sous PETARI_V1 seulement.
# À exécuter depuis patches.py après les autres patchs V1 (scenario.patch.py et sauvegarde.patch.py compris).
# Destination déduite du DOL (fn_804D6670 puis requestChangeStageAfterFileSelect) : vaisseau, scénario 1 au premier retour. Non vu dans Dolphin.
# Les scènes V1 autres que le niveau (FileSelect, vaisseau) tournent sur la scène Game ordinaire, sans la composition du niveau.
_ORD = b'static bool v1Ordinaire(const char* s){return std::getenv("PETARI_V1")&&s&&*s&&std::strcmp(s,"IslandFleetGalaxy")!=0;}\n'
PATCHES["NativeMarioFixture"]["prefix"] = b"#include <cstdlib>\n#include <cstring>\n" + _ORD + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'#include "Game/System/GameSequenceFunction.hpp"\n',
     b'#include "Game/System/GameSequenceFunction.hpp"\n#include "Game/System/GameDataHolder.hpp"\n'),
    (b'if(c&&(std::strcmp(c->mNextSceneControlInfo.mStage,"FileSelect")==0||std::strcmp(c->mCurrSceneControlInfo.mStage,"FileSelect")==0))',
     b'if(c&&(v1Ordinaire(c->mNextSceneControlInfo.mStage)||(!*c->mNextSceneControlInfo.mStage&&v1Ordinaire(c->mCurrSceneControlInfo.mStage))))'),
    (b'&&requested&&!started&&std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")==0){\n',
     b'&&requested&&!started&&v1Ordinaire(controller->mCurrSceneControlInfo.mStage)){\n'),
    (b'std::fprintf(stderr,"[v1] FileSelect demarre\\n");',
     b'std::fprintf(stderr,"[v1] scene %s demarre\\n",controller->mCurrSceneControlInfo.mStage);'),
    # Le pointeur se met à jour dans toutes les scènes ordinaires ; le saut de test reste propre à FileSelect.
    (b'    if(' + _V1 + b'&&started&&std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")==0){\n',
     b'    if(started&&v1Ordinaire(controller->mCurrSceneControlInfo.mStage)){\n'),
    (b'        if(saut&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau(',
     b'        if(saut&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau('),
    (b'void requestStartupScene(const char* name) {\n',
     b'void v1AllerAuVaisseau() {\n'
     b'    auto* system=SingletonHolder<GameSystem>::get();\n'
     b'    auto* controller=system->mSceneController;\n'
     b'    if(!controller||controller->isExistRequest())return;\n'
     b'    if(GameDataHolder* holder=system->mSequenceDirector->getGameDataHolder()){holder->setPowerStar(stageName,1,true);std::fprintf(stderr,"[v1] etoile %s 1 posee, total %d\\n",stageName,int(holder->calcCurrentPowerStarNum()));}\n'
     b'    GameSequenceFunction::startSaveAllUserFileSequence();\n'
     b'    gV1SceneOrdinaire=false;started.store(false);\n'
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("MarioFaceShipGalaxy");\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n'
     b'    std::fprintf(stderr,"[v1] depart vers le vaisseau, scenario 1\\n");\n'
     b'}\n'
     b'void requestStartupScene(const char* name) {\n'),
    (b'void diagRunExit(){diagStageClear=true;requestRestartAfterMiss();diagExitRan=true;}\n',
     b'void diagRunExit(){if(std::getenv("PETARI_V1")){v1AllerAuVaisseau();diagExitRan=true;return;}diagStageClear=true;requestRestartAfterMiss();diagExitRan=true;}\n'),
    (b'void v1AllerAuNiveau(bool selection);\nvoid startWhenReady(', b'void v1AllerAuNiveau(bool selection);\nvoid v1AllerAuVaisseau();\nvoid startWhenReady('),
]
PATCHES["NativeLmsHolder"]["edits"].append((
    b'if(' + _V1 + b'&&rootName&&!std::strcmp(rootName,"FileSelect")){std::fprintf(stderr,"[v1] pas de messages de zone pour FileSelect\\n");return Status::Ok;}\n',
    b'if(' + _V1 + b'&&rootName&&std::strcmp(rootName,"IslandFleetGalaxy")){std::fprintf(stderr,"[v1] pas de messages de zone pour %s\\n",rootName);return Status::Ok;}\n'))
PATCHES["StarPiece"]["edits"].append((
    b'if(std::getenv("PETARI_V1")&&MR::isEqualStageName("FileSelect"))gV1SceneOrdinaire=true;',
    b'if(std::getenv("PETARI_V1")&&!MR::isEqualStageName("IslandFleetGalaxy"))gV1SceneOrdinaire=true;'))
# La progression G1 du mode diagnostic est vide (pas d'exécuteur d'histoire) : aucune vidéo d'histoire sous PETARI_V1.
PATCHES["GameSequenceFunction"]["edits"].append((
    b'    bool isNeedMoviePlayerForStorySequenceEvent() {\n',
    b'    bool isNeedMoviePlayerForStorySequenceEvent() {\n        if (std::getenv("PETARI_V1")) return false;\n'))
PATCHES["NativeMarioFixture"]["edits"].append((
    b'std::fprintf(stderr,"[v1] scene Game ordinaire pour FileSelect\\n");',
    b'std::fprintf(stderr,"[v1] scene Game ordinaire pour %s\\n",*c->mNextSceneControlInfo.mStage?c->mNextSceneControlInfo.mStage:c->mCurrSceneControlInfo.mStage);'))
# Vaisseau vide : hors du niveau, ni groupes de démo (lecteur G2 non porté) ni personnages qui parlent (messages de zone non chargés).
PATCHES["PlacementInfoOrdered"]["prefix"] = PATCHES["PlacementInfoOrdered"]["prefix"].replace(
    b'static bool diagSkipped(const char* name){\n',
    b'namespace MR { bool isEqualStageName(const char*); }\n'
    b'static bool diagSkipped(const char* name){\n'
    b'    if(std::getenv("PETARI_V1")&&name&&!MR::isEqualStageName("IslandFleetGalaxy")){\n'
    b'        static const char* const cVide[]={"DemoGroup","SignBoard","Tico","Meister"};\n'
    b'        for(const char* n:cVide)if(!std::strcmp(name,n))return true;\n'
    b'    }\n', 1)
assert b"DemoGroup" in PATCHES["PlacementInfoOrdered"]["prefix"]
# Sauvegarde de la partie en cours, sans fenêtre : range le fichier courant puis écrit (startSaveAll seul réécrit l'ancien contenu).
PATCHES["SaveDataHandleSequence"]["edits"].append((
    b'void SaveDataHandleSequence::startSaveAll() {\n',
    b'void v1SauverPartie() {\n'
    b'    SaveDataHandleSequence* s = SingletonHolder< GameSystem >::get()->mSequenceDirector->mSaveDataHandleSequence;\n'
    b'    s->mCurrentUserFile->updateLastModified();\n'
    b'    s->mSaveDataHandler->storeUserFile(s->mCurrentUserFile);\n'
    b'    s->startSaveAll();\n'
    b'    std::fprintf(stderr, "[v1] sauvegarde de la partie en cours\\n");\n'
    b'}\n'
    b'void SaveDataHandleSequence::startSaveAll() {\n'))
PATCHES["NativeMarioFixture"]["prefix"] = b"void v1SauverPartie();\n" + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"]["edits"].append((
    b'    GameSequenceFunction::startSaveAllUserFileSequence();\n    gV1SceneOrdinaire=false;started.store(false);\n',
    b'    v1SauverPartie();\n    gV1SceneOrdinaire=false;started.store(false);\n'))
