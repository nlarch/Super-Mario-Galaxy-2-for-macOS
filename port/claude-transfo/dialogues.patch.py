# V1 étape 6 : Meister au vaisseau et ouverture des dialogues. Sous PETARI_V1 seulement.
# À exécuter depuis patches.py après claude-transfo/transfo.patch.py :
#   exec(open(str(BASE/"claude-transfo/dialogues.patch.py"),encoding="utf-8").read())
# Comportement et limites : claude-transfo/rapport.md.
PATCHES["Meister"] = {"source": BASE / "claude-transfo/Meister.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1Meister(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "Meister")) {\n'
    b'                static const Name2CreateFunc v1Meister = {"Meister", createV1Meister, "Meister"};\n'
    b'                return &v1Meister;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
# Meister.arc ne porte que le modèle : ses animations sont dans MeisterAnim.arc (disque G2).
PATCHES["NameObjFactory"]["edits"].append((
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "Meister")) pCollector->addArchive("MeisterAnim");\n'
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n'))
# La trace [v1-vaisseau] … sol= vient de claude-v1/v1-pont.patch.py, à charger avant ce patch : l'aide de test s'y ancre.
# Aide de test (PETARI_V1_PLACER="IMAGE:x,y,z;...") : à l'image IMAGE du vaisseau, Mario est posé en x,y,z, pour parler à un personnage précis.
PATCHES["NativeMarioFixture"]["edits"].append((
    b'std::fprintf(stderr,"[v1-vaisseau] image=%u mario=%.0f,%.0f,%.0f sol=%d\\n",it,p.x,p.y,p.z,int(MR::isOnGroundPlayer()));',
    b'std::fprintf(stderr,"[v1-vaisseau] image=%u mario=%.0f,%.0f,%.0f sol=%d\\n",it,p.x,p.y,p.z,int(MR::isOnGroundPlayer()));}'
    b'if(const char* pl=std::getenv("PETARI_V1_PLACER"))if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"MarioFaceShipGalaxy")){static unsigned fait=0;'
    b'for(const char* q=pl;q&&*q;){unsigned at=0;float x=0,y=0,z=0;if(std::sscanf(q,"%u:%f,%f,%f",&at,&x,&y,&z)!=4)break;'
    b'if(it==at&&fait!=at){fait=at;TVec3f d(x,y,z);MR::setPlayerPos(d);std::fprintf(stderr,"[v1-placer] image=%u mario pose en %.0f,%.0f,%.0f\\n",it,x,y,z);}'
    b'q=std::strchr(q,59);if(q)++q;}'))
# Balises d'affichage MSBT (groupe 1), d'après CustomTagProcessor::exeDisplayGroup du DOL (0x804691E0) : 0 attente
# (ajoutée au fondu, au tracé seulement, 0x8046A790), 1 fin de page (opération 4), 2 et 3 décalage et centrage, autres sans effet.
# Le port les envoyait aux images (groupe 3) : arrêt sur « group=1 tag=0 » au premier message du Tico du vaisseau.
# Décalage et centrage ne sont pas portés pour le format MSBT : arrêt explicite s'ils apparaissent.
PATCHES["CustomTagProcessor"]["edits"] += [
    (b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n',
     b'CustomTagProcessor::Operation processMsbtDisplay(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {\n'
     b'    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());\n'
     b'    CustomTagProcessor::Operation operation=CustomTagProcessor::OPERATION_NO_CHAR_SPACE;\n'
     b'    if(tag.getTag()==0){\n'
     b'        std::uint16_t frames=0;\n'
     b'        if(tag.getParam16(0,frames)!=galaxy2::message::Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT wait parameter missing");\n'
     b'        if(!rect) owner->mAlphaCtrl.mWaitTime+=frames;\n'
     b'    } else if(tag.getTag()==1) operation=CustomTagProcessor::OPERATION_END_DRAW;\n'
     b'    else if(tag.getTag()==2||tag.getTag()==3) OSPanic(__FILE__,__LINE__,"MSBT display offset/center not ported: tag=%u",unsigned(tag.getTag()));\n'
     b'    context->str+=tag.getSkipLength();\n'
     b'    return operation;\n'
     b'}\n\n'
     b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n'),
    (b'        if(sourceTag.getGroup()==6)\n            return PetariNative::processMsbtNumber(this,rect,context);\n',
     b'        if(sourceTag.getGroup()==6)\n            return PetariNative::processMsbtNumber(this,rect,context);\n'
     b'        if(sourceTag.getGroup()==1)\n            return PetariNative::processMsbtDisplay(this,rect,context,sourceTag);\n'),
    (b'        if(sourceTag.getGroup()==6)\n            return PetariNative::processMsbtNumber(this,nullptr,context);\n',
     b'        if(sourceTag.getGroup()==6)\n            return PetariNative::processMsbtNumber(this,nullptr,context);\n'
     b'        if(sourceTag.getGroup()==1)\n            return PetariNative::processMsbtDisplay(this,nullptr,context,sourceTag);\n'),
]
# Balise MSBT de localisation (groupe 5), d'après exeLocalizeGroup (0x80469C80) et ReplaceTagProcessor (0x8048CCF0, 0x8048CD50) :
# numéro 0 = nom du joueur, forme sur l'octet 0 (« System_PlayerName0%02d », ou 1 pour Luigi), écrit comme une chaîne ; autres numéros : rien.
PATCHES["CustomTagProcessor"]["edits"] += [
    (b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n',
     b'CustomTagProcessor::Operation processMsbtLocalize(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {\n'
     b'    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());\n'
     b'    PetariChar16 string[64]={0};\n'
     b'    if(tag.getTag()==0){\n'
     b'        std::uint8_t form=0;\n'
     b'        if(tag.getParam8(0,form)!=galaxy2::message::Status::Ok) OSPanic(__FILE__,__LINE__,"MSBT player name form missing");\n'
     b'        ReplaceTagProcessor::exeLocalizeGroupPlayerName(string,form);\n'
     b'    }\n'
     b'    owner->writeString(rect,string,context);\n'
     b'    context->str+=tag.getSkipLength();\n'
     b'    return CustomTagProcessor::OPERATION_DEFAULT;\n'
     b'}\n\n'
     b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n'),
    (b'            return PetariNative::processMsbtDisplay(this,rect,context,sourceTag);\n',
     b'            return PetariNative::processMsbtDisplay(this,rect,context,sourceTag);\n'
     b'        if(sourceTag.getGroup()==5)\n            return PetariNative::processMsbtLocalize(this,rect,context,sourceTag);\n'),
    (b'            return PetariNative::processMsbtDisplay(this,nullptr,context,sourceTag);\n',
     b'            return PetariNative::processMsbtDisplay(this,nullptr,context,sourceTag);\n'
     b'        if(sourceTag.getGroup()==5)\n            return PetariNative::processMsbtLocalize(this,nullptr,context,sourceTag);\n'),
]
