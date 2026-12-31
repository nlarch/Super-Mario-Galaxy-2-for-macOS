# V1 étape 9, lot P4, suite (démo « ピーチ誘拐 ») : MeetKoopaDemoObj et aide de test des démos. NON LIVRÉ.
# A charger après prologue-demos.patch.py ET après claude-village/livre/village.patch.py (v1VillageCreerChute).
# Le livre passe sur StoryBookDemo-p4b.src.cpp (= StoryBookDemo-p4 + v1LivreOccupe, 0x80147640) ; les fichiers livrés
# (prologue-demos.patch.py, StoryBookDemo-p4.src.cpp) ne changent pas.
PATCHES["StoryBookDemo"]["source"] = BASE / "claude-transfo/StoryBookDemo-p4b.src.cpp"

# MeetKoopaDemoObj (démo « ピーチ誘拐 », village) : MeetKoopaDemoObj-p4.src.cpp. Les cristaux qui tombent viennent de
# prologue-village (v1VillageCreerChute, claude-village/livre/village.patch.py, à charger avec ce patch).
PATCHES["MeetKoopaDemoObj"] = {"source": BASE / "claude-transfo/MeetKoopaDemoObj-p4.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1MeetKoopaDemoObj(const char*);\n"
PATCHES["NameObjFactory"]["edits"] += [
    (b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "OpeningDemoObj")) {\n'
     b'                static const Name2CreateFunc v1OpeningDemoObj',
     b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "MeetKoopaDemoObj")) {\n'
     b'                static const Name2CreateFunc v1MeetKoopaDemoObj = {"MeetKoopaDemoObj", createV1MeetKoopaDemoObj, nullptr};\n'
     b'                return &v1MeetKoopaDemoObj;\n'
     b'            }\n'
     b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "OpeningDemoObj")) {\n'
     b'                static const Name2CreateFunc v1OpeningDemoObj'),
    (b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n',
     b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "MeetKoopaDemoObj")) {\n'
     b'                pCollector->addArchive("DemoKoopa");\n'
     b'                pCollector->addArchive("DemoKoopaArm");\n'
     b'                pCollector->addArchive("Peach");\n'
     b'                pCollector->addArchive("PeachAnim");\n'
     b'                pCollector->addArchive("TicoBaby");\n'
     b'                pCollector->addArchive("TicoBabyAnim");\n'
     b'            }\n'
     b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n'),
]

# Aide de test (PETARI_V1_DEMO_POSER="IMAGE:x,y,z;IMAGE:x,y,z;...") : au prologue, Mario posé à chaque image donnée (images du
# prologue comptées comme PETARI_V1_LIVRE_POSER), pour enchaîner les zones d'interrupteurs des démos dans un seul jeu.
_ANCRE_POSER = b'        if(const char* po=std::getenv("PETARI_V1_LIVRE_POSER"))'
PATCHES["NativeMarioFixture"]["edits"].append((_ANCRE_POSER,
    b'        if(const char* dp=std::getenv("PETARI_V1_DEMO_POSER"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy")){static unsigned idp=0;++idp;'
    b'for(const char* q=dp;q&&*q;){unsigned at=0;float x=0,y=0,z=0;if(std::sscanf(q,"%u:%f,%f,%f",&at,&x,&y,&z)==4&&at==idp){TVec3f d(x,y,z);MR::setPlayerPos(d);'
    b'std::fprintf(stderr,"[v1-demo] aide : Mario pose en %.0f,%.0f,%.0f (image %u)\\n",x,y,z,idp);}q=std::strchr(q,\';\');if(q)++q;}}\n'
    + _ANCRE_POSER))
