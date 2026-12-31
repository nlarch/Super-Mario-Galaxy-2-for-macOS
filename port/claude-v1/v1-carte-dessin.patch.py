# V1 : la carte du monde 1 dessinée (WorldMap01Galaxy). Sous PETARI_V1 seulement. À charger après claude-carte/carte.patch.py.
# Constaté (sonde carte-a, v9y) : la carte est créée mais l'écran reste noir ; la caméra suit le Mario joueur, placé par la scène
# (StartInfo « Mario » en 0,0,0) et qui tombe faute de sol. Lu dans le DOL : GameScene::init coupe l'ATH sur une carte
# (MR::deactivateDefaultGameLayout, 0x80059AD0, appelé quand MR::isStageWorldMap). Lu dans les données : la scène n'a pas de
# caméra de carte ; sa caméra de départ o:スタートカメラ est XZ_PARA, distance 5000, angle 0.47, champ 45.
# Ce patch : le Mario joueur est caché, sans commande, tenu au point du curseur (il ne tombe plus) ; une caméra programmable
# suit le curseur avec la distance, l'angle et le champ de o:スタートカメラ ; côté de vue (+z) choisi d'après e22 (Dolphin).
# Non lu : la caméra exacte de G2 sur la carte (le contrôleur 0x33 dessine ses icônes avec sa propre vue fixe, 0x804E7E50).
# Distance 15000 calée sur e22 (3 à 4 points visibles, environ 20000 de large) : les 5000 de o:スタートカメラ ne montrent qu'un point.
# Test seulement : PETARI_V1_CARTE_DIST force la distance.
_W = PATCHES["WorldMapV1"]["edits"]
_W.append((b'#include "Game/LiveActor/ModelObj.hpp"\n',
           b'#include "Game/LiveActor/ModelObj.hpp"\n#include "Game/Util/ActorCameraUtil.hpp"\n#include "Game/Util/CameraUtil.hpp"\n'
           b'#include "Game/Util/PlayerUtil.hpp"\n#include <cmath>\n'))
_W.append((b'    bool mDecided = false;\n',
           b'    bool mDecided = false;\n    bool mV1Camera = false;\n    TVec3f mV1Cible;\n    void v1Camera();\n'))
_W.append((b'    MR::connectToSceneMapObj(this);\n',
           b'    MR::connectToSceneMapObj(this);\n    MR::initActorCameraProgrammable(this);\n'))
_W.append((b'void WorldMapV1::control() {\n',
           b'void WorldMapV1::v1Camera() {\n'
           b'    const TVec3f& point = mPointPos[mCursor];\n'
           b'    if (!mV1Camera) {\n'
           b'        mV1Camera = true; mV1Cible = point;\n'
           b'        MR::hidePlayer(); MR::offPlayerControl(); MR::deactivateDefaultGameLayout();\n'
           b'        MR::startActorCameraProgrammable(this, -1);\n'
           b'        std::fprintf(stderr, "[v1-carte] camera de carte : Mario cache, ATH coupe, camera programmable\\n");\n'
           b'    }\n'
           b'    MR::setPlayerPos(point);\n'
           b'    mV1Cible.x += (point.x - mV1Cible.x) * 0.1f; mV1Cible.y += (point.y - mV1Cible.y) * 0.1f; mV1Cible.z += (point.z - mV1Cible.z) * 0.1f;\n'
           b'    f32 dist = 15000.0f;\n'
           b'    if (const char* d = std::getenv("PETARI_V1_CARTE_DIST")) dist = f32(std::atof(d));\n'
           b'    const f32 angle = 0.47f;\n'
           b'    TVec3f oeil(mV1Cible.x, mV1Cible.y + dist * std::sin(angle), mV1Cible.z + dist * std::cos(angle));\n'
           b'    TVec3f haut(0.0f, 1.0f, 0.0f);\n'
           b'    MR::setProgrammableCameraParam(this, mV1Cible, oeil, haut);\n'
           b'    MR::setProgrammableCameraParamFovy(this, 45.0f);\n'
           b'    if (mFrame % 120 == 1) { const TVec3f cp = MR::getCamPos(); const TVec3f cz = MR::getCamZdir();\n'
           b'        std::fprintf(stderr, "[v1-carte] camera cible %.0f,%.0f,%.0f oeil %.0f,%.0f,%.0f curseur %d ; reelle %.0f,%.0f,%.0f dir %.2f,%.2f,%.2f\\n",\n'
           b'        mV1Cible.x, mV1Cible.y, mV1Cible.z, oeil.x, oeil.y, oeil.z, int(mCursor), cp.x, cp.y, cp.z, cz.x, cz.y, cz.z); }\n'
           b'}\n'
           b'void WorldMapV1::control() {\n'
           b'    v1Camera();\n'))

# Lot 2 : routes, points et vaisseau, d'après le DOL (lecture du comportement, pas de recopie) :
# - lignes (fn_804EB500) : MiniRouteLine + ombre, avec matrice de projection ; classe à part (MiniRouteLineV1.src.cpp).
# - points (fn_804E5410) : MiniRoutePoint et MiniRoutePointShadow, visibilité toujours active (invalidateClipping).
# - vaisseau : MiniPlayerRocket (0x804E45B0 : modèle, action « Wait »), l'icône qui va de point en point ; ici posé sur la cible
#   lissée de la caméra, donc sur le curseur. MiniWorld%02d (MiniStarWorldPoint) n'est pas un point de cette carte (PointParts).
# Non porté : la copie animée « Progress » des routes, les animations de déplacement du vaisseau (Move, TurnEnd).
PATCHES["MiniRouteLineV1"] = {"source": BASE / "claude-v1/MiniRouteLineV1.src.cpp", "object": "", "add": True,
                              "recipe": "compile-lms.json", "edits": []}
_W.append((b'#include <cmath>\n', b'#include <cmath>\nvoid v1CreerRoute(const TVec3f&, const TVec3f&, bool);\n'))
_W.append((b'    bool mV1Camera = false;\n',
           b'    bool mV1Camera = false;\n    ModelObj* mV1Vaisseau = nullptr;\n    void v1Routes();\n'))
_W.append((b'    makeActorAppeared();\n    std::fprintf(stderr, "[v1-carte] carte prete',
           b'    v1Routes();\n    makeActorAppeared();\n    std::fprintf(stderr, "[v1-carte] carte prete'))
_W.append((b'void WorldMapV1::v1Camera() {\n',
           b'void WorldMapV1::v1Routes() {\n'
           b'    s32 points = 0;\n'
           b'    for (s32 l = 0; l < mLinkNum; ++l) v1CreerRoute(mPointPos[mLinkA[l]], mPointPos[mLinkB[l]], isOpenLink(l));\n'
           b'    for (s32 p = 0; p < mPointNum; ++p) {\n'
           b'        if (p == cShipPoint) continue;\n'
           b'        for (const char* nom : {"MiniRoutePoint", "MiniRoutePointShadow"}) {\n'
           b'            ModelObj* o = MR::createModelObjMapObj(nom, nom, nullptr);\n'
           b'            o->mPosition.set(mPointPos[p]); o->makeActorAppeared(); MR::invalidateClipping(o);\n'
           b'            MR::startBvaIfExist(o, "Open"); MR::startBrkIfExist(o, "Normal");\n'
           b'        }\n'
           b'        ++points;\n'
           b'    }\n'
           b'    mV1Vaisseau = MR::createModelObjMapObj("MiniPlayerRocket", "MiniPlayerRocket", nullptr);\n'
           b'    mV1Vaisseau->mPosition.set(mPointPos[cShipPoint]); mV1Vaisseau->makeActorAppeared(); MR::invalidateClipping(mV1Vaisseau);\n'
           b'    MR::startBckIfExist(mV1Vaisseau, "Wait");\n'
           b'    v1LubbaCreer();\n'
           b'    std::fprintf(stderr, "[v1-carte] routes : %d lignes, %d points, vaisseau MiniPlayerRocket\\n", int(mLinkNum), int(points));\n'
           b'}\n'
           b'void WorldMapV1::v1Camera() {\n'
           b'    if (mV1Vaisseau && mV1Camera) mV1Vaisseau->mPosition.set(mV1Cible);\n'))

# Lot 3 : Lubba (MiniMeister) près du vaisseau, voir MiniRouteLineV1.src.cpp. Archives Meister et MeisterAnim chargées avec la carte.
_W.append((b'void v1CreerRoute(const TVec3f&, const TVec3f&, bool);\n',
           b'void v1CreerRoute(const TVec3f&, const TVec3f&, bool);\nvoid v1LubbaCarte(const TVec3f&);\nvoid v1LubbaCreer();\n'))
_W.append((b'    if (mV1Vaisseau && mV1Camera) mV1Vaisseau->mPosition.set(mV1Cible);\n',
           b'    if (mV1Vaisseau && mV1Camera) { mV1Vaisseau->mPosition.set(mV1Cible); v1LubbaCarte(mV1Cible); }\n'))
_ANCLUB = b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "Meister")) pCollector->addArchive("MeisterAnim");\n'
PATCHES["NameObjFactory"]["edits"].append((_ANCLUB, _ANCLUB +
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "WorldMap01Model")) { pCollector->addArchive("Meister"); pCollector->addArchive("MeisterAnim"); }\n'))
