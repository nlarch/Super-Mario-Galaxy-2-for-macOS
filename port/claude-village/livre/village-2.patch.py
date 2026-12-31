# Version 2 (8 novembre) : remplace village.patch.py. Source V1Village-2 (copies du placement ignorées quand MeetKoopaDemoObj
# crée les cristaux) ; aide de test remise à zéro hors de la scène du prologue.
# V1 étape 9, lot P5 : village du prologue (PeachCastleTown3DZone). Sous PETARI_V1 seulement.
# À charger après v1-livre.patch.py (ancre BeyondTitleSky de NameObjFactory, comme les autres lots du prologue).
# Source : claude-village/livre/V1Village-2.src.cpp (comportement et lecture du DOL décrits en tête du fichier).
# Créateurs, d'après la table du DOL (0x80649970) et ProductMapObjDataTable.bcsv :
#   KoopaAssaultFallObj -> classe propre ; PeachCastleMeteor -> SimpleMapObjWithEffect ; PoleTreeA -> Pole (hauteur G2).
# PeachCastlePlanet : déjà créé par PlanetMapCreatorFunction (PlanetMapDataTable), rien à ajouter.
PATCHES["V1Village"] = {"source": BASE / "claude-village/livre/V1Village-2.src.cpp", "object": "", "add": True,
                        "recipe": "compile-lms.json", "edits": []}
_ANCV = b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'
PATCHES["NameObjFactory"]["prefix"] += (b"NameObj* createV1KoopaAssaultFallObj(const char*);\n"
                                        b"NameObj* createV1SimpleMapObjWithEffect(const char*);\n"
                                        b"NameObj* createV1PoleTree(const char*);\n")
_codeV = b""
for _n, _f in ((b"KoopaAssaultFallObj", b"createV1KoopaAssaultFallObj"),
               (b"PeachCastleMeteor", b"createV1SimpleMapObjWithEffect"),
               (b"PoleTreeA", b"createV1PoleTree")):
    _codeV += (b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "' + _n + b'")) {\n'
               b'                static const Name2CreateFunc v1V' + _n + b' = {"' + _n + b'", ' + _f + b', "' + _n + b'"};\n'
               b'                return &v1V' + _n + b';\n'
               b'            }\n')
PATCHES["NameObjFactory"]["edits"].append((_ANCV, _codeV + _ANCV))

# Aide de test PETARI_V1_VILLAGE_CHUTE (chute des cristaux sans la démo MeetKoopa) : appelée à chaque image de la scène
# du prologue, à côté de PETARI_V1_POSER_PROLOGUE (v1-prologue.patch.py), avec le même compteur d'images.
_ANCP = b'if(ig==at){TVec3f d(x,y,z);MR::setPlayerPos(d);'
if not any(_ANCP in e[1] for e in PATCHES["NativeMarioFixture"]["edits"]):
    sys.exit("village : dépôt PETARI_V1_POSER_PROLOGUE absent (charger après v1-prologue.patch.py)")
PATCHES["NativeMarioFixture"]["prefix"] += b"void v1VillageChuteTest(unsigned);\nvoid v1VillageOublierChutes();\n"
_ANCQ = b'        {static unsigned ip=0;const char* sp=std::getenv("PETARI_V1_PROLOGUE");'
PATCHES["NativeMarioFixture"]["edits"].append((
    _ANCQ,
    b'        if(std::getenv("PETARI_V1_VILLAGE_CHUTE")){static unsigned iv=0;if(!std::strcmp(controller->mCurrSceneControlInfo.mStage,"PeachCastleGalaxy"))'
    b'v1VillageChuteTest(++iv);else if(iv){iv=0;v1VillageOublierChutes();}}\n' + _ANCQ))
