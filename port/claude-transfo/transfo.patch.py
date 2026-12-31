# V1 étape 6 : transformation du vaisseau (planète-visage « avant » -> MarioFaceShipPlanet). Sous PETARI_V1 seulement.
# À exécuter depuis patches.py après v1-etape6.patch.py :
#   exec(open(str(BASE/"claude-transfo/transfo.patch.py"),encoding="utf-8").read())
# Déclenchement d'après le DOL : GameSequenceMarioFaceShipEvent met « マリオ顔惑星変化 » en file quand le résultat de niveau
# est IslandFleetGalaxy, étoile 1 (0x804B4D60, 0x804D6D10, 0x804D5C80). Preuve et limites : claude-transfo/rapport.md.
PATCHES["MarioFacePlanetPrevious"] = {"source": BASE / "claude-transfo/MarioFacePlanetPrevious.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1MarioFacePlanetPrevious(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "MarioFacePlanetPrevious")) {\n'
    b'                static const Name2CreateFunc v1MarioFacePlanetPrevious = {"MarioFacePlanetPrevious", createNameObj< PlanetMap >, "MarioFacePlanetPrevious"};\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "MarioFacePlanetPrevious")) {\n'
    b'                static const Name2CreateFunc v1MarioFacePlanetPrevious = {"MarioFacePlanetPrevious", createV1MarioFacePlanetPrevious, "MarioFacePlanetPrevious"};\n'))
# Résultat de niveau, comme PlayResultInStageHolder : posé au départ vers le vaisseau, lu une fois par le vaisseau.
# Saut de test : PETARI_V1_VAISSEAU_ETOILE=1 fait arriver le saut avec le résultat IslandFleetGalaxy 1, sans jouer le niveau.
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'void v1VaisseauSansEtoile() {\n',
     b'static char gV1ResultatGalaxie[48];\n'
     b'static int gV1ResultatScenario=-1;\n'
     b'static void v1PoserResultat(const char* galaxie,int scenario){std::snprintf(gV1ResultatGalaxie,sizeof(gV1ResultatGalaxie),"%s",galaxie);gV1ResultatScenario=scenario;std::fprintf(stderr,"[v1-transfo] resultat de niveau %s %d\\n",galaxie,scenario);}\n'
     b'bool v1PrendreResultatEtoile(const char* galaxie,int scenario){\n'
     b'    const bool oui=gV1ResultatScenario==scenario&&!std::strcmp(gV1ResultatGalaxie,galaxie);\n'
     b'    gV1ResultatScenario=-1;gV1ResultatGalaxie[0]=0;\n'
     b'    return oui;\n'
     b'}\n'
     b'void v1VaisseauSansEtoile() {\n'),
    (b'    controller->requestChangeScene();\n    std::fprintf(stderr,"[v1] saut de test vers le vaisseau\\n");\n',
     b'    controller->requestChangeScene();\n    std::fprintf(stderr,"[v1] saut de test vers le vaisseau\\n");\n'
     b'    if(const char* e=std::getenv("PETARI_V1_VAISSEAU_ETOILE"))if(std::atoi(e)==1)v1PoserResultat("IslandFleetGalaxy",1);\n'),
    (b'    v1SauverPartie();\n    gV1SceneOrdinaire=false;started.store(false);\n',
     b'    v1SauverPartie();\n    v1PoserResultat(stageName,1);\n    gV1SceneOrdinaire=false;started.store(false);\n'),
]

# Messages de zone du vaisseau. Sur le disque, MarioFaceShipGalaxy n'a pas d'archive de messages ; MarioFaceShipZone en a une.
# Le vaisseau charge donc ses zones sans racine ; les contrôles de taille propres à IslandFleetGalaxy restent à IslandFleetGalaxy.
_LMS = PATCHES["NativeLmsHolder"]
_LMS["edits"] += [
    (b'    bool live=false;\n};\n', b'    bool live=false;\n    bool sansRacine=false;\n};\n'),
    (b'if(std::getenv("PETARI_V1")&&rootName&&std::strcmp(rootName,"IslandFleetGalaxy")){',
     b'const bool v1Vaisseau=std::getenv("PETARI_V1")&&rootName&&!std::strcmp(rootName,"MarioFaceShipGalaxy");\n'
     b'    if(std::getenv("PETARI_V1")&&rootName&&std::strcmp(rootName,"IslandFleetGalaxy")&&!v1Vaisseau){'),
    (b'    if(!rootName || std::strcmp(rootName,"IslandFleetGalaxy")) return Status::UnsupportedFile;\n',
     b'    if(!rootName || (std::strcmp(rootName,"IslandFleetGalaxy")&&!v1Vaisseau)) return Status::UnsupportedFile;\n'),
    (b'    status=localize(rootPath,sizeof(rootPath),"/MessageData/IslandFleetGalaxy.arc");\n'
     b'    if(status!=Status::Ok) { dispose(staged); return status; }\n',
     b'    status=localize(rootPath,sizeof(rootPath),"/MessageData/IslandFleetGalaxy.arc");\n'
     b'    if(v1Vaisseau){ status=localize(rootPath,sizeof(rootPath),"/MessageData/MarioFaceShipGalaxy.arc"); if(status==Status::MissingArchive){ staged->sansRacine=true; status=Status::Ok; } }\n'
     b'    if(status!=Status::Ok) { dispose(staged); return status; }\n'),
    (b'    JKRArchive* root=MR::mountArchive(rootPath,heap);\n',
     b'    if(!staged->sansRacine){\n'
     b'    JKRArchive* root=MR::mountArchive(rootPath,heap);\n'),
    (b'    status=directInfo(staged->root,"SuperSpinDriver002",proof);\n    if(status!=Status::Ok) { dispose(staged); return status; }\n',
     b'    status=directInfo(staged->root,"SuperSpinDriver002",proof);\n    if(status!=Status::Ok) { dispose(staged); return status; }\n'
     b'    }\n'
     b'    if(staged->sansRacine) std::fprintf(stderr,"[v1-messages] %s sans archive racine, zones seules\\n",rootName);\n'),
    (b'        staged->diagZone[0]=&staged->root;\n        bindFlow(staged->root);\n',
     b'        if(!staged->sansRacine){ staged->diagZone[0]=&staged->root; bindFlow(staged->root); }\n'),
    (b'            File* file=i==0?first:i==1?&scene->root:&scene->diagFiles[i-2];\n',
     b'            File* file=i==0?first:i==1?(scene->sansRacine?nullptr:&scene->root):&scene->diagFiles[i-2];\n'),
    (b'    if(resolve(scene->root.text,pointer,out)) return true;\n',
     b'    if(!scene->sansRacine&&resolve(scene->root.text,pointer,out)) return true;\n'),
]
# Personnages du vaisseau : SignBoard, Tico et Meister reviennent ; les groupes de démo G2 restent retirés (lecteur non porté).
PATCHES["PlacementInfoOrdered"]["prefix"] = PATCHES["PlacementInfoOrdered"]["prefix"].replace(
    b'static const char* const cVide[]={"DemoGroup","SignBoard","Tico","Meister"};',
    b'static const char* const cVide[]={"DemoGroup"};', 1)
assert b'cVide[]={"DemoGroup"};' in PATCHES["PlacementInfoOrdered"]["prefix"]
# Les scènes V1 hors niveau tournent en scène Game ordinaire (requested() faux) : sans ceci, les dialogues du vaisseau
# repartent sur la recherche G1, sans données (MessageData::findNode sur nul). Le vaisseau garde le chemin G2 de ses messages.
_TNC = PATCHES["TalkNodeCtrl"]
_TNC["prefix"] = _TNC.get("prefix", b"") + (
    b'#include <cstdlib>\n#include <cstring>\n'
    b'namespace MR { bool isEqualStageName(const char*); }\n'
    b'static bool v1MessagesG2(){return std::getenv("PETARI_V1")&&std::getenv("PETARI_DIAG_PLACEMENT")&&MR::isEqualStageName("MarioFaceShipGalaxy");}\n')
_TNC.setdefault("all", []).append((b'NativeOriginalStageComposition::requested()', b'(NativeOriginalStageComposition::requested()||v1MessagesG2())'))
# Preuve d'apparition : MarioFaceShipPlanet garde le créateur des planètes (PlanetMap), dans une sous-classe qui trace son état.
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1MarioFaceShipPlanet(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'    CreatorFuncPtr getCreator(const char* pName) {\n        if (PlanetMapCreatorFunction::isRegisteredObj(pName)) {\n',
    b'    CreatorFuncPtr getCreator(const char* pName) {\n'
    b'        if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "MarioFaceShipPlanet") && PlanetMapCreatorFunction::isRegisteredObj(pName))\n'
    b'            return createV1MarioFaceShipPlanet;\n'
    b'        if (PlanetMapCreatorFunction::isRegisteredObj(pName)) {\n'))
