# V1 : carte du monde 1 fidèle au jeu (10 novembre 2026). Sous PETARI_V1 seulement. À charger juste après
# claude-v1/v1-carte-dessin.patch.py (il en modifie le texte).
# Constaté sur c193 (capture de Nicolas, claude-run/captures/etape-c193-carte-75.png) : caméra basse, objets énormes,
# nuages en avant-plan, route jaune qui traverse le vaisseau, Lubba géant au-dessus.
# Causes trouvées (données du disque et DOL G2, lecture du comportement, pas de recopie) :
# 1. Caméra. La carte n'a pas de caméra « calée à l'œil » : le contrôleur de carte charge /ObjectData/WorldMapCamera.arc
#    (DOL 0x804EB320) et lance, à chaque arrivée sur un point, la caméra d'événement « e:エリア(NN)[右] » ou « [左] »
#    (DOL 0x804F82C0, format 0x807030A0/0x807030B4). NN = LayerNo du point (table des points, DOL 0x804EE1F0 : champ +0xC) ;
#    [左] si le dernier pas a fait reculer x de plus de 1000 (DOL 0x804F7920, constante r2+0x3104), [右] sinon.
#    Ces caméras sont CAM_TYPE_2D_SLIDE (CameraSlide::calc) : axe (1,0,0), haut (0,0.9,-0.7), point (0,0,6000),
#    distance 45000, champ 26, décalage x propre à la zone (zone 00 : 5000 ; vaisseau = point 0, LayerNo 0).
#    Le port avait 15000, champ 45, inclinaison 27° : trois fois trop près, d'où les objets énormes et les nuages devant.
#    Ici : même calcul que CameraSlide::calc, paramètres lus dans WorldMapCamera.arc, posés sur la caméra programmable.
# 2. Routes. MiniRouteLine.bdl va de x=0 à x=1000 (sommets VTX1, échelle 1/32), largeur ±180 en z. Le DOL (0x804EB500)
#    met le centre de visibilité à position + direction × échelle.x × 1000 × 0,5 : la route part du point A et s'étire en x.
#    Le port la centrait à mi-chemin et l'étirait en z sur 200 : route deux fois trop longue, passant à travers le vaisseau.
# 3. Mini-galaxies : position du point + PosOffset (Galaxy.bcsv, 2500 en y) et échelle ScaleMin (1,3), au lieu du point nu.
# Non porté : la caméra « ワールドニュース » de la première visite (e22, dialogue de Lubba), les routes fermées en
# pointillés, le passage animé entre deux caméras (camint 120 : ici lissage simple).
_W = PATCHES["WorldMapV1"]["edits"]
_W.append((b'    bool mV1Camera = false;\n',
           b'    bool mV1Camera = false;\n'
           b'    s32 mPointLayer[cMaxPoint];\n'
           b'    bool mV1Gauche = false;\n'
           b'    bool mV1CamPret = false;\n'
           b'    TVec3f mV1Vise, mV1Oeil;\n'
           b'    void v1CameraZone(TVec3f* pVise, TVec3f* pOeil, TVec3f* pHaut, f32* pFovy) const;\n'))
# LayerNo des points (zone caméra), lu avec la position.
_W.append((b'        mGalaxyName[mPointNum][0] = 0;\n',
           b'        mGalaxyName[mPointNum][0] = 0;\n'
           b'        mPointLayer[mPointNum] = pos.getInt(r, Bcsv::hash("LayerNo"));\n'))
# Mini-galaxies : décalage et échelle de Galaxy.bcsv.
_W.append((b'            obj->mPosition.set(mPointPos[point]);\n',
           b'            obj->mPosition.set(mPointPos[point].x + galaxy.getFloat(r, Bcsv::hash("PosOffsetX")),\n'
           b'                               mPointPos[point].y + galaxy.getFloat(r, Bcsv::hash("PosOffsetY")),\n'
           b'                               mPointPos[point].z + galaxy.getFloat(r, Bcsv::hash("PosOffsetZ")));\n'
           b'            const f32 echelle = galaxy.getFloat(r, Bcsv::hash("ScaleMin"));\n'
           b'            if (echelle > 0.0f) obj->mScale.set(echelle, echelle, echelle);\n'
           b'            MR::invalidateClipping(obj);  // camera a 45000 : la visibilite par distance les cachait (f1)\n'
           b'            std::fprintf(stderr, "[v1-carte] mini %s point=%d pos %.0f,%.0f,%.0f echelle %.2f\\n", mini, int(point), obj->mPosition.x, obj->mPosition.y, obj->mPosition.z, echelle);\n'))
# Côté [左]/[右] : comme le DOL, d'après le x du point quitté et du point atteint (seuil 1000).
_W.append((b'    mCursor = best;\n    std::fprintf(stderr, "[v1-carte] curseur point=%d %s\\n", int(mCursor), galaxyAt(mCursor));\n',
           b'    {\n'
           b'        const f32 avant = mPointPos[mCursor].x, apres = mPointPos[best].x;\n'
           b'        if (std::fabs(avant - apres) > 1000.0f) mV1Gauche = apres <= avant;\n'
           b'    }\n'
           b'    mCursor = best;\n    std::fprintf(stderr, "[v1-carte] curseur point=%d %s\\n", int(mCursor), galaxyAt(mCursor));\n'))
# Caméras de zone de WorldMapCamera.arc, lues une fois.
_W.append((b'void WorldMapV1::v1Routes() {\n',
           b'namespace {\n'
           b'    struct V1CamZone { TVec3f axe, haut, point, decalage; f32 dist, fovy; bool lu; };\n'
           b'    const s32 cV1Zones = 16;\n'
           b'    V1CamZone sV1Zones[cV1Zones][2];\n'
           b'    bool sV1ZonesLues = false;\n'
           b'    void v1LireCamerasCarte() {\n'
           b'        if (sV1ZonesLues) return;\n'
           b'        sV1ZonesLues = true;\n'
           b'        const char* path = "/ObjectData/WorldMapCamera.arc";\n'
           b'        JKRMemArchive* archive = MR::receiveArchive(path);\n'
           b'        if (!archive) archive = MR::mountArchive(path, MR::getAproposHeapForSceneArchive(0.03f));\n'
           b'        if (archive && !MR::receiveArchive(path)) archive = nullptr;\n'
           b'        Bcsv cam;\n'
           b'        if (!archive || !cam.init(archive->getResource("ActorInfo/CameraParam.bcam"))) {\n'
           b'            std::fprintf(stderr, "[v1-carte] WorldMapCamera.arc illisible : cameras de zone absentes\\n");\n'
           b'            return;\n'
           b'        }\n'
           b'        static const char cEria[] = {\'\\x83\', \'G\', \'\\x83\', \'\\x8a\', \'\\x83\', \'A\', 0};  // "eria" en Shift-JIS\n'
           b'        static const char cDroite[] = {\'\\x89\', \'E\', 0}, cGauche[] = {\'\\x8d\', \'\\xb6\', 0};  // migi, hidari (droite, gauche)\n'
           b'        s32 n = 0;\n'
           b'        for (s32 z = 0; z < cV1Zones; ++z) for (s32 g = 0; g < 2; ++g) {\n'
           b'            char id[64];\n'
           b'            std::snprintf(id, sizeof(id), "e:%s(%02d)[%s]", cEria, int(z), g ? cGauche : cDroite);\n'
           b'            for (u32 r = 0; r < cam.mRows; ++r) {\n'
           b'                if (std::strcmp(cam.getString(r, Bcsv::hash("id")), id) != 0) continue;\n'
           b'                V1CamZone& c = sV1Zones[z][g];\n'
           b'                c.axe.set(cam.getFloat(r, Bcsv::hash("axis.X")), cam.getFloat(r, Bcsv::hash("axis.Y")), cam.getFloat(r, Bcsv::hash("axis.Z")));\n'
           b'                c.haut.set(cam.getFloat(r, Bcsv::hash("up.X")), cam.getFloat(r, Bcsv::hash("up.Y")), cam.getFloat(r, Bcsv::hash("up.Z")));\n'
           b'                c.point.set(cam.getFloat(r, Bcsv::hash("wpoint.X")), cam.getFloat(r, Bcsv::hash("wpoint.Y")), cam.getFloat(r, Bcsv::hash("wpoint.Z")));\n'
           b'                c.decalage.set(cam.getFloat(r, Bcsv::hash("woffset.X")), cam.getFloat(r, Bcsv::hash("woffset.Y")), cam.getFloat(r, Bcsv::hash("woffset.Z")));\n'
           b'                c.dist = cam.getFloat(r, Bcsv::hash("dist"));\n'
           b'                c.fovy = cam.getFloat(r, Bcsv::hash("fovy"));\n'
           b'                c.lu = true; ++n;\n'
           b'                break;\n'
           b'            }\n'
           b'        }\n'
           b'        std::fprintf(stderr, "[v1-carte] WorldMapCamera.arc : %d cameras de zone lues ; zone 00 [droite] dist %.0f champ %.0f decalage %.0f,%.0f,%.0f\\n",\n'
           b'                     int(n), sV1Zones[0][0].dist, sV1Zones[0][0].fovy, sV1Zones[0][0].decalage.x, sV1Zones[0][0].decalage.y, sV1Zones[0][0].decalage.z);\n'
           b'    }\n'
           b'}\n'
           b'// CameraSlide::calc (CAM_TYPE_2D_SLIDE, angleA 0) avec les parametres de la zone du point courant.\n'
           b'void WorldMapV1::v1CameraZone(TVec3f* pVise, TVec3f* pOeil, TVec3f* pHaut, f32* pFovy) const {\n'
           b'    s32 zone = mPointLayer[mCursor];\n'
           b'    if (zone < 0 || zone >= cV1Zones) zone = 0;\n'
           b'    const V1CamZone* c = &sV1Zones[zone][mV1Gauche ? 1 : 0];\n'
           b'    if (!c->lu) c = &sV1Zones[zone][mV1Gauche ? 0 : 1];\n'
           b'    if (!c->lu) c = &sV1Zones[0][0];\n'
           b'    V1CamZone defaut = {TVec3f(1.0f, 0.0f, 0.0f), TVec3f(0.0f, 0.9f, -0.7f), TVec3f(0.0f, 0.0f, 6000.0f), TVec3f(5000.0f, 0.0f, -9000.0f), 45000.0f, 26.0f, true};\n'
           b'    if (!c->lu) c = &defaut;  // archive illisible : valeurs de la zone 00 [droite], trace dans le journal\n'
           b'    TVec3f axe = c->axe; if (PSVECMag(&axe) <= 0.0f) axe.set(1.0f, 0.0f, 0.0f); PSVECNormalize(&axe, &axe);\n'
           b'    TVec3f haut = c->haut; PSVECNormalize(&haut, &haut);\n'
           b'    TVec3f avant; PSVECCrossProduct(&axe, &haut, &avant); PSVECNormalize(&avant, &avant);\n'
           b'    TVec3f hautVue; PSVECCrossProduct(&avant, &axe, &hautVue); PSVECNormalize(&hautVue, &hautVue);\n'
           b'    const f32 le = axe.x * (mV1Cible.x - c->point.x) + axe.y * (mV1Cible.y - c->point.y) + axe.z * (mV1Cible.z - c->point.z);\n'
           b'    pVise->set(c->point.x + axe.x * le + c->decalage.x, c->point.y + axe.y * le + c->decalage.y, c->point.z + axe.z * le + c->decalage.z);\n'
           b'    pOeil->set(pVise->x + avant.x * c->dist, pVise->y + avant.y * c->dist, pVise->z + avant.z * c->dist);\n'
           b'    *pHaut = hautVue;\n'
           b'    *pFovy = c->fovy;\n'
           b'}\n'
           b'void WorldMapV1::v1Routes() {\n'
           b'    v1LireCamerasCarte();\n'))
_W.append((b'    f32 dist = 15000.0f;\n'
           b'    if (const char* d = std::getenv("PETARI_V1_CARTE_DIST")) dist = f32(std::atof(d));\n'
           b'    const f32 angle = 0.47f;\n'
           b'    TVec3f oeil(mV1Cible.x, mV1Cible.y + dist * std::sin(angle), mV1Cible.z + dist * std::cos(angle));\n'
           b'    TVec3f haut(0.0f, 1.0f, 0.0f);\n'
           b'    MR::setProgrammableCameraParam(this, mV1Cible, oeil, haut);\n'
           b'    MR::setProgrammableCameraParamFovy(this, 45.0f);\n',
           b'    TVec3f vise, oeil, haut; f32 fovy = 26.0f;\n'
           b'    v1CameraZone(&vise, &oeil, &haut, &fovy);\n'
           b'    if (!mV1CamPret) { mV1CamPret = true; mV1Vise = vise; mV1Oeil = oeil; }\n'
           b'    // Passage d\'une camera de zone a l\'autre : lissage (le jeu interpole sur camint = 120 images).\n'
           b'    mV1Vise.x += (vise.x - mV1Vise.x) * 0.08f; mV1Vise.y += (vise.y - mV1Vise.y) * 0.08f; mV1Vise.z += (vise.z - mV1Vise.z) * 0.08f;\n'
           b'    mV1Oeil.x += (oeil.x - mV1Oeil.x) * 0.08f; mV1Oeil.y += (oeil.y - mV1Oeil.y) * 0.08f; mV1Oeil.z += (oeil.z - mV1Oeil.z) * 0.08f;\n'
           b'    oeil = mV1Oeil;\n'
           b'    MR::setProgrammableCameraParam(this, mV1Vise, mV1Oeil, haut);\n'
           b'    MR::setProgrammableCameraParamFovy(this, fovy);\n'
           b'    if (mFrame % 120 == 1) std::fprintf(stderr, "[v1-carte] camera de zone %d %s : vise %.0f,%.0f,%.0f champ %.0f\\n",\n'
           b'        int(mPointLayer[mCursor]), mV1Gauche ? "gauche" : "droite", mV1Vise.x, mV1Vise.y, mV1Vise.z, fovy);\n'))

# Routes : départ au point A, longueur selon x du modèle (1000).
_R = PATCHES["MiniRouteLineV1"]["edits"]
_R.append((b'        mPosition.set((rA.x + rB.x) * 0.5f, (rA.y + rB.y) * 0.5f, (rA.z + rB.z) * 0.5f);\n'
           b'        mRotation.set(0.0f, std::atan2(dx, dz) * 57.29578f, 0.0f);\n',
           b'        // MiniRouteLine.bdl : x de 0 a 1000 (DOL 0x804EB500 : visibilite centree a position + direction x echelle.x x 500).\n'
           b'        mPosition.set(rA);\n'
           b'        mRotation.set(0.0f, std::atan2(-dz, dx) * 57.29578f, 0.0f);\n'))
_R.append((b'        mScale.set(1.0f, 1.0f, std::sqrt(dx * dx + dz * dz) / unite);\n',
           b'        (void)unite;  // ancienne longueur deduite des captures, remplacee par celle du modele\n'
           b'        mScale.set(std::sqrt(dx * dx + dz * dz) / 1000.0f, 1.0f, 1.0f);\n'))

# Plot sous le vaisseau : e23 (Dolphin) montre le vaisseau posé sur un MiniRoutePoint, comme les autres points.
_W.append((b'        if (p == cShipPoint) continue;\n', b''))

# Lubba (MiniMeister) : position du DOL 0x804E3D90, écrite d'après son comportement. Deux positions mélangées par un facteur
# 0..1 (1 pendant la conversation, WorldMapTalkStart sur 30 images, DOL 0x804E4000) :
#  - loin : vaisseau + (0, 2000, -500) (DOL 0x8072B918, constantes r2+0x2E24/0x2E28), à sa vraie distance de la caméra ;
#  - près : le point écran décalé de 140, à la profondeur 875 x tan(22,5°) / tan(champ/2) (r2+0x2E0C, 0x2E18, 0x2E14/0x2E08).
#  r = dist(près) / dist(loin) ; b = r + facteur x (1 - r) ; direction = mélange des deux directions (poids b et 1 - b) ;
#  distance = dist(près) / b. Facteur 0 : Lubba reste sur la carte au-dessus du vaisseau ; facteur 1 : devant la caméra.
#  Le port gardait toujours la position « près » à 875 (calée pour un champ de 45) : Lubba géant au premier plan (c193).
_R.append((b'    void suivre(const TVec3f& rVaisseau) {\n', b'    void suivreAncien(const TVec3f& rVaisseau) {\n'))
_R.append((b'// Cr\xc3\xa9ation \xc3\xa0 l\'init de la sc\xc3\xa8ne',
           b'#include "Game/Util/MathUtil.hpp"\n#include "Game/Util/JointUtil.hpp"\n'
           b'static void v1LubbaPlacer(LiveActor* lubba, const TVec3f& rVaisseau, f32 fovy, f32 facteur) {\n'
           b'    const TVec3f cam = MR::getCamPos();\n'
           b'    const TVec3f droite = MR::getCamXdir();\n'
           b'    const TVec3f loin(rVaisseau.x, rVaisseau.y + 2000.0f, rVaisseau.z - 500.0f);\n'
           b'    TVec3f dirLoin(loin.x - cam.x, loin.y - cam.y, loin.z - cam.z);\n'
           b'    const f32 dLoin = PSVECMag(&dirLoin); if (dLoin <= 0.0f) return; PSVECNormalize(&dirLoin, &dirLoin);\n'
           b'    const f32 dPres = 875.0f * std::tan(0.39269909f) / std::tan(0.5f * fovy * 0.017453292f);\n'
           b'    // point pres : direction de visee decalee vers la droite de 140 / 875 (focale de reference), a la profondeur dPres\n'
           b'    TVec3f dirPres(dirLoin.x + droite.x * (140.0f / 875.0f), dirLoin.y + droite.y * (140.0f / 875.0f), dirLoin.z + droite.z * (140.0f / 875.0f));\n'
           b'    PSVECNormalize(&dirPres, &dirPres);\n'
           b'    const f32 r = dPres / dLoin;\n'
           b'    const f32 b = r + facteur * (1.0f - r);\n'
           b'    TVec3f dir(dirPres.x * b + dirLoin.x * (1.0f - b), dirPres.y * b + dirLoin.y * (1.0f - b), dirPres.z * b + dirLoin.z * (1.0f - b));\n'
           b'    PSVECNormalize(&dir, &dir);\n'
           b'    const f32 d = dPres / b;\n'
           b'    lubba->mPosition.set(cam.x + dir.x * d, cam.y + dir.y * d, cam.z + dir.z * d);\n'
           b'    lubba->mRotation.set(0.0f, std::atan2(cam.x - lubba->mPosition.x, cam.z - lubba->mPosition.z) * 57.29578f, 0.0f);\n'
           b'}\n'
           b'// Cr\xc3\xa9ation \xc3\xa0 l\'init de la sc\xc3\xa8ne'))
_R.append((b'void v1LubbaCarte(const TVec3f& rVaisseau) { if (sV1Lubba) sV1Lubba->suivre(rVaisseau); }',
           b'void v1LubbaCarte(const TVec3f& rVaisseau) { if (sV1Lubba) v1LubbaPlacer(sV1Lubba, rVaisseau, 26.0f, 0.0f); }'))

# Première ouverture (10 novembre, Dolphin claude-carte-v1/ref/carte-monde1-dolphin-intro.png et e22) : le jeu montre d'abord la
# caméra « e:ワールドニュースカメラ(ワールド1初プレイ) » (DOL : chaîne 0x80703680, état « State[ワールドニュース] » 0x807038D8) :
# CAM_TYPE_2D_SLIDE, mêmes axe, haut, point, distance 45000 et champ 26 que la zone 00, décalage x 2750 au lieu de 5000.
# Lubba y parle devant la caméra, à droite du vaisseau (facteur 1). Le dialogue n'est pas porté : ici l'état dure jusqu'au premier
# pas du curseur, puis caméra de zone et Lubba qui regagne sa place en 30 images (DOL 0x804E4000 : 30 images).
# Première ouverture = première de la partie lancée (le drapeau de sauvegarde du jeu n'est pas lu).
_W.append((b'    bool mV1CamPret = false;\n',
           b'    bool mV1CamPret = false;\n    bool mV1Nouvelles = false;\n    f32 mV1LubbaFacteur = 0.0f;\n'))
_W.append((b'    bool sV1ZonesLues = false;\n',
           b'    bool sV1ZonesLues = false;\n    V1CamZone sV1Nouvelles;\n    bool sV1PremiereOuverture = true;\n'))
_W.append((b'        std::fprintf(stderr, "[v1-carte] WorldMapCamera.arc : %d cameras de zone lues',
           b'        static const char cNouvelles[] = "e:\\203\\217\\201\\133\\203\\213\\203\\150\\203\\152\\203\\205\\201\\133\\203\\130\\203\\112\\203\\201\\203\\211\\050\\203\\217\\201\\133\\203\\213\\203\\150\\061\\217\\211\\203\\166\\203\\214\\203\\103\\051";  // id de la camera de premiere ouverture, en Shift-JIS\n'
           b'        for (u32 r = 0; r < cam.mRows; ++r) {\n'
           b'            if (std::strcmp(cam.getString(r, Bcsv::hash("id")), cNouvelles) != 0) continue;\n'
           b'            V1CamZone& c = sV1Nouvelles;\n'
           b'            c.axe.set(cam.getFloat(r, Bcsv::hash("axis.X")), cam.getFloat(r, Bcsv::hash("axis.Y")), cam.getFloat(r, Bcsv::hash("axis.Z")));\n'
           b'            c.haut.set(cam.getFloat(r, Bcsv::hash("up.X")), cam.getFloat(r, Bcsv::hash("up.Y")), cam.getFloat(r, Bcsv::hash("up.Z")));\n'
           b'            c.point.set(cam.getFloat(r, Bcsv::hash("wpoint.X")), cam.getFloat(r, Bcsv::hash("wpoint.Y")), cam.getFloat(r, Bcsv::hash("wpoint.Z")));\n'
           b'            c.decalage.set(cam.getFloat(r, Bcsv::hash("woffset.X")), cam.getFloat(r, Bcsv::hash("woffset.Y")), cam.getFloat(r, Bcsv::hash("woffset.Z")));\n'
           b'            c.dist = cam.getFloat(r, Bcsv::hash("dist")); c.fovy = cam.getFloat(r, Bcsv::hash("fovy")); c.lu = true;\n'
           b'            std::fprintf(stderr, "[v1-carte] camera de premiere ouverture lue : dist %.0f champ %.0f decalage %.0f,%.0f,%.0f\\n", c.dist, c.fovy, c.decalage.x, c.decalage.y, c.decalage.z);\n'
           b'        }\n'
           b'        std::fprintf(stderr, "[v1-carte] WorldMapCamera.arc : %d cameras de zone lues'))
_W.append((b'    if (!c->lu) c = &defaut;',
           b'    if (mV1Nouvelles && sV1Nouvelles.lu) c = &sV1Nouvelles;\n    if (!c->lu) c = &defaut;'))
_W.append((b'        mV1Camera = true; mV1Cible = point;\n',
           b'        mV1Camera = true; mV1Cible = point;\n'
           b'        mV1Nouvelles = sV1PremiereOuverture && sV1Nouvelles.lu; sV1PremiereOuverture = false;\n'
           b'        mV1LubbaFacteur = mV1Nouvelles ? 1.0f : 0.0f;\n'
           b'        std::fprintf(stderr, "[v1-carte] ouverture : %s\\n", mV1Nouvelles ? "premiere, camera de premiere ouverture et Lubba devant" : "camera de zone, Lubba a sa place");\n'))
_W.append((b'        if (std::fabs(avant - apres) > 1000.0f) mV1Gauche = apres <= avant;\n',
           b'        if (std::fabs(avant - apres) > 1000.0f) mV1Gauche = apres <= avant;\n'
           b'        if (mV1Nouvelles) std::fprintf(stderr, "[v1-carte] fin de la camera de premiere ouverture\\n");\n'
           b'        mV1Nouvelles = false;\n'))
_W.append((b'void v1LubbaCarte(const TVec3f&);\n', b'void v1LubbaCarte(const TVec3f&, f32, f32);\n'))
_W.append((b'v1LubbaCarte(mV1Cible); }',
           b'{ TVec3f v, o, h; f32 champ = 26.0f; v1CameraZone(&v, &o, &h, &champ);\n'
           b'      mV1LubbaFacteur = mV1Nouvelles ? 1.0f : (mV1LubbaFacteur > 1.0f / 30.0f ? mV1LubbaFacteur - 1.0f / 30.0f : 0.0f);\n'
           b'      v1LubbaCarte(mV1Cible, champ, mV1LubbaFacteur); } }'))
_R.append((b'void v1LubbaCarte(const TVec3f& rVaisseau) { if (sV1Lubba) v1LubbaPlacer(sV1Lubba, rVaisseau, 26.0f, 0.0f); }',
           b'void v1LubbaCarte(const TVec3f& rVaisseau, f32 fovy, f32 facteur) { if (sV1Lubba) v1LubbaPlacer(sV1Lubba, rVaisseau, fovy, facteur); }'))

# Lubba, suite (DOL 0x804E3C80 ; valeurs initiales lues dans __sinit 0x804E43D4 : écran (140, 0), décalage (0, 2000, -500)) :
# c'est l'os « Center » (et non l'origine All_Root) qui est posé sur le point calculé, et Lubba est tourné vers la caméra.
# Meister.bdl : Center environ 117 au-dessus de l'origine. Sans cela Lubba était trop haut d'environ 75 px (preuve f4 contre Dolphin).
_R.append((b'    lubba->mPosition.set(cam.x + dir.x * d, cam.y + dir.y * d, cam.z + dir.z * d);\n'
           b'    lubba->mRotation.set(0.0f, std::atan2(cam.x - lubba->mPosition.x, cam.z - lubba->mPosition.z) * 57.29578f, 0.0f);\n',
           b'    TVec3f point(cam.x + dir.x * d, cam.y + dir.y * d, cam.z + dir.z * d);\n'
           b'    MtxPtr centre = MR::getJointMtx(lubba, "Center"); MtxPtr racine = MR::getJointMtx(lubba, "All_Root");\n'
           b'    if (centre && racine) { point.x -= centre[0][3] - racine[0][3]; point.y -= centre[1][3] - racine[1][3]; point.z -= centre[2][3] - racine[2][3]; }\n'
           b'    lubba->mPosition.set(point);\n'
           b'    const f32 vx = cam.x - point.x, vy = cam.y - point.y, vz = cam.z - point.z;\n'
           b'    lubba->mRotation.set(-std::atan2(vy, std::sqrt(vx * vx + vz * vz)) * 57.29578f, std::atan2(vx, vz) * 57.29578f, 0.0f);\n'))
