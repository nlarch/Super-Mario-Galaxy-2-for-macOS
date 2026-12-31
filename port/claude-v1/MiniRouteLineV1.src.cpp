// Route de la carte du monde (MiniRouteLine et son ombre), sous PETARI_V1. Écrit d'après le comportement lu dans le DOL G2
// (fn_804EB500, pas de recopie) : modèle de la route avec réglage de matrice de projection (initDLMakerProjmapEffectMtxSetter,
// tampon différé, mise à jour sur la matrice de base), visibilité toujours active (invalidateClipping), ombre qui reprend la
// position, la rotation et l'échelle de la route (copyTransRotateScale), état « Close » ou « Open », couleur « Normal ».
// Déduit des captures (sondes carte-f, g, h, v9z) : le modèle est centré sur son origine et long de 200 selon z ; la route est posée
// à mi-chemin et étirée à sa longueur. Ma lecture du DOL (départ au point A, longueur 1000) ne correspondait pas à l'image.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/MaterialCtrl.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"

class V1MiniRouteLine : public LiveActor {
public:
    V1MiniRouteLine(const char* pModel) : LiveActor(pModel), mModel(pModel) {}
    void initRoute(const TVec3f& rA, const TVec3f& rB, bool open) {
        const f32 dx = rB.x - rA.x, dz = rB.z - rA.z;
        mPosition.set((rA.x + rB.x) * 0.5f, (rA.y + rB.y) * 0.5f, (rA.z + rB.z) * 0.5f);
        mRotation.set(0.0f, std::atan2(dx, dz) * 57.29578f, 0.0f);
        f32 unite = 200.0f;  // longueur du modèle, déduite des captures carte-f/g/h ; PETARI_V1_ROUTE_LONG l'essaie (test)
        if (const char* u = std::getenv("PETARI_V1_ROUTE_LONG")) unite = f32(std::atof(u));
        mScale.set(1.0f, 1.0f, std::sqrt(dx * dx + dz * dz) / unite);
        initModelManagerWithAnm(mModel, nullptr, true);  // true : crée le DisplayListMaker, requis par le réglage de projection (plantage sinon, v9z)
        mProjmap = MR::initDLMakerProjmapEffectMtxSetter(this);
        MR::newDifferedDLBuffer(this);
        MR::connectToSceneMapObj(this);
        MR::invalidateClipping(this);
        makeActorAppeared();
        calcAndSetBaseMtx();
        mProjmap->updateMtxUseBaseMtx();
        MR::startBvaIfExist(this, open ? "Open" : "Close");
        MR::startBrkIfExist(this, "Normal");
    }
    const char* mModel;
    ProjmapEffectMtxSetter* mProjmap = nullptr;
};

void v1CreerRoute(const TVec3f& rA, const TVec3f& rB, bool open) {
    for (const char* nom : {"MiniRouteLine", "MiniRouteLineShadow"}) {
        V1MiniRouteLine* route = new V1MiniRouteLine(nom);
        route->initRoute(rA, rB, open);
    }
}

// Icône de Lubba sur la carte (MiniMeister du DOL G2, 0x804E3880-0x804E43F4), écrite d'après son comportement :
// modèle Meister avec les animations MeisterAnim, placé chaque image près du vaisseau du curseur : point visé = vaisseau +
// (0, 2000, -500), puis décalé vers la droite de l'écran de 140 unités à une focale de 875 (soit 0.16 x distance à la caméra),
// tourné vers la caméra. Constantes lues dans le DOL : r2+0x2E20 (140), +0x2E24 (2000), +0x2E28 (-500), +0x2E0C (875).
// Non porté : le passage entre deux positions (facteur 0/1 selon l'état) et la lumière « HeadLight ».
#include "Game/Util/CameraUtil.hpp"
class V1MiniMeister : public LiveActor {
public:
    V1MiniMeister() : LiveActor("MiniMeister") {}
    void initCarte() {
        initModelManagerWithAnm("Meister", "MeisterAnim", false);
        MR::connectToSceneMapObj(this);
        MR::invalidateClipping(this);
        makeActorAppeared();
        MR::startBckIfExist(this, "Wait");
        std::fprintf(stderr, "[v1-carte] Lubba (MiniMeister) cree\n");
    }
    void suivre(const TVec3f& rVaisseau) {
        TVec3f vise(rVaisseau.x, rVaisseau.y + 2000.0f, rVaisseau.z - 500.0f);
        const TVec3f cam = MR::getCamPos();
        const TVec3f droite = MR::getCamXdir();
        const f32 ex = vise.x - cam.x, ey = vise.y - cam.y, ez = vise.z - cam.z;
        const f32 dist = std::sqrt(ex * ex + ey * ey + ez * ez);
        const f32 k = dist * 140.0f / 875.0f;
        // Le DOL place Lubba sur la ligne de visée de ce point, à une profondeur fixe devant la caméra : 875 x tan(22.5°) / tan(champ / 2),
        // soit 875 au champ de 45 (vu sur capture v9z : posé sur la carte, il n'était qu'un point de quelques pixels).
        const TVec3f p(vise.x + droite.x * k - cam.x, vise.y + droite.y * k - cam.y, vise.z + droite.z * k - cam.z);
        const f32 n = std::sqrt(p.x * p.x + p.y * p.y + p.z * p.z);
        const f32 profondeur = 875.0f;
        mPosition.set(cam.x + p.x / n * profondeur, cam.y + p.y / n * profondeur, cam.z + p.z / n * profondeur);
        mRotation.set(0.0f, std::atan2(cam.x - mPosition.x, cam.z - mPosition.z) * 57.29578f, 0.0f);
    }
};

// Création à l'init de la scène (v1LubbaCreer, depuis WorldMapV1::v1Routes) : charger un modèle pendant la boucle de jeu
// bloque le jeu (gel constaté, v9z lot 3). Ensuite, déplacement seulement (v1LubbaCarte).
static V1MiniMeister* sV1Lubba = nullptr;
void v1LubbaCreer() { sV1Lubba = new V1MiniMeister(); sV1Lubba->initCarte(); }
void v1LubbaCarte(const TVec3f& rVaisseau) { if (sV1Lubba) sV1Lubba->suivre(rVaisseau); }
