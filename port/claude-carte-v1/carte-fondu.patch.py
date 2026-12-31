# V1 : fondus blancs entre le vaisseau et la carte (12 novembre 2026, écart G2 de compare-dolphin sur c208 : « coupure au noir entre
# le pont et la carte ; même coupure dans l'autre sens », docs/ecarts-dolphin.md, c02-transition-carte.jpg). Après carte-ciel.
# DOL :
#  - panneau, nerf Move (0x8032CEA0) : à l'image 0x14, monde 1 (0x804E8E90 faux pour les mondes 2 à 6) → 0x80059210 →
#    ModelWipeScene (0x80454800) : fondu système « à modèle » qui montre la planète-vaisseau qui décolle (MarioShipTakeOff.arc :
#    DemoMarioShipTakeOff.canm/.bck) puis blanchit. Le port fermait un cercle noir (closeSystemWipeCircle). ModelWipeScene n'est pas
#    porté : ici, fondu blanc seul (même durée par défaut). Le plan de la planète qui s'élève MANQUE encore.
#  - carte, entrée : openSystemWipeWhiteFade(-1) (0x804E0C80, 0x804E0F90). Le port forçait l'ouverture d'un fondu noir.
#  - carte, sortie (0x804F548C) : closeSystemWipeWhiteFade(-1), puis changement d'état quand le fondu est fini. Le port changeait
#    de scène au même instant, d'où la coupure au noir. Ici : fondu blanc, puis retour au vaisseau, qui rouvre le fondu blanc.
PATCHES["WorldMapAccessPanel"]["edits"].append((
    b'    if (MR::isStep(this, cWipeFrame)) MR::closeSystemWipeCircle(-1);\n',
    b'    // carte-fondu : monde 1, 0x80059210 -> ModelWipeScene (planete-vaisseau qui decolle, puis blanc) ; le modele n\'est pas porte.\n'
    b'    if (MR::isStep(this, cWipeFrame)) { MR::closeSystemWipeWhiteFade(-1); std::fprintf(stderr, "[v1-carte] fondu blanc vers la carte\\n"); }\n'))
_W = PATCHES["WorldMapV1"]["edits"]
_W += [
    (b'    MR::forceOpenSystemWipeFade();\n    v1Routes();\n',
     b'    MR::openSystemWipeWhiteFade(-1);  // DOL 0x804E0C80 : la carte s\'ouvre en fondu blanc\n'
     b'    std::fprintf(stderr, "[v1-carte] fondu blanc a l\'ouverture de la carte\\n");\n'
     b'    v1Routes();\n'),
    (b'    bool mV1EnRoute = false;\n',
     b'    bool mV1EnRoute = false;\n'
     b'    bool mV1SortieBlanc = false;  // To Starship Mario : fondu blanc en cours (DOL 0x804F548C)\n'),
    (b'void WorldMapV1::control() {\n    v1Camera();\n    if (mDecided) return;\n',
     b'void WorldMapV1::control() {\n    v1Camera();\n'
     b'    if (mV1SortieBlanc && !MR::isSystemWipeActive()) {\n'
     b'        mV1SortieBlanc = false; gV1OuvrirBlanc = true;\n'
     b'        std::fprintf(stderr, "[v1-carte] fondu blanc ferme, retour au vaisseau\\n");\n'
     b'        NativeMarioFixture::v1RetourAuVaisseau();\n'
     b'    }\n'
     b'    if (mDecided) return;\n'),
    (b'        else if (a) {\n            std::fprintf(stderr, "[v1-carte] To Starship Mario\\n");\n            mDecided = true;\n            NativeMarioFixture::v1RetourAuVaisseau();\n        }\n',
     b'        else if (a) {\n            std::fprintf(stderr, "[v1-carte] To Starship Mario\\n");\n            mDecided = true;\n'
     b'            MR::closeSystemWipeWhiteFade(-1); mV1SortieBlanc = true;  // DOL 0x804F548C\n'
     b'            std::fprintf(stderr, "[v1-carte] fondu blanc vers le vaisseau\\n");\n'
     b'        }\n'),
    (b'NameObj* createV1WorldMap(const char* pName) {\n',
     b'// Le vaisseau rouvre le fondu blanc ferme par la carte (appele au demarrage de scene, NativeMarioFixture).\n'
     b'bool gV1OuvrirBlanc = false;\n'
     b'void v1OuvrirBlancSiCarte() {\n'
     b'    if (!gV1OuvrirBlanc) return;\n'
     b'    gV1OuvrirBlanc = false;\n'
     b'    MR::openSystemWipeWhiteFade(-1);\n'
     b'    std::fprintf(stderr, "[v1-carte] fondu blanc ouvert au vaisseau\\n");\n'
     b'}\n'
     b'NameObj* createV1WorldMap(const char* pName) {\n'),
    (b'class WorldMapV1 : public LiveActor {\n',
     b'extern bool gV1OuvrirBlanc;\n'
     b'class WorldMapV1 : public LiveActor {\n'),
]
PATCHES["NativeMarioFixture"]["prefix"] += b"void v1OuvrirBlancSiCarte();\n"
PATCHES["NativeMarioFixture"]["edits"].append((
    b'GameSequenceFunction::startScene();started.store(true);MR::forceOpenWipeFade();',
    b'GameSequenceFunction::startScene();started.store(true);MR::forceOpenWipeFade();v1OuvrirBlancSiCarte();'))
