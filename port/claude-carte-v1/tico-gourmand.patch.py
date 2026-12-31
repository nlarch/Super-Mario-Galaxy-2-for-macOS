# V1 : Luma gourmand du vaisseau (TicoFatStarPiece), taille de départ (11 novembre 2026, remarque de Nicolas sur c206 :
# « le Luma gourmand est déjà obèse »). À charger après claude-transfo/personnages.patch.py (PnjVaisseau).
# DOL G2, init 0x80369630 : après le modèle, startBva « Small0 » (0x8000A040), startBrk « Normal » (0x8000A010), puis
# image de la visibilité = 0 et vitesse 0 (0x80009BB0). Ensuite 0x8036AA20 / 0x8036AA90 : échelle = 1,0 + (1,9 - 1,0) × part
# mangée (r2 = 0x807DECA0 : +0x930 = 1,0 ; +0x954 = 1,9), image de Small0 = part mangée × longueur de l'animation.
# TicoFatStarPiece.arc a trois corps (Small0/1/2.bva, Big0/1/2.bva) : sans animation de visibilité, le port les montrait
# tous à la fois, donc le plus gros. Rien n'est mangé dans la V1 : image 0, échelle 1,0.
# Non porté : l'appétit (Star Bits donnés, FatRed, Eat*, Metamorphosis), et la condition de présence du DOL
# (0x804D73F0 : demande en cours du vaisseau, champ +0x18 >= 0 ; sinon makeActorDead), en attente de la référence Dolphin.
PATCHES["PnjVaisseau"]["edits"].append((
    b'    if (!std::strcmp(mDef->type, "KinopioPostman")) {\n',
    b'    if (!std::strcmp(mDef->type, "TicoFatStarPiece")) {\n'
    b'        // init 0x80369630 : corps Small0 tenu a l\'image 0 (rien mange), couleur Normal ; echelle 1,0 (0x8036AA20).\n'
    b'        MR::startBva(this, "Small0");\n'
    b'        MR::setBvaFrameAndStop(this, 0.0f);\n'
    b'        MR::startBrk(this, "Normal");\n'
    b'        std::fprintf(stderr, "[v1-pnj] TicoFatStarPiece : corps Small0 image 0, couleur Normal, echelle %.2f\\n", mScale.x);\n'
    b'    }\n'
    b'    if (!std::strcmp(mDef->type, "KinopioPostman")) {\n'))
