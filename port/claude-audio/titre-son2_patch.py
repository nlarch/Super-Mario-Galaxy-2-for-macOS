# titre-son2 (8 novembre) : a brancher juste apres titre-son. titre-son charge le jeu d'ondes 48 au titre sans en tracer le resultat ;
# l'ancien chemin de l'ecran des fichiers (fichiers-son), qui ecrivait « ondes 48 ... chargement=N », ne tourne plus (gV1MusiqueFichiers
# deja vrai). L'etape etape-fichiers-v1.sh echouait donc sur c189 et c190. On trace ici le meme fait, au meme format :
# chargement=1 si le jeu 48 etait deja charge ou si loadWaveArc reussit, 0 sinon.
PATCHES["FileSelector"]["edits"].append((
    b"        if (scene && scene->mSectionHeap && !scene->mSectionHeap->isWaveLoaded(48, 0)) scene->mSectionHeap->loadWaveArc(48);\n"
    b"        gV1MusiqueFichiers = true;\n",
    b"        bool ondes48 = false;\n"
    b"        if (scene && scene->mSectionHeap) ondes48 = scene->mSectionHeap->isWaveLoaded(48, 0) || scene->mSectionHeap->loadWaveArc(48);\n"
    b"        std::fprintf(stderr, \"[v1-titre] ondes 48 (S_T_TITLE_BGM) chargement=%d\\n\", int(ondes48));\n"
    b"        gV1MusiqueFichiers = true;\n"))
