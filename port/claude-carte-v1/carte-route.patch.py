# V1 : le vaisseau roule sur les routes de la carte (12 novembre 2026, retour de Nicolas sur c208 : « quand je choisis un niveau,
# j'y entre directement »). À charger APRÈS carte-entrees.patch.py.
#
# Dolphin (claude-carte-v1/ref/h6, vrai jeu, pointeur sur Sky Station puis A ; captures v0, m-*, n-*, a-*, b-*) :
#   1. A avec le pointeur sur une galaxie : l'icône Starship Mario quitte son plot, suit la route (coin compris) avec une traînée
#      de vapeur et se pose sur la galaxie en moins d'une seconde ; la caméra glisse avec elle. Puis le bandeau
#      « Sky Station Galaxy » (nom, étoiles) s'affiche et le jeu ATTEND : on n'entre pas (n-* : 20 s sans changement).
#   2. A suivant (pointeur ailleurs) : gros plan sur la galaxie, boutons « B Back » et « Fly to This Galaxy » (a-*).
#   3. Le départ demande le bouton « Fly to This Galaxy » (A hors du bouton : rien, b-*). Le port n'a pas ces boutons : A confirme,
#      comme pour « To Starship Mario » (carte-entrees).
# DOL : nerf de déplacement 0x804F7920 (MiniPlayerRocket, état en 0x804E8300) :
#   - chemin calculé vers la destination (0x804F2760 / 0x804F2750), parcouru point par point ; au départ de chaque tronçon :
#     son d'action « Move », caméra de zone du point visé (0x804F82C0, interpolation 90), gauche/droite si |dx| > 1000 ;
#   - tronçon intermédiaire : vitesse += direction × 100, × 0,85, bornée à 400 (r2+0x30E0/0x30E8/0x30E4) ; tronçon suivant à moins
#     de 1000 du point (r2+0x30EC) ;
#   - dernier tronçon : position = mélange de la trajectoire libre (direction × 100 × 0,85 par image) et du segment départ→point,
#     poids getEaseOutValue(image / 26) ; arrivée à l'image 27 ou à moins de 10 (r2+0x30F0) : son « MoveClick », 0x804E86E0 pose
#     le vaisseau sur le point ;
#   - objet suivi par la caméra : du point quitté au point visé, getEaseOutValue(image / 20).
# Sons (ActionSound.bcsv, MiniPlayerRocket) : Move = SE_SY_WMAP_SHIP_MOVE, SE_OJ_WMAP_SHIP_STEAM_RUN, SE_SY_WMAP_SHIP_MOVE_CLICK_TOP ;
# MoveClick = SE_SY_WMAP_SHIP_MOVE_CLICK ; ZoomInGalaxy / ZoomInShip = SE_SY_WMAP_ZOOM_IN_GALAXY ; ZoomOut* = SE_SY_WMAP_ZOOM_OUT_GALAXY.
# Joués en sons système : le modèle du vaisseau de la carte n'a pas d'objet son dans le port.
# Pas porté : bandeau du nom de la galaxie, boutons Back / Fly to This Galaxy, vapeur, orientation de l'icône (0x804E4EA0).
# Le stick passe par le même trajet (un tronçon). Pendant le trajet, la carte n'écoute pas les entrées (comme le nerf du DOL).
_W = PATCHES["WorldMapV1"]["edits"]
_W += [
    (b'    f32 mV1Zoom = 0.0f;\n',
     b'    f32 mV1Zoom = 0.0f;\n'
     b'    // Trajet du vaisseau sur les routes (DOL 0x804F7920)\n'
     b'    s32 mV1Chemin[cMaxPoint];\n'
     b'    s32 mV1CheminN = 0, mV1Pas = 0, mV1Img = 0;\n'
     b'    bool mV1EnRoute = false;\n'
     b'    TVec3f mV1Pos, mV1Vit, mV1Libre, mV1Depart, mV1PrecPos;\n'
     b'    bool v1Partir(s32 dest);\n'
     b'    void v1Rouler();\n'),
    # Le vaisseau suit sa propre position pendant le trajet ; la cible de la camera aussi est menee par le trajet.
    (b'    if (mV1Vaisseau && mV1Camera) { mV1Vaisseau->mPosition.set(mV1Cible);',
     b'    if (mV1Vaisseau && mV1Camera) { mV1Vaisseau->mPosition.set(mV1EnRoute ? mV1Pos : mV1Cible);'),
    (b'    mV1Cible.x += (point.x - mV1Cible.x) * 0.1f; mV1Cible.y += (point.y - mV1Cible.y) * 0.1f; mV1Cible.z += (point.z - mV1Cible.z) * 0.1f;\n',
     b'    if (!mV1EnRoute) { mV1Cible.x += (point.x - mV1Cible.x) * 0.1f; mV1Cible.y += (point.y - mV1Cible.y) * 0.1f; mV1Cible.z += (point.z - mV1Cible.z) * 0.1f; }\n'),
    # Stick : le vaisseau roule vers le voisin au lieu d'y sauter.
    (b'    mCursor = best;\n    std::fprintf(stderr, "[v1-carte] curseur point=%d %s\\n", int(mCursor), galaxyAt(mCursor));\n}\n',
     b'    v1Partir(best);\n}\n'),
    # Galaxie : A ne fait plus entrer ; gros plan et confirmation, comme le vaisseau (Dolphin ref/h6 a-*).
    (b'    std::fprintf(stderr, "[v1-carte] galaxie choisie %s\\n", name);\n    mDecided = true;\n    NativeMarioFixture::v1AllerAuNiveau(true);\n}\n',
     b'    mV1Confirme = true;\n'
     b'    MR::startSystemSE("SE_SY_WMAP_ZOOM_IN_GALAXY", -1, -1);  // ActionSound MiniPlayerRocket ZoomInGalaxy\n'
     b'    std::fprintf(stderr, "[v1-carte] galaxie %s visee : zoom, A confirme Fly to This Galaxy, B retour\\n", name);\n'
     b'}\n'),
    (b'        mV1Confirme = true;\n        MR::startSystemSE("SE_SY_GALAXY_DECIDE", -1, -1);\n',
     b'        mV1Confirme = true;\n        MR::startSystemSE("SE_SY_WMAP_ZOOM_IN_GALAXY", -1, -1);  // ActionSound MiniPlayerRocket ZoomInShip\n'),
    (b'        if (b) { mV1Confirme = false; MR::startSystemSE("SE_SY_GALAXY_DECIDE_CANCEL", -1, -1);',
     b'        if (b) { mV1Confirme = false; MR::startSystemSE("SE_SY_WMAP_ZOOM_OUT_GALAXY", -1, -1);'),
    (b'        else if (a) {\n            std::fprintf(stderr, "[v1-carte] To Starship Mario\\n");\n            mDecided = true;\n            NativeMarioFixture::v1RetourAuVaisseau();\n        }\n',
     b'        else if (a && mCursor != cShipPoint) {\n'
     b'            std::fprintf(stderr, "[v1-carte] Fly to This Galaxy\\n[v1-carte] galaxie choisie %s\\n", galaxyAt(mCursor));\n'
     b'            mDecided = true;\n'
     b'            NativeMarioFixture::v1AllerAuNiveau(true);\n'
     b'        }\n'
     b'        else if (a) {\n            std::fprintf(stderr, "[v1-carte] To Starship Mario\\n");\n            mDecided = true;\n            NativeMarioFixture::v1RetourAuVaisseau();\n        }\n'),
    # Pendant le trajet, aucune entree.
    (b'    f32 x = MR::getSubPadStickX(0), y = MR::getSubPadStickY(0);\n    bool a = MR::testCorePadTriggerA(0), b = MR::testCorePadTriggerB(0);\n',
     b'    if (mV1EnRoute) { v1Rouler(); return; }\n'
     b'    f32 x = MR::getSubPadStickX(0), y = MR::getSubPadStickY(0);\n    bool a = MR::testCorePadTriggerA(0), b = MR::testCorePadTriggerB(0);\n'),
    # Pointeur : A sur un point joignable lance le trajet ; il faudra un autre A sur place pour le gros plan.
    (b'            if (v1Joignable(vise)) {\n'
     b'                if (std::fabs(mPointPos[vise].x - mPointPos[mCursor].x) > 1000.0f) mV1Gauche = mPointPos[vise].x <= mPointPos[mCursor].x;\n'
     b'                mV1Nouvelles = false;\n'
     b'                mCursor = vise;\n'
     b'                std::fprintf(stderr, "[v1-carte] pointeur : curseur point=%d %s\\n", int(mCursor), galaxyAt(mCursor));\n'
     b'            } else {\n',
     b'            if (v1Joignable(vise)) {\n'
     b'                std::fprintf(stderr, "[v1-carte] pointeur : route vers le point %d %s\\n", int(vise), galaxyAt(vise));\n'
     b'                v1Partir(vise);\n'
     b'                return;\n'
     b'            } else {\n'),
    (b'// Joignable : chemin du curseur au point par des routes ouvertes (isOpenLink).\n',
     b'// Trajet : plus court chemin (en troncons) par les routes ouvertes, puis parcours image par image (v1Rouler).\n'
     b'bool WorldMapV1::v1Partir(s32 dest) {\n'
     b'    if (dest < 0 || dest >= mPointNum || dest == mCursor) return false;\n'
     b'    s32 pere[cMaxPoint]; for (s32 i = 0; i < cMaxPoint; ++i) pere[i] = -2;\n'
     b'    s32 file[cMaxPoint]; s32 n = 0, i = 0;\n'
     b'    pere[mCursor] = -1; file[n++] = mCursor;\n'
     b'    while (i < n && pere[dest] == -2) {\n'
     b'        const s32 c = file[i++];\n'
     b'        for (s32 l = 0; l < mLinkNum; ++l) {\n'
     b'            const s32 o = mLinkA[l] == c ? mLinkB[l] : mLinkB[l] == c ? mLinkA[l] : -1;\n'
     b'            if (o < 0 || o >= mPointNum || pere[o] != -2 || !isOpenLink(l)) continue;\n'
     b'            pere[o] = c; file[n++] = o;\n'
     b'        }\n'
     b'    }\n'
     b'    if (pere[dest] == -2) return false;\n'
     b'    s32 inverse[cMaxPoint]; s32 k = 0;\n'
     b'    for (s32 p = dest; p != mCursor && k < cMaxPoint; p = pere[p]) inverse[k++] = p;\n'
     b'    mV1CheminN = k; for (s32 j = 0; j < k; ++j) mV1Chemin[j] = inverse[k - 1 - j];\n'
     b'    mV1Pas = 0; mV1Img = 0; mV1EnRoute = true; mV1Nouvelles = false;\n'
     b'    mV1Pos = mPointPos[mCursor]; mV1Vit.set(0.0f, 0.0f, 0.0f);\n'
     b'    std::fprintf(stderr, "[v1-carte] vaisseau : trajet du point %d au point %d %s en %d troncons\\n", int(mCursor), int(dest), galaxyAt(dest), int(k));\n'
     b'    return true;\n'
     b'}\n'
     b'// Nerf de deplacement du DOL (0x804F7920), image par image.\n'
     b'void WorldMapV1::v1Rouler() {\n'
     b'    if (mV1Img == 0) {\n'
     b'        const s32 suivant = mV1Chemin[mV1Pas];\n'
     b'        mV1PrecPos = mPointPos[mCursor];\n'
     b'        if (std::fabs(mPointPos[mCursor].x - mPointPos[suivant].x) > 1000.0f) mV1Gauche = mPointPos[suivant].x <= mPointPos[mCursor].x;\n'
     b'        mCursor = suivant; ++mV1Pas;  // camera de zone du point vise des le depart (0x804F82C0)\n'
     b'        for (const char* son : {"SE_SY_WMAP_SHIP_MOVE", "SE_OJ_WMAP_SHIP_STEAM_RUN", "SE_SY_WMAP_SHIP_MOVE_CLICK_TOP"}) MR::startSystemSE(son, -1, -1);\n'
     b'        if (mV1Pas >= mV1CheminN) { mV1Libre = mV1Pos; mV1Depart = mV1Pos; mV1Vit.set(0.0f, 0.0f, 0.0f); }\n'
     b'        std::fprintf(stderr, "[v1-carte] vaisseau : troncon %d/%d vers le point %d %s (image de carte %d)\\n", int(mV1Pas), int(mV1CheminN), int(mCursor), galaxyAt(mCursor), int(mFrame));\n'
     b'    }\n'
     b'    const bool dernier = mV1Pas >= mV1CheminN;\n'
     b'    const TVec3f cible = mPointPos[mCursor];\n'
     b'    TVec3f dir(cible.x - mV1Pos.x, cible.y - mV1Pos.y, cible.z - mV1Pos.z);\n'
     b'    const f32 longueur = PSVECMag(&dir);\n'
     b'    if (longueur > 0.0f) dir.set(dir.x / longueur, dir.y / longueur, dir.z / longueur);\n'
     b'    if (dernier) {\n'
     b'        mV1Libre.set(mV1Libre.x + dir.x * 85.0f, mV1Libre.y + dir.y * 85.0f, mV1Libre.z + dir.z * 85.0f);  // 100 x 0,85\n'
     b'        f32 t = f32(mV1Img) / 26.0f; if (t > 1.0f) t = 1.0f;\n'
     b'        t = MR::getEaseOutValue(t, 0.0f, 1.0f, 1.0f);\n'
     b'        const TVec3f l(mV1Depart.x + (cible.x - mV1Depart.x) * t, mV1Depart.y + (cible.y - mV1Depart.y) * t, mV1Depart.z + (cible.z - mV1Depart.z) * t);\n'
     b'        mV1Pos.set(mV1Libre.x + (l.x - mV1Libre.x) * t, mV1Libre.y + (l.y - mV1Libre.y) * t, mV1Libre.z + (l.z - mV1Libre.z) * t);\n'
     b'    } else {\n'
     b'        mV1Vit.set((mV1Vit.x + dir.x * 100.0f) * 0.85f, (mV1Vit.y + dir.y * 100.0f) * 0.85f, (mV1Vit.z + dir.z * 100.0f) * 0.85f);\n'
     b'        const f32 v = PSVECMag(&mV1Vit);\n'
     b'        if (v > 400.0f) mV1Vit.set(mV1Vit.x * 400.0f / v, mV1Vit.y * 400.0f / v, mV1Vit.z * 400.0f / v);\n'
     b'        mV1Pos.set(mV1Pos.x + mV1Vit.x, mV1Pos.y + mV1Vit.y, mV1Pos.z + mV1Vit.z);\n'
     b'    }\n'
     b'    {   // objet suivi par la camera : du point quitte au point vise en 20 images\n'
     b'        f32 t = f32(mV1Img) / 20.0f; if (t > 1.0f) t = 1.0f;\n'
     b'        t = MR::getEaseOutValue(t, 0.0f, 1.0f, 1.0f);\n'
     b'        mV1Cible.set(mV1PrecPos.x + (cible.x - mV1PrecPos.x) * t, mV1PrecPos.y + (cible.y - mV1PrecPos.y) * t, mV1PrecPos.z + (cible.z - mV1PrecPos.z) * t);\n'
     b'    }\n'
     b'    std::fprintf(stderr, "[v1-carte] vaisseau image %d : %.0f,%.0f,%.0f ; camera suit %.0f,%.0f,%.0f\\n", int(mV1Img), mV1Pos.x, mV1Pos.y, mV1Pos.z, mV1Cible.x, mV1Cible.y, mV1Cible.z);\n'
     b'    ++mV1Img;\n'
     b'    TVec3f e(cible.x - mV1Pos.x, cible.y - mV1Pos.y, cible.z - mV1Pos.z);\n'
     b'    const f32 reste = PSVECMag(&e);\n'
     b'    bool fin = dernier && mV1Img >= 27;\n'
     b'    if (!fin) {\n'
     b'        if (reste < 10.0f && PSVECMag(&mV1Vit) < 1.0f) fin = true;\n'
     b'        else if (!dernier && reste < 1000.0f) fin = true;\n'
     b'    }\n'
     b'    if (!fin) return;\n'
     b'    if (!dernier) { mV1Img = 0; return; }\n'
     b'    mV1Pos = cible; mV1Cible = cible; mV1Vit.set(0.0f, 0.0f, 0.0f); mV1EnRoute = false;  // 0x804E86E0\n'
     b'    MR::startSystemSE("SE_SY_WMAP_SHIP_MOVE_CLICK", -1, -1);  // ActionSound MiniPlayerRocket MoveClick\n'
     b'    std::fprintf(stderr, "[v1-carte] curseur point=%d %s (arrivee du vaisseau, image de carte %d)\\n", int(mCursor), galaxyAt(mCursor), int(mFrame));\n'
     b'}\n'
     b'// Joignable : chemin du curseur au point par des routes ouvertes (isOpenLink).\n'),
]
