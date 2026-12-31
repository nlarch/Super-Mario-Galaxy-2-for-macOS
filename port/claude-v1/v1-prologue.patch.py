# V1 étape 9, lot P6 : séquence fichier neuf -> prologue. Sous PETARI_V1 et PETARI_V1_PROLOGUE_REEL seulement,
# tant que le prologue n'est pas jouable de bout en bout (ensuite, la variable disparaît et le chemin devient celui de la V1).
# Écrit d'après le comportement du DOL, sans transcription :
# - requestChangeStageAfterFileSelect (0x804D62C0) : drapeau « オープニング実行 » éteint -> PeachCastleGalaxy scénario 1.
# - GameSequenceInGame::exeOpening (0x804B3FA0) : dès que la scène est prête, si le drapeau est éteint, toupie interdite
#   (MR::setPlayerSwingPermission(false)) puis drapeau allumé. Le drapeau est donc posé au début du prologue, pas à la fin.
# - Fin du prologue : SceneChangeArea::movement (0x80075A30), Mario dans la zone -> fondu avec capture (120 images),
#   sélection d'étoile de IslandFleetGalaxy. Porté plus tard, avec les zones du village (lot P5).
# Simplifié : drapeau allumé et 0 étoile -> le vrai jeu va au château scénario 3 (étape 10, non portée) ; ici, sélection d'étoile.
_OUV = b'"\\203\\111\\201\\133\\203\\166\\203\\152\\203\\223\\203\\117\\216\\300\\215\\163"'  # オープニング実行 (Shift-JIS)

# Lecture et écriture du drapeau dans le fichier courant (même accès que v1SauverPartie).
PATCHES["SaveDataHandleSequence"]["edits"].append((
    b'void SaveDataHandleSequence::startSaveAll() {\n',
    b'bool v1DrapeauOuverture(int poser) {\n'
    b'    SaveDataHandleSequence* s = SingletonHolder< GameSystem >::get()->mSequenceDirector->mSaveDataHandleSequence;\n'
    b'    if (!s || !s->mCurrentUserFile || !s->mCurrentUserFile->mGameDataHolder) return false;\n'
    b'    GameDataHolder* h = s->mCurrentUserFile->mGameDataHolder;\n'
    b'    const int i = SauvegardeG2::indiceDrapeau(' + _OUV + b');\n'
    b'    if (i < 0) return false;\n'
    b'    if (poser >= 0) SauvegardeG2::poserDrapeau(h, i, poser != 0);\n'
    b'    return SauvegardeG2::drapeau(h, i);\n'
    b'}\n'
    b'void SaveDataHandleSequence::startSaveAll() {\n'))

PATCHES["NativeMarioFixture"]["prefix"] = b"bool v1DrapeauOuverture(int poser);\n" + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"]["edits"] += [
    # Sortie de l'écran de fichiers : le prologue si l'ouverture n'a pas été jouée.
    (b'void v1PrologueTest() {\n',
     b'void v1PrologueTest();\n'
     b'void v1ApresFichier() {\n'
     b'    if (std::getenv("PETARI_V1_PROLOGUE_REEL") && !v1DrapeauOuverture(-1)) {\n'
     b'        std::fprintf(stderr, "[v1-sequence] ouverture non jouee : prologue\\n");\n'
     b'        v1PrologueTest();\n'
     b'        return;\n'
     b'    }\n'
     b'    v1AllerAuNiveau(true);\n'
     b'}\n'
     b'void v1PrologueTest() {\n'),
    # Début du prologue : toupie interdite et drapeau posé, une seule fois par fichier.
    (b'std::fprintf(stderr,"[v1] scenario %d\\n",int(controller->mCurrSceneControlInfo.mScenarioNo));}',
     b'std::fprintf(stderr,"[v1] scenario %d\\n",int(controller->mCurrSceneControlInfo.mScenarioNo));'
     b'if(std::getenv("PETARI_V1_PROLOGUE_REEL")&&!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")'
     b'&&controller->mCurrSceneControlInfo.mScenarioNo==1&&!v1DrapeauOuverture(-1)){MR::setPlayerSwingPermission(false);'
     b'v1DrapeauOuverture(1);std::fprintf(stderr,"[v1-sequence] ouverture jouee : drapeau pose, toupie interdite\\n");}}'),
]
PATCHES["GameSequenceFunction"]["prefix"] = b"namespace NativeMarioFixture { void v1ApresFichier(); }\n" + PATCHES["GameSequenceFunction"]["prefix"]
PATCHES["GameSequenceFunction"]["edits"].append((
    b'        if (std::getenv("PETARI_V1")) { NativeMarioFixture::v1AllerAuNiveau(true); return; }\n',
    b'        if (std::getenv("PETARI_V1")) { NativeMarioFixture::v1ApresFichier(); return; }\n'))

# Fin du prologue : zone SceneChangeArea du village (SceneChangeArea.src.cpp). Quatre pièces, sur le modèle de
# StoryBookAreaText (claude-transfo/prologue-textes.patch.py, prologue-livre.patch.py) : l'unité, son créateur, un
# gestionnaire au nom exact de la zone (sans lui, getAreaObj lit hors du tableau), et sa qualification par la seule forme.
PATCHES["SceneChangeArea"] = {"source": BASE / "claude-v1/SceneChangeArea.src.cpp", "object": "", "add": True,
                              "recipe": "compile-lms.json", "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1SceneChangeArea(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "SceneChangeArea")) {\n'
    b'                static const Name2CreateFunc v1SceneChangeArea = {"SceneChangeArea", createV1SceneChangeArea, nullptr};\n'
    b'                return &v1SceneChangeArea;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
PATCHES["AreaObjContainer"]["edits"].append((
    b'            AreaObjMgr* book = createManager<AreaObjMgr>(16, "StoryBookAreaText");\n',
    b'            if (static_cast<unsigned>(mNumManagers) + 1 >= ARRAY_SIZE(mManagerArray))\n'
    b'                OSPanic(__FILE__, __LINE__, "V1 SceneChangeArea manager capacity exhausted");\n'
    b'            AreaObjMgr* fin = createManager<AreaObjMgr>(1, "SceneChangeArea");\n'
    b'            fin->init(JMapInfoIter());\n'
    b'            mManagerArray[mNumManagers++] = fin;\n'
    b'            AreaObjMgr* book = createManager<AreaObjMgr>(16, "StoryBookAreaText");\n'))
if b'"StoryBookAreaText",' not in PATCHES["AreaObj"]["prefix"]:
    sys.exit("v1-prologue : liste v1ZoneG2SurForme absente de prologue-livre.patch.py")
PATCHES["AreaObj"]["prefix"] = PATCHES["AreaObj"]["prefix"].replace(b'"StoryBookAreaText",', b'"StoryBookAreaText","SceneChangeArea",')

# Aide de test (PETARI_V1_POSER_PROLOGUE="IMAGE:x,y,z;...") : à l'image IMAGE de la scène PeachCastleGalaxy, Mario est posé
# en x,y,z. Sert à vérifier la sortie par SceneChangeArea tant que le livre (P2) et l'étoile du village (P4) manquent.
# Le dépôt ne met pas à jour toutes les distances au joueur (remarque de port-lanceurs) : la zone, elle, lit la position de Mario.
_ANC = b'        {static unsigned ip=0;const char* sp=std::getenv("PETARI_V1_PROLOGUE");'
PATCHES["NativeMarioFixture"]["edits"].append((
    _ANC,
    b'        if(const char* pp=std::getenv("PETARI_V1_POSER_PROLOGUE"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")){'
    b'static unsigned ig=0;++ig;for(const char* q=pp;q&&*q;){unsigned at=0;float x=0,y=0,z=0;if(std::sscanf(q,"%u:%f,%f,%f",&at,&x,&y,&z)!=4)break;'
    b'if(ig==at){TVec3f d(x,y,z);MR::setPlayerPos(d);std::fprintf(stderr,"[v1-sequence] image=%u mario pose en %.0f,%.0f,%.0f\\n",ig,x,y,z);}'
    b'q=std::strchr(q,59);if(q)++q;}}\n' + _ANC))
