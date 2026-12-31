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
        // MiniRouteLine.bdl : x de 0 a 1000 (DOL 0x804EB500 : visibilite centree a position + direction x echelle.x x 500).
        mPosition.set(rA);
        mRotation.set(0.0f, std::atan2(-dz, dx) * 57.29578f, 0.0f);
        f32 unite = 200.0f;  // longueur du modèle, déduite des captures carte-f/g/h ; PETARI_V1_ROUTE_LONG l'essaie (test)
        if (const char* u = std::getenv("PETARI_V1_ROUTE_LONG")) unite = f32(std::atof(u));
        (void)unite;  // ancienne longueur deduite des captures, remplacee par celle du modele
        mScale.set(std::sqrt(dx * dx + dz * dz) / 1000.0f, 1.0f, 1.0f);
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
    void suivreAncien(const TVec3f& rVaisseau) {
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

#include "Game/Util/MathUtil.hpp"
#include "Game/Util/JointUtil.hpp"
static void v1LubbaPlacer(LiveActor* lubba, const TVec3f& rVaisseau, f32 fovy, f32 facteur) {
    const TVec3f cam = MR::getCamPos();
    const TVec3f droite = MR::getCamXdir();
    const TVec3f loin(rVaisseau.x, rVaisseau.y + 2000.0f, rVaisseau.z - 500.0f);
    TVec3f dirLoin(loin.x - cam.x, loin.y - cam.y, loin.z - cam.z);
    const f32 dLoin = PSVECMag(&dirLoin); if (dLoin <= 0.0f) return; PSVECNormalize(&dirLoin, &dirLoin);
    const f32 dPres = 875.0f * std::tan(0.39269909f) / std::tan(0.5f * fovy * 0.017453292f);
    // point pres : direction de visee decalee vers la droite de 140 / 875 (focale de reference), a la profondeur dPres
    TVec3f dirPres(dirLoin.x + droite.x * (140.0f / 875.0f), dirLoin.y + droite.y * (140.0f / 875.0f), dirLoin.z + droite.z * (140.0f / 875.0f));
    PSVECNormalize(&dirPres, &dirPres);
    const f32 r = dPres / dLoin;
    const f32 b = r + facteur * (1.0f - r);
    TVec3f dir(dirPres.x * b + dirLoin.x * (1.0f - b), dirPres.y * b + dirLoin.y * (1.0f - b), dirPres.z * b + dirLoin.z * (1.0f - b));
    PSVECNormalize(&dir, &dir);
    const f32 d = dPres / b;
    TVec3f point(cam.x + dir.x * d, cam.y + dir.y * d, cam.z + dir.z * d);
    MtxPtr centre = MR::getJointMtx(lubba, "Center"); MtxPtr racine = MR::getJointMtx(lubba, "All_Root");
    if (centre && racine) { point.x -= centre[0][3] - racine[0][3]; point.y -= centre[1][3] - racine[1][3]; point.z -= centre[2][3] - racine[2][3]; }
    lubba->mPosition.set(point);
    const f32 vx = cam.x - point.x, vy = cam.y - point.y, vz = cam.z - point.z;
    lubba->mRotation.set(-std::atan2(vy, std::sqrt(vx * vx + vz * vz)) * 57.29578f, std::atan2(vx, vz) * 57.29578f, 0.0f);
}
// Création à l'init de la scène (v1LubbaCreer, depuis WorldMapV1::v1Routes) : charger un modèle pendant la boucle de jeu
// bloque le jeu (gel constaté, v9z lot 3). Ensuite, déplacement seulement (v1LubbaCarte).
static V1MiniMeister* sV1Lubba = nullptr;
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/Util/TalkUtil.hpp"
static JMapInfoIter sV1CarteIter;
static TalkMessageCtrl* sV1LubbaPages[2] = {nullptr, nullptr};
void v1CarteIter(const JMapInfoIter& r) { sV1CarteIter = r; }
void v1LubbaCreer() {
    sV1Lubba = new V1MiniMeister(); sV1Lubba->initCarte();
    // Dialogue cree pendant le placement de la carte (iter et zone de la carte), comme les PNJ du vaisseau (initTalkCtrlDirect) ;
    // cree hors placement avec un iter vide, il plantait (essais t1, t2 : createFlowNodeDirect, SIGSEGV).
    static const char* const cPages[2] = {"WorldMapNewsStartWorld01_Flow000", "WorldMapNewsStartWorld01_Flow001"};
    for (s32 i = 0; i < 2; ++i) sV1LubbaPages[i] = MR::createTalkCtrlDirect(sV1Lubba, sV1CarteIter, cPages[i], TVec3f(0.0f, 150.0f, 0.0f), nullptr);
    std::fprintf(stderr, "[v1-carte] dialogue de Lubba prepare : %s, %s\n", cPages[0], cPages[1]);
}
void v1LubbaCarte(const TVec3f& rVaisseau, f32 fovy, f32 facteur) {
    if (!sV1Lubba) return;
    if (facteur <= 0.0f) {
        if (!MR::isHiddenModel(sV1Lubba)) { MR::hideModel(sV1Lubba); std::fprintf(stderr, "[v1-carte] Lubba cache hors de sa conversation\n"); }
        return;
    }
    if (MR::isHiddenModel(sV1Lubba)) MR::showModel(sV1Lubba);
    v1LubbaPlacer(sV1Lubba, rVaisseau, fovy, facteur);
}
// Dialogue de premiere ouverture (carte-entrees) : les deux pages du flux WorldMapNewsStartWorld01, l'une apres l'autre.
// Le dialogue force est redemande a chaque image tant qu'il dure (TalkDirector::start) ; fin : isTalkEnd ou refus apres depart.
bool v1LubbaParler() {
    static s32 sPage = 0, sAttente = 0; static bool sParti = false, sAnnonce = false;
    if (!sV1Lubba || sPage >= 2) return true;
    TalkMessageCtrl* ctrl = sV1LubbaPages[sPage];
    if (!ctrl) { std::fprintf(stderr, "[v1-carte] Lubba : page %d absente\n", int(sPage + 1)); sPage = 2; return true; }
    if (!sAnnonce) { sAnnonce = true; sAttente = 0; sParti = false; std::fprintf(stderr, "[v1-carte] Lubba parle : page %d\n", int(sPage + 1)); }
    const bool parle = MR::tryTalkForceWithoutDemo(ctrl);
    if (parle && !sParti) { sParti = true; std::fprintf(stderr, "[v1-carte] Lubba : page %d ouverte\n", int(sPage + 1)); }
    if (sParti && (MR::isTalkEnd(ctrl) || !parle)) {
        std::fprintf(stderr, "[v1-carte] Lubba : page %d fermee (%s)\n", int(sPage + 1), parle ? "fin" : "dialogue rendu");
        ++sPage; sAnnonce = false;
        return sPage >= 2;
    }
    if (!sParti && ++sAttente > 240) {
        std::fprintf(stderr, "[v1-carte] Lubba : page %d non lancee apres 240 images, carte rendue au joueur\n", int(sPage + 1));
        sPage = 2;
        return true;
    }
    return false;
}
