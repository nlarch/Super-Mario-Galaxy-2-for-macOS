# V1 étape 9, lot P1 : textes du prologue (claude-v1/etape9.md). A exécuter dans patches.py après information.patch.py
# (le traitement du groupe 2 s'ajoute à côté des groupes 1 et 5 de dialogues.patch.py ; Replace recopie déjà le groupe 2).
#   exec(open(str(BASE/"claude-transfo/prologue-textes.patch.py"),encoding="utf-8").read())
#
# Lu dans le DOL (claude-transfo/rea/p1-*.c, p1-xrefs*.txt) :
# - StoryBookText (0x804A0100) : mise en page du livre, pilotée par StoryBookDemo (lot P2) ; porté dans StoryBookText.src.cpp,
#   avec un surveillant de zone qui reprend les nerfs « attente » et « texte » de StoryBookDemo (0x801466F0, 0x80146770).
# - StoryBookAreaText : AreaObj ordinaire (table G2) ; son argument 0 est le numéro du message « StoryBook%03d » de sa zone.
#   Le port n'avait pas de gestionnaire de zones à ce nom : ajouté à AreaObjContainer, sous PETARI_V1.
# - PrologueText (0x8068059C) et PeachLetterMini (0x806805C0) ne sont lues que par OpeningDemoObj::init (0x80141060) :
#   deux SimpleLayout animées par les nerfs de la démo d'ouverture (« Prologue01 », « Prologue02 », lettre « Wait »).
#   Rien à porter sans OpeningDemoObj : renvoyées au lot P4 (démos).
# - Messages StoryBook* des zones : balises image (groupe 3) et son (groupe 2). Le tracé arrêtait le jeu sur le groupe 2
#   (pris pour une image) : traitement ajouté d'après CustomTagProcessor::exeSoundGroup (0x80469290).

PATCHES["StoryBookText"] = {"source": BASE / "claude-transfo/StoryBookText.src.cpp", "object": "", "add": True,
                            "recipe": "compile-lms.json", "edits": []}

PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1StoryBookAreaText(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "StoryBookAreaText")) {\n'
    b'                static const Name2CreateFunc v1StoryBookAreaText = {"StoryBookAreaText", createV1StoryBookAreaText, nullptr};\n'
    b'                return &v1StoryBookAreaText;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))

# Gestionnaire de zones « StoryBookAreaText » (16 places supposées, comme MessageArea ; capacité G2 non lue).
_AREA = WORK / "macio-first-world-terrain-v1/original-stage-composition-v1/scenario-dreamer-dead-count-area-v1/provider-v1"
PATCHES["AreaObjContainer"] = {
    "source": _AREA / "src/AreaObjContainer.sjis.cpp",
    "object": "AreaObjContainer.o",
    "recipe": str(BASE / "claude-transfo/compile-areacontainer.json"),  # compile-lms.json + 5 dossiers d'en-têtes de zones
    "header": True,
    "edits": [
        (b'        AreaObjMgr* dreamer = createManager<AreaObjMgr>(1, "DreamerDeadCountArea");\n'
         b'        dreamer->init(JMapInfoIter());\n'
         b'        mManagerArray[mNumManagers++] = dreamer;\n',
         b'        AreaObjMgr* dreamer = createManager<AreaObjMgr>(1, "DreamerDeadCountArea");\n'
         b'        dreamer->init(JMapInfoIter());\n'
         b'        mManagerArray[mNumManagers++] = dreamer;\n'
         b'        if (std::getenv("PETARI_V1")) {\n'
         b'            if (static_cast<unsigned>(mNumManagers) >= ARRAY_SIZE(mManagerArray))\n'
         b'                OSPanic(__FILE__, __LINE__, "V1 StoryBookAreaText manager capacity exhausted");\n'
         b'            AreaObjMgr* book = createManager<AreaObjMgr>(16, "StoryBookAreaText");\n'
         b'            book->init(JMapInfoIter());\n'
         b'            mManagerArray[mNumManagers++] = book;\n'
         b'        }\n'),
    ],
}

# Balise son (groupe 2, balise 0) : rien au calcul de taille ; au tracé, hors ombre et texte visible, l'effet nommé est joué
# une seule fois par balise (mPlayedSounds, mSoundIndex), comme exeSoundGroup. Paramètre : longueur en octets puis le nom.
PATCHES["CustomTagProcessor"]["edits"] += [
    (b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n',
     b'CustomTagProcessor::Operation processMsbtSound(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {\n'
     b'    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());\n'
     b'    if(!rect&&!owner->mIsText&&owner->mAlphaCtrl.alpha()){\n'
     b'        const u8 mask=static_cast<u8>(1<<owner->mSoundIndex);\n'
     b'        if(mask!=static_cast<u8>(owner->mPlayedSounds&mask)){\n'
     b'            char name[256]={0};std::uint16_t bytes=0;\n'
     b'            if(tag.getTag()!=0||tag.getParam16(0,bytes)!=galaxy2::message::Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT sound tag not ported: tag=%u",unsigned(tag.getTag()));\n'
     b'            const std::size_t n=bytes/2<255?bytes/2:255;\n'
     b'            for(std::size_t i=0;i<n;++i){std::uint16_t c=0;if(tag.getParam16(1+i,c)!=galaxy2::message::Status::Ok)break;name[i]=char(c);}\n'
     b'            MR::startSystemSE(name,-1,-1);\n'
     b'            owner->mPlayedSounds|=mask;\n'
     b'        }\n'
     b'        owner->mSoundIndex++;\n'
     b'    }\n'
     b'    context->str+=tag.getSkipLength();\n'
     b'    return CustomTagProcessor::OPERATION_NO_CHAR_SPACE;\n'
     b'}\n\n'
     b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n'),
    (b'        if(sourceTag.getGroup()==1)\n            return PetariNative::processMsbtDisplay(this,rect,context,sourceTag);\n',
     b'        if(sourceTag.getGroup()==1)\n            return PetariNative::processMsbtDisplay(this,rect,context,sourceTag);\n'
     b'        if(sourceTag.getGroup()==2)\n            return PetariNative::processMsbtSound(this,rect,context,sourceTag);\n'),
    (b'        if(sourceTag.getGroup()==1)\n            return PetariNative::processMsbtDisplay(this,nullptr,context,sourceTag);\n',
     b'        if(sourceTag.getGroup()==1)\n            return PetariNative::processMsbtDisplay(this,nullptr,context,sourceTag);\n'
     b'        if(sourceTag.getGroup()==2)\n            return PetariNative::processMsbtSound(this,nullptr,context,sourceTag);\n'),
]

# Aide de test (PETARI_V1_LIVRE="IMAGE:ETIQUETTE:ZONE") : la scène du prologue n'est pas chargeable avant le lot P2 ; à l'image
# IMAGE du niveau, StoryBookText ouvre ce message de scène, puis 300 et 600 images plus tard passe à la page suivante ou ferme.
_ANCRE_LIVRE = b'static void diagTeleport(unsigned long long tick){\n'
assert PATCHES["NativeMarioFixture"]["prefix"].count(_ANCRE_LIVRE) == 1, "prologue-textes.patch.py : diagTeleport introuvable"
PATCHES["NativeMarioFixture"]["prefix"] = b"void v1StoryBookTextTest(const char*, int, bool);\n" + PATCHES["NativeMarioFixture"]["prefix"].replace(_ANCRE_LIVRE,
    _ANCRE_LIVRE +
    b'    if(const char* lv=std::getenv("PETARI_V1_LIVRE")){unsigned long long at=0;char label[64]={0};int zone=0;'
    b'if(std::sscanf(lv,"%llu:%63[^:]:%d",&at,label,&zone)>=2){if(tick==at)v1StoryBookTextTest(label,zone,true);'
    b'else if(tick==at+300||tick==at+600)v1StoryBookTextTest(label,zone,false);}}\n')

# La mise en page doit être créée à la construction de la scène, comme StoryBookDemo::init la crée : créée en cours de
# partie, createAndAddLayoutHolder attend le chargeur asynchrone et le jeu se fige (vu sur d19, sample.txt, image 840).
PATCHES["NativeMarioFixture"]["prefix"] = b"void v1StoryBookTextPrepare();\n" + PATCHES["NativeMarioFixture"]["prefix"]
# Le niveau passe par la liste placementServices (la création isolée de SceneObj_InformationObserver sert à une autre scène).
PATCHES["NativeMarioFixture"]["edits"].append((
    b'        for (int id:placementServices) MR::createSceneObj(id);\n',
    b'        for (int id:placementServices) MR::createSceneObj(id);\n'
    b'        if (std::getenv("PETARI_V1_LIVRE")) v1StoryBookTextPrepare();\n'))
