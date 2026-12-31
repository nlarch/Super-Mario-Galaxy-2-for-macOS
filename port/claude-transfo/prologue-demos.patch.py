# V1 étape 9, lot P4 (démos du prologue). A charger dans patches.py après prologue-livre.patch.py.
#
# Lecteur de feuilles de démo G2. Lu dans le DOL (claude-transfo/rea/p4/) :
#  - DemoFunction::loadDemoArchive (0x801387D0) : une archive par zone, « /StageData/<zone>/<zone>Demo.arc »
#    (makeDemoArchiveFileName 0x80025940 -> 0x8045B050), seulement si le fichier existe ; tableau rangé en DemoDirector+0x28.
#    Le port le fait déjà (demo-profile-v25, DemoDirector::mNativeZoneResources, sous NativeMarioFixture).
#  - DemoFunction::createSheetParser (0x80138880) : archive de la zone du groupe de démo (DemoExecutor+0x0E, zone de
#    placement), puis tryCreateCsvParser(archive, « Demo%s%s.bcsv », nom de feuille, suffixe) ; pas d'archive -> 0 entrée.
#    Le port s'arrêtait là (OSPanic « needs zone-aware executor placement »).
#  - DemoExecutor::init (0x80136AD0) : nom de feuille lu, puis les gardiens (Time, SubPart, Player, Camera, Action, Wipe,
#    Sound) lisent leur feuille dès leur construction : la zone doit être connue avant.
# Données du disque : PeachCastle2DZone « LetterFromPeach » ; PeachCastleTown3DZone « MeetKoopa », « RideSpinDriver » ;
# PeachCastle2DTicoMeetsZone « MeetTicoBaby » (DemoObjInfo, couche A ; feuilles csv/Demo<nom><suffixe>.bcsv).

# Sources du lot P4 : copies propres à ce patch (les fichiers sans « -p4 » restent ceux livrés le 7 novembre, compilés par
# prologue-textes et prologue-livre sans ce patch). OpeningDemoObj-p4 attend l'interrupteur SW_APPEAR 1010 : il ne marche
# qu'avec la SwitchArea du prologue, ajoutée plus bas.
PATCHES["OpeningDemoObj"]["source"] = BASE / "claude-transfo/OpeningDemoObj-p4.src.cpp"
PATCHES["StoryBookDemo"]["source"] = BASE / "claude-transfo/StoryBookDemo-p4.src.cpp"
PATCHES["StoryBookText"]["source"] = BASE / "claude-transfo/StoryBookText-p4.src.cpp"

_DEMO25 = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/demo-profile-v25"
PATCHES["StoryBookDemo"]["extra_include"] = str(_DEMO25 / "include")
_DEMOSRC = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Demo"

# Zone de placement de chaque groupe de démo (DemoExecutor+0x0E dans le DOL), notée avant la création des gardiens.
PATCHES["DemoExecutor"] = {
    "source": _DEMOSRC / "DemoExecutor.cpp",
    "object": "DemoExecutor.cpp.o",
    "prefix": b"class DemoExecutor; class JMapInfoIter; void v1NoterZoneDemo(const DemoExecutor*, long);\nnamespace MR { int getPlacedZoneId(const JMapInfoIter&); }\n",
    "edits": [
        (b"    mSheetName = MR::getDemoSheetName(rIter);\n",
         b"    mSheetName = MR::getDemoSheetName(rIter);\n"
         b"    v1NoterZoneDemo(this, MR::getPlacedZoneId(rIter));\n"),
    ],
    "extra_include": str(_DEMO25 / "include"),
}

PATCHES["DemoFunction"] = {
    "source": _DEMO25 / "DemoFunction.sjis.cpp",
    "object": "DemoFunction.o",
    "extra_include": str(_DEMO25 / "include"),
    "edits": [
        (b'namespace DemoFunction {\n    DemoDirector* getDemoDirector() {\n',
         b'#include <cstdlib>\n'
         b'namespace MR { s32 getZoneNum(); const char* getZoneNameFromZoneId(s32); }\n'
         b'namespace {\n'
         b'    struct V1ZoneDemo { const DemoExecutor* executor; long zone; };\n'
         b'    V1ZoneDemo sV1ZonesDemo[64]; int sV1NbZonesDemo = 0;\n'
         b'    long v1ZoneDemo(const DemoExecutor* e) {\n'
         b'        for (int i = 0; i < sV1NbZonesDemo; ++i) if (sV1ZonesDemo[i].executor == e) return sV1ZonesDemo[i].zone;\n'
         b'        return -1;\n'
         b'    }\n'
         b'}\n'
         b'void v1NoterZoneDemo(const DemoExecutor* e, long zone) {\n'
         b'    for (int i = 0; i < sV1NbZonesDemo; ++i) if (sV1ZonesDemo[i].executor == e) { sV1ZonesDemo[i].zone = zone; return; }\n'
         b'    if (sV1NbZonesDemo >= 64) OSPanic(__FILE__, __LINE__, "trop de groupes de demo (64)");\n'
         b'    sV1ZonesDemo[sV1NbZonesDemo].executor = e; sV1ZonesDemo[sV1NbZonesDemo].zone = zone; ++sV1NbZonesDemo;\n'
         b'    std::fprintf(stderr, "[v1-demo] groupe %s, zone %ld (%s)\\n", e->mSheetName ? e->mSheetName : "?", zone,\n'
         b'                 zone >= 0 && zone < MR::getZoneNum() ? MR::getZoneNameFromZoneId(zone) : "?");\n'
         b'}\n'
         b'namespace DemoFunction {\n'
         b'    // 0x80138D60(0) : premiere sous-partie active de la demo courante (DemoDirector+0x14, gardien SubPart +0x28).\n'
         b'    const char* v1PartieCourante() {\n'
         b'        DemoDirector* director = getDemoDirector();\n'
         b'        if (director == nullptr || director->mExecutor == nullptr) return nullptr;\n'
         b'        const DemoSubPartKeeper* keeper = director->mExecutor->mSubPartKeeper;\n'
         b'        for (s32 i = 0; i < keeper->mNumSubPartInfos; ++i)\n'
         b'            if (keeper->isDemoPartActive(keeper->mSubPartInfos[i].mSubPartName)) return keeper->mSubPartInfos[i].mSubPartName;\n'
         b'        return nullptr;\n'
         b'    }\n'
         b'}\n'
         b'namespace DemoFunction {\n    DemoDirector* getDemoDirector() {\n'),
        (b'        if (NativeMarioFixture::enabled())\n'
         b'            OSPanic(__FILE__,__LINE__,"G2 timed-demo sheet parser needs zone-aware executor placement; outside native normal fixture (suffix=%s)",\n'
         b'                    pNameSuffix ? pNameSuffix : "(null)");\n',
         b'        if (NativeMarioFixture::enabled()) {\n'
         b'            // DOL 0x80138880 : archive de la zone du groupe, sinon aucune entree.\n'
         b'            DemoDirector* director = getDemoDirector();\n'
         b'            const long zone = v1ZoneDemo(pExecutor);\n'
         b'            *pMap = nullptr;\n'
         b'            if (zone < 0 || zone >= director->mNativeZoneCount)\n'
         b'                OSPanic(__FILE__,__LINE__,"groupe de demo sans zone connue (feuille %s%s)",pExecutor->mSheetName,pNameSuffix);\n'
         b'            ResourceHolder* holder = director->mNativeZoneResources[zone];\n'
         b'            if (holder == nullptr) return 0;\n'
         b'            JMapInfo* zoneMap = MR::tryCreateCsvParser(holder, "Demo%s%s.bcsv", pExecutor->mSheetName, pNameSuffix);\n'
         b'            *pMap = zoneMap;\n'
         b'            const s32 n = zoneMap && zoneMap->mData ? zoneMap->mData->mNumEntries : 0;\n'
         b'            std::fprintf(stderr, "[v1-demo] feuille Demo%s%s : %d lignes (zone %ld)\\n", pExecutor->mSheetName, pNameSuffix, int(n), zone);\n'
         b'            return n;\n'
         b'        }\n'),
    ],
}

# Groupes de démo : retirés en V1 hors du premier niveau (v1-etape5, lecteur non porté) ; rendus au prologue.
PATCHES["PlacementInfoOrdered"]["prefix"] = PATCHES["PlacementInfoOrdered"]["prefix"].replace(
    b'        for(const char* n:cVide)if(!std::strcmp(name,n))return true;\n',
    b'        for(const char* n:cVide)if(!std::strcmp(name,n)&&!(!std::strcmp(n,"DemoGroup")&&MR::isEqualStageName("PeachCastleGalaxy")))return true;\n', 1)
assert b'MR::isEqualStageName("PeachCastleGalaxy")))return true;' in PATCHES["PlacementInfoOrdered"]["prefix"], "prologue-demos : cVide introuvable"

# Ressources de l'objet d'ouverture (OpeningDemoObj.src.cpp, init 0x80141060) : étoile filante, ciel, tuyau.
# Les mises en page PrologueText et PeachLetterMini se chargent à leur création (comme StoryBookText).
PATCHES["NameObjFactory"]["edits"].append((
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "OpeningDemoObj")) {\n'
    b'                pCollector->addArchive("PeachShootingStar");\n'
    b'                pCollector->addArchive("PeachPrologueSky");\n'
    b'                pCollector->addArchive("EarthenPipe");\n'
    b'            }\n'
    b'            // Bounded HOST collector adaptation: source initActor needs Stem then attached Fruit.\n'))

# SwitchArea au prologue : la SwitchArea de la galaxie racine (155, -5272, 238, SW_A 1010), sous le départ de Mario,
# allume l'interrupteur qui fait apparaître OpeningDemoObj (SW_APPEAR 1010) : c'est elle qui lance la démo d'ouverture.
# Le créateur du port s'arrête hors du profil de composition (premier niveau) : créateur V1, PeachCastleGalaxy seulement.
PATCHES["NameObjFactory"]["prefix"] += b"namespace MR { bool isEqualStageName(const char*); }\n"
PATCHES["NameObjFactory"]["edits"] += [
    (b'    const NameObjFactory::Name2CreateFunc originalSwitchArea = { "SwitchArea", createOriginalSwitchArea, nullptr };\n',
     b'    const NameObjFactory::Name2CreateFunc originalSwitchArea = { "SwitchArea", createOriginalSwitchArea, nullptr };\n'
     b'    NameObj* createV1SwitchArea(const char* name) { return new SwitchArea(-1, name); }\n'
     b'    const NameObjFactory::Name2CreateFunc v1SwitchArea = { "SwitchArea", createV1SwitchArea, nullptr };\n'),
    (b'            if (NativeOriginalStageComposition::requested() && MR::isEqualString(pName, "SwitchArea"))\n',
     b'            if (std::getenv("PETARI_V1") && MR::isEqualStageName("PeachCastleGalaxy") && MR::isEqualString(pName, "SwitchArea"))\n'
     b'                return &v1SwitchArea;\n'
     b'            if (NativeOriginalStageComposition::requested() && MR::isEqualString(pName, "SwitchArea"))\n'),
]
_V1FORME = b'static bool v1ZoneG2SurForme(const char* n){if(!std::getenv("PETARI_V1"))return false;'
assert PATCHES["AreaObj"]["prefix"].count(_V1FORME) == 1, "prologue-demos : v1ZoneG2SurForme introuvable"
PATCHES["AreaObj"]["prefix"] = PATCHES["AreaObj"]["prefix"].replace(_V1FORME,
    b'namespace MR { bool isEqualStageName(const char*); }\n' + _V1FORME +
    b'if(!std::strcmp(n,"SwitchArea"))return MR::isEqualStageName("PeachCastleGalaxy");')

# Actions de démo : numérotation G2 (DemoActionInfo::executeActionFirst 0x80134300, executeActionLast 0x80134550).
# Le port garde la table SMG1 (0 apparition, 1 mort, 2 foncteur...) : au G2, 1 apparition (+0x2C), 2 mort (+0x34),
# 3 foncteur, 4 nerf, 5/6 interrupteur A/B allumé, 7/8 modèle montré/caché, 9 dialogue de démo, 10/11 dialogue sans pause,
# 12/13 interrupteur A/B éteint, 14/15 requestMovementOff/On, 16/17 texte du livre (0x801473E0 avec 1/0), 18 texte du livre
# avec la durée de la partie (0x80147450), 19 attente de pause du livre (0x80147420). Interpolation des animations de
# dialogue remise à -1 en fin pour 10, 18 et 20. Vu sur p4b : le tuyau (type 1) était tué au lieu d'apparaître.
_DAK_FIRST_OLD = (
    b'    LiveActor* actor;\n'
    b'    for (s32 i = 0; i < mCastCount; i++) {\n'
    b'        actor = mCastList[i];\n'
    b'        if (mActionType == 2) {\n')
PATCHES["DemoActionKeeper"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Demo/DemoActionKeeper.cpp",
    "object": "DemoActionKeeper.cpp.o",
    "extra_include": str(_DEMO25 / "include"),
    "prefix": b"#include <cstdio>\n#include <cstring>\nvoid v1LivreTexteDemo(bool);\nvoid v1LivreTexteDemoDuree(long);\nvoid v1LivreAttentePause();\n"
              b"class LiveActor; class NameObj; namespace MR { void requestMovementOff(NameObj*); void requestMovementOn(LiveActor*); }\n"
              b"namespace DemoFunction { int getDemoPartTotalStepFunction(const char*); const char* v1PartieCourante(); }\n",
    "edits": [
        # Exécuteur actif introuvable : tracé et sauté (le DOL n'a pas de garde ; écart du port à comprendre).
        (b'        DemoExecutor* executor = DemoFunction::findDemoExecutorActive(pActor);\n'
         b'        for (s32 i = 0; i < executor->mTalkAnimCtrl.size(); i++) {\n',
         b'        DemoExecutor* executor = DemoFunction::findDemoExecutorActive(pActor);\n'
         b'        if (executor == nullptr) { std::fprintf(stderr, "[v1-demo] interpolation : aucun groupe actif pour %s\\n", pActor ? pActor->mName : "?"); return; }\n'
         b'        for (s32 i = 0; i < executor->mTalkAnimCtrl.size(); i++) {\n'),
        (_DAK_FIRST_OLD,
         b'    // Livre (nom SJIS ci-dessous) : aucun enregistrement trouve dans le DOL ; actions 16 a 19 sans acteur.\n'
         b'    if (mCastCount == 0 && mActionType >= 16 && mActionType <= 19 && mCastName && !std::strcmp(mCastName, "\\227\\126\\202\\327\\202\\351\\212\\107\\226\\173")) {\n'
         b'        std::fprintf(stderr, "[v1-demo] action %d sur le livre (partie %s)\\n", int(mActionType), mPartName ? mPartName : "?");\n'
         b'        if (mActionType == 16) v1LivreTexteDemo(true);\n'
         b'        else if (mActionType == 17) v1LivreTexteDemo(false);\n'
         b'        else if (mActionType == 18) { const char* partie = DemoFunction::v1PartieCourante();\n'
         b'            v1LivreTexteDemoDuree(MR::isNullOrEmptyString(partie) ? -1 : DemoFunction::getDemoPartTotalStepFunction(partie)); }\n'
         b'        else v1LivreAttentePause();\n'
         b'    }\n'
         b'    LiveActor* actor;\n'
         b'    for (s32 i = 0; i < mCastCount; i++) {\n'
         b'        actor = mCastList[i];\n'
         b'        std::fprintf(stderr, "[v1-demo] action %d sur %s (partie %s)\\n", int(mActionType), actor->mName, mPartName ? mPartName : "?");\n'
         b'        switch (mActionType) {\n'
         b'        case 1: actor->appear(); break;\n'
         b'        case 2: actor->kill(); break;\n'
         b'        case 3: if (mFunctors[i]) mFunctors[i]->operator()(); else std::fprintf(stderr, "[v1-demo] foncteur absent pour %s\\n", actor->mName); break;\n'
         b'        case 4: if (mNerves[i]) actor->setNerve(mNerves[i]); else std::fprintf(stderr, "[v1-demo] nerf absent pour %s\\n", actor->mName); break;\n'
         b'        case 5: MR::onSwitchA(actor); break;\n'
         b'        case 6: MR::onSwitchB(actor); break;\n'
         b'        case 7: MR::showModel(actor); break;\n'
         b'        case 8: MR::hideModel(actor); break;\n'
         b'        case 9: MR::tryTalkTimeKeepDemoMarioPuppetable(::findTalkMessageCtrl(actor)); break;\n'
         b'        case 10: case 11: MR::tryTalkTimeKeepDemoWithoutPauseMarioPuppetable(::findTalkMessageCtrl(actor)); break;\n'
         b'        case 12: MR::offSwitchA(actor); break;\n'
         b'        case 13: MR::offSwitchB(actor); break;\n'
         b'        case 14: MR::requestMovementOff(actor); break;\n'
         b'        case 15: MR::requestMovementOn(actor); break;\n'
         b'        case 16: v1LivreTexteDemo(true); break;\n'
         b'        case 17: v1LivreTexteDemo(false); break;\n'
         b'        case 18: { const char* partie = DemoFunction::v1PartieCourante();\n'
         b'                   v1LivreTexteDemoDuree(MR::isNullOrEmptyString(partie) ? -1 : DemoFunction::getDemoPartTotalStepFunction(partie)); } break;\n'
         b'        case 19: v1LivreAttentePause(); break;\n'
         b'        default: break;\n'
         b'        }\n'
         b'        if (true) {} else if (mActionType == 2) {\n'),
        (b'        if (mActionType == 9) {\n            ::setTalkAnimCtrlInterpole(actor, -1);\n',
         b'        if (mActionType == 10 || mActionType == 18 || mActionType == 20) {\n            ::setTalkAnimCtrlInterpole(actor, -1);\n'),
    ],
}

# Balise taille de police (groupe 4) : table des groupes G2 en 0x806F22E8 (1 affichage, 2 son, 3 image, 4 taille de police,
# 5 localisation, 6 nombre, 7 chaîne, 0 système, 10 police). Le port envoyait tout groupe inconnu au traitement d'image
# (OSPanic « MSBT picture requires bounded group3 », vu sur p4f avec StoryBook_MeetTicoBaby000, balise 4/2).
# exeFontSizeGroup (0x80469AA0) : balise 0 = 0.75, 1 = 1, 2 = 1.5 (r2+0x2694, +0x2698) ; au tracé largeur et hauteur,
# au calcul de taille la largeur seule. Le facteur de largeur G2 (+0x4C) n'existe pas dans le port : 1 (supposé).
PATCHES["CustomTagProcessor"]["edits"] += [
    (b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n',
     b'CustomTagProcessor::Operation processMsbtFontSize(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,const galaxy2::message::Tag& tag) {\n'
     b'    if(!owner->mNoCharSpace&&!(context->flags&1)) context->writer->MoveCursorX(context->writer->GetCharSpace());\n'
     b'    const unsigned t=tag.getTag();\n'
     b'    if(t<=2){\n'
     b'        const f32 f=t==0?0.75f:(t==2?1.5f:1.0f);\n'
     b'        if(!rect) context->writer->SetFontSize(f*owner->mFontWidth,f*owner->mFontHeight);\n'
     b'        else context->writer->SetFontSize(f*owner->mFontWidth,owner->mFontHeight);\n'
     b'    }\n'
     b'    context->str+=tag.getSkipLength();\n'
     b'    return CustomTagProcessor::OPERATION_NO_CHAR_SPACE;\n'
     b'}\n\n'
     b'CustomTagProcessor::Operation processMsbtPicture(CustomTagProcessor* owner,nw4r::ut::Rect* rect,CustomTagProcessor::ContextType* context,nw4r::ut::Font& pictureFont) {\n'),
    (b'        if(sourceTag.getGroup()==2)\n            return PetariNative::processMsbtSound(this,rect,context,sourceTag);\n',
     b'        if(sourceTag.getGroup()==2)\n            return PetariNative::processMsbtSound(this,rect,context,sourceTag);\n'
     b'        if(sourceTag.getGroup()==4)\n            return PetariNative::processMsbtFontSize(this,rect,context,sourceTag);\n'),
    (b'        if(sourceTag.getGroup()==2)\n            return PetariNative::processMsbtSound(this,nullptr,context,sourceTag);\n',
     b'        if(sourceTag.getGroup()==2)\n            return PetariNative::processMsbtSound(this,nullptr,context,sourceTag);\n'
     b'        if(sourceTag.getGroup()==4)\n            return PetariNative::processMsbtFontSize(this,nullptr,context,sourceTag);\n'),
]

