# V1 étape 9, lot P2 : livre du prologue (claude-v1/etape9.md, lecture du DOL dans claude-transfo/rea/p2-lecture.md).
# A exécuter dans patches.py juste après claude-transfo/prologue-textes.patch.py :
#   exec(open(str(BASE/"claude-transfo/prologue-livre.patch.py"),encoding="utf-8").read())
#
# Première partie : saut de test au prologue. PETARI_V1_PROLOGUE=N : à l'image N de FileSelect, la scène passe à
# PeachCastleGalaxy scénario 1 (la séquence fichier neuf -> prologue est le lot P6 de cap-v1 ; ceci n'en est qu'un raccourci).

PATCHES["NativeMarioFixture"]["edits"].append((
    b'void v1VaisseauSansEtoile() {\n',
    b'void v1PrologueTest() {\n'
    b'    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;\n'
    b'    if(!controller||controller->isExistRequest())return;\n'
    b'    gV1SceneOrdinaire=false;started.store(false);\n'
    b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("PeachCastleGalaxy");\n'
    b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
    b'    controller->requestChangeScene();\n'
    b'    std::fprintf(stderr,"[v1-livre] saut de test vers le prologue (PeachCastleGalaxy 1)\\n");\n'
    b'}\n'
    b'void v1VaisseauSansEtoile() {\n'))
PATCHES["NativeMarioFixture"]["edits"].append((
    b'        {static unsigned iv=0;const char* sv=std::getenv("PETARI_V1_VAISSEAU");',
    b'        {static unsigned ip=0;const char* sp=std::getenv("PETARI_V1_PROLOGUE");if(sp&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")&&++ip==unsigned(std::atoi(sp))){v1PrologueTest();return;}}\n'
    b'        {static unsigned it=0;if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")&&++it%120==1){const TVec3f& p=*MR::getPlayerPos();const TVec3f c=MR::getCamPos();'
    b'std::fprintf(stderr,"[v1-prologue] image=%u mario=%.0f,%.0f,%.0f camera=%.0f,%.0f,%.0f sol=%d mort=%d demo=%d volet=%d/%d\\n",it,p.x,p.y,p.z,c.x,c.y,c.z,int(MR::isOnGroundPlayer()),int(MR::isPlayerDead()),int(MR::isDemoActive()),int(MR::isWipeActive()),int(MR::isWipeBlank()));}}\n'
    b'        if(const char* po=std::getenv("PETARI_V1_LIVRE_POSER"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")){static unsigned ipo=0,fait=0;++ipo;unsigned at=0;float x=0,y=0,z=0;'
    b'if(std::sscanf(po,"%u:%f,%f,%f",&at,&x,&y,&z)==4&&ipo==at&&!fait){fait=1;TVec3f d(x,y,z);MR::setPlayerPos(d);std::fprintf(stderr,"[v1-livre] aide : Mario pose en %.0f,%.0f,%.0f\\n",x,y,z);}}\n'
    b'        {static unsigned iv=0;const char* sv=std::getenv("PETARI_V1_VAISSEAU");'))
PATCHES["NativeMarioFixture"]["edits"].append((
    b'void v1VaisseauSansEtoile();\n',
    b'void v1PrologueTest();\nvoid v1VaisseauSansEtoile();\n'))

# Zones du livre : le module natif ne qualifie que les AreaObj G2 qu'il connaît, et arrête le jeu sur les autres
# (« unqualified G2 AreaObj delayed form initialization », vu sur p2a dans PeachCastleGalaxy, 5 StoryBookAreaText placées).
# StoryBookAreaText est un AreaObj ordinaire de la table G2 ; la branche générique refuse SW_AWAKE (31, 30, 21 au prologue),
# d'où une branche propre sous PETARI_V1, qui ne vérifie que la forme. L'interrupteur d'éveil reste traité par AreaObj::init.
PATCHES["AreaObj"]["edits"].append((
    b'        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "CameraArea") == 0) {\n',
    b'        } else if (name && v1ZoneG2SurForme(name)) {\n'
    b'            int shapeRaw = -1, shapeNative = -1;\n'
    b'            fieldsSupported = NativeOriginalStageComposition::readAreaShape(rIter, shapeRaw, shapeNative);\n'
    b'        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "CameraArea") == 0) {\n'))
# (forme de la ligne après la modification PETARI_DIAG_PLACEMENT de patches.py.)
# Le prologue n'est pas une scène de composition native (requested() faux, vu sur p2c : « zone refusee StoryBookAreaText
# forme 0 champs 0 v1 1 ») : pour StoryBookAreaText seulement, la forme suffit, sans composition.
PATCHES["AreaObj"]["edits"].append((
    b'        if (!NativeOriginalStageComposition::requested() || !name || (!fieldsSupported&&!std::getenv("PETARI_DIAG_PLACEMENT")) ||\n',
    b'        const bool v1Livre = name && v1ZoneG2SurForme(name);\n'
    b'        if ((!v1Livre && !NativeOriginalStageComposition::requested()) || !name || (!fieldsSupported&&!std::getenv("PETARI_DIAG_PLACEMENT")) ||\n'))
# Liste des zones G2 admises sur leur seule forme, hors composition, sous PETARI_V1. Un autre patch chargé après celui-ci
# y ajoute ses noms en remplaçant  b'"StoryBookAreaText",'  dans ce préfixe (exemple : SceneChangeArea du lot P6).
PATCHES["AreaObj"]["prefix"] = PATCHES["AreaObj"].get("prefix", b"") + (
    b'#include <cstdlib>\n#include <cstring>\n'
    b'static bool v1ZoneG2SurForme(const char* n){if(!std::getenv("PETARI_V1"))return false;'
    b'static const char* const noms[]={"StoryBookAreaText","StoryBookAreaWarp",nullptr};'
    b'for(const char* const* p=noms;*p;++p)if(!std::strcmp(*p,n))return true;return false;}\n')
# Trace du refus juste avant l'arrêt ; trace et arrêt dans un même bloc, le if d'origine n'ayant pas d'accolades, pour savoir quelle zone et pourquoi.
PATCHES["AreaObj"]["edits"].append((
    b'            OSPanic(__FILE__, __LINE__, "unqualified G2 AreaObj delayed form initialization");\n',
    b'            {{s32 shape=-1;rIter.getValue<s32>("AreaShapeNo",&shape);int r2=-1,n2=-1;const bool okShape=NativeOriginalStageComposition::readAreaShape(rIter,r2,n2);'
    b'std::fprintf(stderr,"[v1-livre] zone refusee %s forme %d champs %d v1 %d composition %d forme_ok %d\\n",name?name:"?",int(shape),int(fieldsSupported),'
    b'int(std::getenv("PETARI_V1")!=nullptr),int(NativeOriginalStageComposition::requested()),int(okShape));std::fflush(stderr);}\n'
    b'            OSPanic(__FILE__, __LINE__, "unqualified G2 AreaObj delayed form initialization");}\n'))

# Messages de scène du prologue. Vu sur p2f (sonde 6) : les 5 StoryBookAreaText sont créées (messages 7, 8, 5 en zone 3 ;
# 13, 14 en zone 1), puis Kinopio (zone 2) plante dans TalkNodeCtrl::createFlowNodeDirect : le chargeur de messages de scène
# (transfo.patch.py) ne connaît que IslandFleetGalaxy et le vaisseau, et la scène du prologue n'avait aucun message de zone.
# Même traitement que le vaisseau : archive racine « /MessageData/<racine>.arc » si elle existe, sinon les zones seules
# (PeachCastleGalaxy.arc n'existe pas sur le disque US ; les 3 zones ont la leur).
PATCHES["NativeLmsHolder"]["edits"] += [
    (b'    const bool v1Vaisseau=std::getenv("PETARI_V1")&&rootName&&!std::strcmp(rootName,"MarioFaceShipGalaxy");\n',
     b'    const bool v1Vaisseau=std::getenv("PETARI_V1")&&rootName&&(!std::strcmp(rootName,"MarioFaceShipGalaxy")||!std::strcmp(rootName,"PeachCastleGalaxy"));\n'),
    (b'    if(v1Vaisseau){ status=localize(rootPath,sizeof(rootPath),"/MessageData/MarioFaceShipGalaxy.arc");',
     b'    if(v1Vaisseau){ char v1Racine[96];std::snprintf(v1Racine,sizeof(v1Racine),"/MessageData/%s.arc",rootName);'
     b'status=localize(rootPath,sizeof(rootPath),v1Racine);'),
]
# v1MessagesG2 est dans le préfixe de TalkNodeCtrl (transfo.patch.py) : remplacement dans le préfixe.
_V1G2 = b'MR::isEqualStageName("MarioFaceShipGalaxy");}'
assert PATCHES["TalkNodeCtrl"]["prefix"].count(_V1G2) == 1, "prologue-livre.patch.py : v1MessagesG2 introuvable"
PATCHES["TalkNodeCtrl"]["prefix"] = PATCHES["TalkNodeCtrl"]["prefix"].replace(_V1G2,
    b'(MR::isEqualStageName("MarioFaceShipGalaxy")||MR::isEqualStageName("PeachCastleGalaxy"));}')

# TicoBaby : classe G2 à part (TicoBaby.src.cpp), modèle TicoBaby et animations TicoBabyAnim (vu sur p2g : plantage
# SyncBckEffectInfo dans le Tico SMG1, sans lecteur d'animation). Sous PETARI_V1.
PATCHES["TicoBaby"] = {"source": BASE / "claude-transfo/TicoBaby.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1TicoBaby(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "TicoBaby")) {\n'
    b'                static const Name2CreateFunc v1TicoBaby = {"TicoBaby", createV1TicoBaby, "TicoBaby"};\n'
    b'                return &v1TicoBaby;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
PATCHES["NameObjFactory"]["edits"].append((
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "TicoBaby")) pCollector->addArchive("TicoBabyAnim");\n'
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n'))

# OpeningDemoObj partiel (OpeningDemoObj.src.cpp) : place Mario sur la page 1 comme le premier nerf du DOL (0x801412D0).
# Vu sur p2i : sans lui, Mario part du départ racine (300, 0, 0) et tombe sans fin. Le reste de la démo : lot P4.
PATCHES["OpeningDemoObj"] = {"source": BASE / "claude-transfo/OpeningDemoObj.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1OpeningDemoObj(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "OpeningDemoObj")) {\n'
    b'                static const Name2CreateFunc v1OpeningDemoObj = {"OpeningDemoObj", createV1OpeningDemoObj, nullptr};\n'
    b'                return &v1OpeningDemoObj;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
# Trace du chargement des messages de zone (index, nom, montage, nombre de messages), pour StoryBook013 introuvable (p2j).
PATCHES["NativeLmsHolder"]["edits"] += [
    (b'            if(localize(path,sizeof(path),logical)!=Status::Ok) continue;\n            JKRArchive* zone=MR::mountArchive(path,heap);\n            if(!zone) continue;\n',
     b'            if(localize(path,sizeof(path),logical)!=Status::Ok){std::fprintf(stderr,"[v1-messages] zone %d %s : archive absente\\n",int(i),staged->zoneNames[i]);continue;}\n'
     b'            JKRArchive* zone=MR::mountArchive(path,heap);\n'
     b'            if(!zone){std::fprintf(stderr,"[v1-messages] zone %d %s : montage refuse\\n",int(i),staged->zoneNames[i]);continue;}\n'),
    (b'            staged->diagZone[i]=&file;\n',
     b'            staged->diagZone[i]=&file;\n'
     b'            std::fprintf(stderr,"[v1-messages] zone %d %s : %s charge, flux %s\\n",int(i),staged->zoneNames[i],member,file.text.flowBytes?"oui":"non");\n'),
]
# Recherche directe des messages de zone. Le directView lié (SceneFlow.o précompilé ; claude-messages retire l'unité SceneFlow)
# n'admet que SuperSpinDriver000 à 003 : StoryBook013, pourtant présent dans le fichier de la zone 1 (findIndex Ok, index 6,
# texte Ok, vu sur p2l), était refusé. Repli sous PETARI_DIAG_PLACEMENT : texte et attribut par fillInfo (claude-messages),
# comme pour les messages des flux.
PATCHES["NativeLmsHolder"]["edits"] += [
    (b'Status selectDirect(MessageHolder& owner,std::int32_t zone,const char* label,\n',
     b'namespace { void fillInfo(const File& file,std::int32_t index,TalkMessageInfo& out,bool& done); }\n'
     b'Status selectDirect(MessageHolder& owner,std::int32_t zone,const char* label,\n'),
    (b'            if(directInfo(*file,label,found)==Status::Ok) { binding={file,token.epoch}; out=found; return Status::Ok; }\n',
     b'            if(directInfo(*file,label,found)==Status::Ok) { binding={file,token.epoch}; out=found; return Status::Ok; }\n'
     b'            {std::int32_t ix=-1;if(file->text.message.findIndex(label,ix)==galaxy2::lms::Status::Ok){bool done=false;TalkMessageInfo f2=out;'
     b'fillInfo(*file,ix,f2,done);if(done){binding={file,token.epoch};out=f2;'
     b'std::fprintf(stderr,"[v1-messages] %s zone %d : message direct lu (index %d)\\n",label,int(zone),int(ix));return Status::Ok;}}}\n'),
]

# Livre, premier incrément (StoryBookDemo.src.cpp) : modèle StoryBook collé devant la caméra comme calcAndSetBaseMtx du DOL,
# créé avec l'OpeningDemoObj de la page 1. Tournage de page et capture : incréments suivants.
PATCHES["StoryBookDemo"] = {"source": BASE / "claude-transfo/StoryBookDemo.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["edits"].append((
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "OpeningDemoObj")) pCollector->addArchive("StoryBook");\n'
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n'))

# Tournage de page (StoryBookDemo.src.cpp, nerfs N2 à N7) : zone StoryBookAreaWarp (créateur, gestionnaire, liste des zones
# admises sur leur forme) et aide de test PETARI_V1_LIVRE_POSER="IMAGE:x,y,z" (Mario posé au prologue, ex. dans la zone de
# passage de la page 1 : -39433,250,66160).
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1StoryBookAreaWarp(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "StoryBookAreaWarp")) {\n'
    b'                static const Name2CreateFunc v1StoryBookAreaWarp = {"StoryBookAreaWarp", createV1StoryBookAreaWarp, nullptr};\n'
    b'                return &v1StoryBookAreaWarp;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
PATCHES["AreaObjContainer"]["edits"].append((
    b'            mManagerArray[mNumManagers++] = book;\n',
    b'            mManagerArray[mNumManagers++] = book;\n'
    b'            if (static_cast<unsigned>(mNumManagers) >= ARRAY_SIZE(mManagerArray))\n'
    b'                OSPanic(__FILE__, __LINE__, "V1 StoryBookAreaWarp manager capacity exhausted");\n'
    b'            AreaObjMgr* warp = createManager<AreaObjMgr>(16, "StoryBookAreaWarp");\n'
    b'            warp->init(JMapInfoIter());\n'
    b'            mManagerArray[mNumManagers++] = warp;\n'))
