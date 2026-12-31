// Carte du monde 1 (WorldMap01Galaxy) pour la V1, écrite d'après les données de WorldMap01.arc et Dolphin (e22-e24).
// Le curseur part du vaisseau (point 0), suit les liens PointLink au stick, A choisit. Une galaxie n'est ouverte que si
// galaxies-v1.txt la liste : sinon elle est fermée, et la route vers elle aussi. A sur le vaisseau : « To Starship Mario ».
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <crt_externs.h>
#include <revolution/os.h>
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/FileUtil.hpp"
#include "Game/Util/GamePadUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/ScreenUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/LiveActor/ModelObj.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include <cmath>
void v1CreerRoute(const TVec3f&, const TVec3f&, bool);
void v1LubbaCarte(const TVec3f&, f32, f32);
void v1LubbaCreer();
bool v1LubbaParler();
void v1CarteIter(const JMapInfoIter&);
extern unsigned gV1AppuiCarteA;
#include <JSystem/JKernel/JKRMemArchive.hpp>

namespace NativeMarioFixture { void v1AllerAuNiveau(bool selection); void v1RetourAuVaisseau(); }

namespace {
    // Lecture directe d'un BCSV (gros-boutiste) : colonnes par hachage, comme JMapInfo.
    struct Bcsv {
        const u8* mData = nullptr;
        u32 mRows = 0, mCols = 0, mDataOffset = 0, mRowSize = 0;
        static u32 be32(const u8* p) { return (u32(p[0]) << 24) | (u32(p[1]) << 16) | (u32(p[2]) << 8) | p[3]; }
        static u32 hash(const char* s) { u32 h = 0; for (; *s; ++s) h = u32(u8(*s)) + 31 * h; return h; }
        bool init(const void* p) {
            if (!p) return false;
            mData = static_cast<const u8*>(p);
            mRows = be32(mData); mCols = be32(mData + 4); mDataOffset = be32(mData + 8); mRowSize = be32(mData + 12);
            return true;
        }
        const u8* field(u32 h, u8* type, u32* mask, u8* shift) const {
            for (u32 c = 0; c < mCols; ++c) {
                const u8* f = mData + 16 + c * 12;
                if (be32(f) != h) continue;
                *mask = be32(f + 4); *shift = f[10]; *type = f[11];
                return f;
            }
            return nullptr;
        }
        s32 getInt(u32 row, u32 h) const {
            u8 type, shift; u32 mask; const u8* f = field(h, &type, &mask, &shift);
            if (!f) return -1;
            const u8* v = mData + mDataOffset + row * mRowSize + ((u32(f[8]) << 8) | f[9]);
            u32 raw = type == 4 ? (u32(v[0]) << 8 | v[1]) : type == 5 ? v[0] : be32(v);
            s32 out = s32((raw & mask) >> shift);
            if (type == 4 && (out & 0x8000)) out -= 0x10000;
            return out;
        }
        f32 getFloat(u32 row, u32 h) const {
            u8 type, shift; u32 mask; const u8* f = field(h, &type, &mask, &shift);
            if (!f) return 0.0f;
            u32 raw = be32(mData + mDataOffset + row * mRowSize + ((u32(f[8]) << 8) | f[9]));
            f32 out; std::memcpy(&out, &raw, 4); return out;
        }
        const char* getString(u32 row, u32 h) const {
            u8 type, shift; u32 mask; const u8* f = field(h, &type, &mask, &shift);
            if (!f) return "";
            const u8* v = mData + mDataOffset + row * mRowSize + ((u32(f[8]) << 8) | f[9]);
            if (type == 0) return reinterpret_cast<const char*>(v);  // chaîne fixe de 32 octets
            return reinterpret_cast<const char*>(mData + mDataOffset + mRows * mRowSize + be32(v));
        }
    };

    const s32 cMaxPoint = 32;
    const s32 cMaxLink = 32;
    const s32 cShipPoint = 0;       // point 0 : le vaisseau, départ de la carte (e22)
    const s32 cMoveRepeat = 20;     // images entre deux pas du curseur
}

extern bool gV1OuvrirBlanc;
class WorldMapV1 : public LiveActor {
public:
    WorldMapV1(const char* pName) : LiveActor(pName) {}
    virtual void init(const JMapInfoIter& rIter);
    virtual void control();
    bool isOpenLink(s32 link) const;
    const char* galaxyAt(s32 point) const;
    void tryMove(f32 x, f32 y);
    void decide();

    TVec3f mPointPos[cMaxPoint];
    s32 mPointNum = 0;
    s32 mLinkA[cMaxLink], mLinkB[cMaxLink];
    s32 mLinkNum = 0;
    char mGalaxyName[cMaxPoint][48];
    s32 mCursor = cShipPoint;
    s32 mMoveWait = 0;
    s32 mFrame = 0;
    bool mDecided = false;
    bool mV1Camera = false;
    s32 mPointLayer[cMaxPoint];
    bool mV1Gauche = false;
    bool mV1CamPret = false;
    bool mV1Nouvelles = false;
    f32 mV1LubbaFacteur = 0.0f;
    s32 mV1Parole = 0;          // 0 : pas de dialogue ; 1 : Lubba parle (premiere ouverture) ; 2 : fini
    bool mV1Confirme = false;   // A sur le vaisseau : zoom et confirmation To Starship Mario
    f32 mV1Zoom = 0.0f;
    // Trajet du vaisseau sur les routes (DOL 0x804F7920)
    s32 mV1Chemin[cMaxPoint];
    s32 mV1CheminN = 0, mV1Pas = 0, mV1Img = 0;
    bool mV1EnRoute = false;
    bool mV1SortieBlanc = false;  // To Starship Mario : fondu blanc en cours (DOL 0x804F548C)
    TVec3f mV1Pos, mV1Vit, mV1Libre, mV1Depart, mV1PrecPos;
    bool v1Partir(s32 dest);
    void v1Rouler();
    s32 v1PointVise() const;
    bool v1Joignable(s32 point) const;
    TVec3f mV1Vise, mV1Oeil;
    void v1CameraZone(TVec3f* pVise, TVec3f* pOeil, TVec3f* pHaut, f32* pFovy) const;
    ModelObj* mV1Vaisseau = nullptr;
    void v1Routes();
    TVec3f mV1Cible;
    void v1Camera();
};

// Seule source de l'état des galaxies sous PETARI_V1, à la place de GameDataFunction::isGalaxyStateClosed/New/Opened
// (0x804D2A00...) : disc/galaxies-v1.txt, une galaxie par ligne, lu une fois. Galaxie absente : Closed. Fichier absent ou vide : arrêt.
namespace {
    const char* v1GalaxyList() {
        static char sList[2048];
        static bool sRead = false;
        if (sRead) return sList;
        sRead = true;
        const char* disc = nullptr;
        char** argv = *_NSGetArgv();
        for (int i = 1; i + 1 < *_NSGetArgc(); ++i) if (!std::strcmp(argv[i], "--disc")) disc = argv[i + 1];
        if (!disc) disc = std::getenv("PETARI_GAME_DIR");
        char path[1024];
        std::snprintf(path, sizeof(path), "%s/galaxies-v1.txt", disc ? disc : ".");
        FILE* f = std::fopen(path, "r");
        size_t n = 0;
        if (f) { n = std::fread(sList, 1, sizeof(sList) - 1, f); std::fclose(f); }
        sList[n] = 0;
        if (!f || n == 0) OSPanic(__FILE__, __LINE__, "V1 : %s absent ou vide", path);
        std::fprintf(stderr, "[v1-carte] galaxies ouvertes lues dans %s\n", path);
        return sList;
    }
}

bool v1IsGalaxyStateClosed(const char* pStageName) {
    const char* list = v1GalaxyList();
    const size_t len = std::strlen(pStageName);
    for (const char* p = list; (p = std::strstr(p, pStageName)) != nullptr; p += len) {
        if ((p == list || p[-1] == '\n') && (p[len] == '\n' || p[len] == '\r' || p[len] == 0)) return false;
    }
    return true;
}

bool v1IsGalaxyOpen(const char* pStageName) {
    return !v1IsGalaxyStateClosed(pStageName);
}

void WorldMapV1::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);
    v1CarteIter(rIter);  // dialogue de Lubba : cree pendant le placement de la carte
    initModelManagerWithAnm("WorldMap01Model", nullptr, false);
    MR::connectToSceneMapObj(this);
    MR::initActorCameraProgrammable(this);
    MR::invalidateClipping(this);
    // Le ciel de la carte et les mini-galaxies : objets de modèle simples, sans leurs animations.
    // Ciel : VR_GrandGalaxy est place par la zone GrandGalaxyMapZone et cree comme Sky (carte-ciel.patch.py).
    const char* path = "/ObjectData/WorldMap01.arc";
    JKRMemArchive* archive = MR::receiveArchive(path);
    if (!archive) archive = MR::mountArchive(path, MR::getAproposHeapForSceneArchive(0.03f));
    if (archive && !MR::receiveArchive(path)) archive = nullptr;
    Bcsv pos, link, galaxy;
    if (!archive || !pos.init(archive->getResource("ActorInfo/PointPos.bcsv")) || !link.init(archive->getResource("ActorInfo/PointLink.bcsv"))
        || !galaxy.init(archive->getResource("ActorInfo/Galaxy.bcsv"))) {
        std::fprintf(stderr, "[v1-carte] WorldMap01.arc illisible\n");
        makeActorDead();
        return;
    }
    for (u32 r = 0; r < pos.mRows && mPointNum < cMaxPoint; ++r, ++mPointNum) {
        mPointPos[mPointNum].set(pos.getFloat(r, 0xd4b13a14), pos.getFloat(r, 0xd4b13a15), pos.getFloat(r, 0xd4b13a16));
        mGalaxyName[mPointNum][0] = 0;
        mPointLayer[mPointNum] = pos.getInt(r, Bcsv::hash("LayerNo"));
    }
    for (u32 r = 0; r < link.mRows && mLinkNum < cMaxLink; ++r, ++mLinkNum) {
        mLinkA[mLinkNum] = link.getInt(r, 0x61446f3f);
        mLinkB[mLinkNum] = link.getInt(r, 0x61446f40);
    }
    for (u32 r = 0; r < galaxy.mRows; ++r) {
        const s32 point = galaxy.getInt(r, 0x45fe346e);
        if (point < 0 || point >= mPointNum) continue;
        std::snprintf(mGalaxyName[point], sizeof(mGalaxyName[point]), "%s", galaxy.getString(r, Bcsv::hash("StageName")));
        const char* mini = galaxy.getString(r, 0x471621e9);
        if (mini[0]) {
            ModelObj* obj = MR::createModelObjMapObj(mini, mini, nullptr);
            obj->mPosition.set(mPointPos[point].x + galaxy.getFloat(r, Bcsv::hash("PosOffsetX")),
                               mPointPos[point].y + galaxy.getFloat(r, Bcsv::hash("PosOffsetY")),
                               mPointPos[point].z + galaxy.getFloat(r, Bcsv::hash("PosOffsetZ")));
            const f32 echelle = galaxy.getFloat(r, Bcsv::hash("ScaleMin"));
            if (echelle > 0.0f) obj->mScale.set(echelle, echelle, echelle);
            MR::invalidateClipping(obj);  // camera a 45000 : la visibilite par distance les cachait (f1)
            std::fprintf(stderr, "[v1-carte] mini %s point=%d pos %.0f,%.0f,%.0f echelle %.2f\n", mini, int(point), obj->mPosition.x, obj->mPosition.y, obj->mPosition.z, echelle);
            obj->makeActorAppeared();
        }
        std::fprintf(stderr, "[v1-carte] galaxie %s point=%d %s\n", mGalaxyName[point], int(point), v1IsGalaxyOpen(mGalaxyName[point]) ? "ouverte" : "fermee");
    }
    MR::openSystemWipeWhiteFade(-1);  // DOL 0x804E0C80 : la carte s'ouvre en fondu blanc
    std::fprintf(stderr, "[v1-carte] fondu blanc a l'ouverture de la carte\n");
    v1Routes();
    makeActorAppeared();
    std::fprintf(stderr, "[v1-carte] carte prete : %d points, %d liens, curseur au vaisseau\n", int(mPointNum), int(mLinkNum));
}

const char* WorldMapV1::galaxyAt(s32 point) const {
    return point >= 0 && point < mPointNum ? mGalaxyName[point] : "";
}

bool WorldMapV1::isOpenLink(s32 link) const {
    // Un lien mène à une galaxie fermée : la route reste fermée (plan V1, YosshiHomeGalaxy).
    for (s32 end : {mLinkA[link], mLinkB[link]}) {
        const char* name = galaxyAt(end);
        if (name[0] && !v1IsGalaxyOpen(name)) return false;
    }
    return true;
}

void WorldMapV1::tryMove(f32 x, f32 y) {
    // Le stick choisit le voisin le plus aligné, la carte étant à plat (x vers la droite, -z vers le haut de l'écran).
    s32 best = -1, bestLink = -1;
    f32 bestDot = 0.5f;
    for (s32 l = 0; l < mLinkNum; ++l) {
        s32 other = mLinkA[l] == mCursor ? mLinkB[l] : mLinkB[l] == mCursor ? mLinkA[l] : -1;
        if (other < 0 || other >= mPointNum) continue;
        TVec3f d(mPointPos[other].x - mPointPos[mCursor].x, 0.0f, mPointPos[other].z - mPointPos[mCursor].z);
        const f32 len = PSVECMag(&d);
        if (len <= 0.0f) continue;
        const f32 dot = (d.x * x - d.z * y) / len;
        if (dot > bestDot) { bestDot = dot; best = other; bestLink = l; }
    }
    if (best < 0) return;
    if (!isOpenLink(bestLink)) {
        std::fprintf(stderr, "[v1-carte] route fermee vers le point %d %s\n", int(best), galaxyAt(best));
        MR::startSystemSE("SE_SY_GALAXY_DECIDE_CANCEL", -1, -1);
        return;
    }
    {
        const f32 avant = mPointPos[mCursor].x, apres = mPointPos[best].x;
        if (std::fabs(avant - apres) > 1000.0f) mV1Gauche = apres <= avant;
        if (mV1Nouvelles) std::fprintf(stderr, "[v1-carte] fin de la camera de premiere ouverture\n");
        mV1Nouvelles = false;
    }
    v1Partir(best);
}

void WorldMapV1::decide() {
    const char* name = galaxyAt(mCursor);
    if (mCursor == cShipPoint) {
        mV1Confirme = true;
        MR::startSystemSE("SE_SY_WMAP_ZOOM_IN_GALAXY", -1, -1);  // ActionSound MiniPlayerRocket ZoomInShip
        std::fprintf(stderr, "[v1-carte] vaisseau choisi : zoom, A confirme To Starship Mario, B retour\n");
        return;
    }
    if (!name[0]) return;
    if (!v1IsGalaxyOpen(name) || std::strcmp(name, "IslandFleetGalaxy") != 0) {
        std::fprintf(stderr, "[v1-carte] galaxie refusee %s\n", name);
        MR::startSystemSE("SE_SY_GALAXY_DECIDE_CANCEL", -1, -1);
        return;
    }
    mV1Confirme = true;
    MR::startSystemSE("SE_SY_WMAP_ZOOM_IN_GALAXY", -1, -1);  // ActionSound MiniPlayerRocket ZoomInGalaxy
    std::fprintf(stderr, "[v1-carte] galaxie %s visee : zoom, A confirme Fly to This Galaxy, B retour\n", name);
}

namespace {
    struct V1CamZone { TVec3f axe, haut, point, decalage; f32 dist, fovy; bool lu; };
    const s32 cV1Zones = 16;
    V1CamZone sV1Zones[cV1Zones][2];
    bool sV1ZonesLues = false;
    V1CamZone sV1Nouvelles;
    bool sV1PremiereOuverture = true;
    void v1LireCamerasCarte() {
        if (sV1ZonesLues) return;
        sV1ZonesLues = true;
        const char* path = "/ObjectData/WorldMapCamera.arc";
        JKRMemArchive* archive = MR::receiveArchive(path);
        if (!archive) archive = MR::mountArchive(path, MR::getAproposHeapForSceneArchive(0.03f));
        if (archive && !MR::receiveArchive(path)) archive = nullptr;
        Bcsv cam;
        if (!archive || !cam.init(archive->getResource("ActorInfo/CameraParam.bcam"))) {
            std::fprintf(stderr, "[v1-carte] WorldMapCamera.arc illisible : cameras de zone absentes\n");
            return;
        }
        static const char cEria[] = {'\x83', 'G', '\x83', '\x8a', '\x83', 'A', 0};  // "eria" en Shift-JIS
        static const char cDroite[] = {'\x89', 'E', 0}, cGauche[] = {'\x8d', '\xb6', 0};  // migi, hidari (droite, gauche)
        s32 n = 0;
        for (s32 z = 0; z < cV1Zones; ++z) for (s32 g = 0; g < 2; ++g) {
            char id[64];
            std::snprintf(id, sizeof(id), "e:%s(%02d)[%s]", cEria, int(z), g ? cGauche : cDroite);
            for (u32 r = 0; r < cam.mRows; ++r) {
                if (std::strcmp(cam.getString(r, Bcsv::hash("id")), id) != 0) continue;
                V1CamZone& c = sV1Zones[z][g];
                c.axe.set(cam.getFloat(r, Bcsv::hash("axis.X")), cam.getFloat(r, Bcsv::hash("axis.Y")), cam.getFloat(r, Bcsv::hash("axis.Z")));
                c.haut.set(cam.getFloat(r, Bcsv::hash("up.X")), cam.getFloat(r, Bcsv::hash("up.Y")), cam.getFloat(r, Bcsv::hash("up.Z")));
                c.point.set(cam.getFloat(r, Bcsv::hash("wpoint.X")), cam.getFloat(r, Bcsv::hash("wpoint.Y")), cam.getFloat(r, Bcsv::hash("wpoint.Z")));
                c.decalage.set(cam.getFloat(r, Bcsv::hash("woffset.X")), cam.getFloat(r, Bcsv::hash("woffset.Y")), cam.getFloat(r, Bcsv::hash("woffset.Z")));
                c.dist = cam.getFloat(r, Bcsv::hash("dist"));
                c.fovy = cam.getFloat(r, Bcsv::hash("fovy"));
                c.lu = true; ++n;
                break;
            }
        }
        static const char cNouvelles[] = "e:\203\217\201\133\203\213\203\150\203\152\203\205\201\133\203\130\203\112\203\201\203\211\050\203\217\201\133\203\213\203\150\061\217\211\203\166\203\214\203\103\051";  // id de la camera de premiere ouverture, en Shift-JIS
        for (u32 r = 0; r < cam.mRows; ++r) {
            if (std::strcmp(cam.getString(r, Bcsv::hash("id")), cNouvelles) != 0) continue;
            V1CamZone& c = sV1Nouvelles;
            c.axe.set(cam.getFloat(r, Bcsv::hash("axis.X")), cam.getFloat(r, Bcsv::hash("axis.Y")), cam.getFloat(r, Bcsv::hash("axis.Z")));
            c.haut.set(cam.getFloat(r, Bcsv::hash("up.X")), cam.getFloat(r, Bcsv::hash("up.Y")), cam.getFloat(r, Bcsv::hash("up.Z")));
            c.point.set(cam.getFloat(r, Bcsv::hash("wpoint.X")), cam.getFloat(r, Bcsv::hash("wpoint.Y")), cam.getFloat(r, Bcsv::hash("wpoint.Z")));
            c.decalage.set(cam.getFloat(r, Bcsv::hash("woffset.X")), cam.getFloat(r, Bcsv::hash("woffset.Y")), cam.getFloat(r, Bcsv::hash("woffset.Z")));
            c.dist = cam.getFloat(r, Bcsv::hash("dist")); c.fovy = cam.getFloat(r, Bcsv::hash("fovy")); c.lu = true;
            std::fprintf(stderr, "[v1-carte] camera de premiere ouverture lue : dist %.0f champ %.0f decalage %.0f,%.0f,%.0f\n", c.dist, c.fovy, c.decalage.x, c.decalage.y, c.decalage.z);
        }
        std::fprintf(stderr, "[v1-carte] WorldMapCamera.arc : %d cameras de zone lues ; zone 00 [droite] dist %.0f champ %.0f decalage %.0f,%.0f,%.0f\n",
                     int(n), sV1Zones[0][0].dist, sV1Zones[0][0].fovy, sV1Zones[0][0].decalage.x, sV1Zones[0][0].decalage.y, sV1Zones[0][0].decalage.z);
    }
}
// CameraSlide::calc (CAM_TYPE_2D_SLIDE, angleA 0) avec les parametres de la zone du point courant.
void WorldMapV1::v1CameraZone(TVec3f* pVise, TVec3f* pOeil, TVec3f* pHaut, f32* pFovy) const {
    s32 zone = mPointLayer[mCursor];
    if (zone < 0 || zone >= cV1Zones) zone = 0;
    const V1CamZone* c = &sV1Zones[zone][mV1Gauche ? 1 : 0];
    if (!c->lu) c = &sV1Zones[zone][mV1Gauche ? 0 : 1];
    if (!c->lu) c = &sV1Zones[0][0];
    V1CamZone defaut = {TVec3f(1.0f, 0.0f, 0.0f), TVec3f(0.0f, 0.9f, -0.7f), TVec3f(0.0f, 0.0f, 6000.0f), TVec3f(5000.0f, 0.0f, -9000.0f), 45000.0f, 26.0f, true};
    if (mV1Nouvelles && sV1Nouvelles.lu) c = &sV1Nouvelles;
    if (!c->lu) c = &defaut;  // archive illisible : valeurs de la zone 00 [droite], trace dans le journal
    TVec3f axe = c->axe; if (PSVECMag(&axe) <= 0.0f) axe.set(1.0f, 0.0f, 0.0f); PSVECNormalize(&axe, &axe);
    TVec3f haut = c->haut; PSVECNormalize(&haut, &haut);
    TVec3f avant; PSVECCrossProduct(&axe, &haut, &avant); PSVECNormalize(&avant, &avant);
    TVec3f hautVue; PSVECCrossProduct(&avant, &axe, &hautVue); PSVECNormalize(&hautVue, &hautVue);
    const f32 le = axe.x * (mV1Cible.x - c->point.x) + axe.y * (mV1Cible.y - c->point.y) + axe.z * (mV1Cible.z - c->point.z);
    pVise->set(c->point.x + axe.x * le + c->decalage.x, c->point.y + axe.y * le + c->decalage.y, c->point.z + axe.z * le + c->decalage.z);
    pOeil->set(pVise->x + avant.x * c->dist, pVise->y + avant.y * c->dist, pVise->z + avant.z * c->dist);
    if (mV1Zoom > 0.001f) {  // confirmation du vaisseau : la camera s'approche du vaisseau (Dolphin ref/garde/f-p13)
        const f32 z = mV1Zoom;
        TVec3f v(pVise->x + (mV1Cible.x - pVise->x) * z, pVise->y + (mV1Cible.y - pVise->y) * z, pVise->z + (mV1Cible.z - pVise->z) * z);
        const f32 d = c->dist * (1.0f - 0.75f * z);
        pVise->set(v); pOeil->set(v.x + avant.x * d, v.y + avant.y * d, v.z + avant.z * d);
    }
    *pHaut = hautVue;
    *pFovy = c->fovy;
}
void WorldMapV1::v1Routes() {
    v1LireCamerasCarte();
    s32 points = 0;
    for (s32 l = 0; l < mLinkNum; ++l) v1CreerRoute(mPointPos[mLinkA[l]], mPointPos[mLinkB[l]], isOpenLink(l));
    for (s32 p = 0; p < mPointNum; ++p) {
        for (const char* nom : {"MiniRoutePoint", "MiniRoutePointShadow"}) {
            ModelObj* o = MR::createModelObjMapObj(nom, nom, nullptr);
            o->mPosition.set(mPointPos[p]); o->makeActorAppeared(); MR::invalidateClipping(o);
            MR::startBvaIfExist(o, "Open"); MR::startBrkIfExist(o, "Normal");
        }
        ++points;
    }
    mV1Vaisseau = MR::createModelObjMapObj("MiniPlayerRocket", "MiniPlayerRocket", nullptr);
    mV1Vaisseau->mPosition.set(mPointPos[cShipPoint]); mV1Vaisseau->makeActorAppeared(); MR::invalidateClipping(mV1Vaisseau);
    MR::startBckIfExist(mV1Vaisseau, "Wait");
    v1LubbaCreer();
    std::fprintf(stderr, "[v1-carte] routes : %d lignes, %d points, vaisseau MiniPlayerRocket\n", int(mLinkNum), int(points));
}
void WorldMapV1::v1Camera() {
    if (mV1Vaisseau && mV1Camera) { mV1Vaisseau->mPosition.set(mV1EnRoute ? mV1Pos : mV1Cible); { TVec3f v, o, h; f32 champ = 26.0f; v1CameraZone(&v, &o, &h, &champ);
      mV1LubbaFacteur = (mV1Nouvelles && mV1Parole != 2) ? 1.0f : (mV1LubbaFacteur > 1.0f / 30.0f ? mV1LubbaFacteur - 1.0f / 30.0f : 0.0f);
      v1LubbaCarte(mV1Cible, champ, mV1LubbaFacteur); } }
    const TVec3f& point = mPointPos[mCursor];
    if (!mV1Camera) {
        mV1Camera = true; mV1Cible = point;
        mV1Nouvelles = sV1PremiereOuverture && sV1Nouvelles.lu; sV1PremiereOuverture = false;
        mV1LubbaFacteur = mV1Nouvelles ? 1.0f : 0.0f;
        mV1Parole = mV1Nouvelles ? 1 : 0;
        std::fprintf(stderr, "[v1-carte] ouverture : %s\n", mV1Nouvelles ? "premiere, camera de premiere ouverture et Lubba devant" : "camera de zone, Lubba a sa place");
        MR::hidePlayer(); MR::offPlayerControl(); MR::deactivateDefaultGameLayout();
        MR::startActorCameraProgrammable(this, -1);
        std::fprintf(stderr, "[v1-carte] camera de carte : Mario cache, ATH coupe, camera programmable\n");
    }
    MR::setPlayerPos(point);
    if (!mV1EnRoute) { mV1Cible.x += (point.x - mV1Cible.x) * 0.1f; mV1Cible.y += (point.y - mV1Cible.y) * 0.1f; mV1Cible.z += (point.z - mV1Cible.z) * 0.1f; }
    TVec3f vise, oeil, haut; f32 fovy = 26.0f;
    v1CameraZone(&vise, &oeil, &haut, &fovy);
    if (!mV1CamPret) { mV1CamPret = true; mV1Vise = vise; mV1Oeil = oeil; }
    // Passage d'une camera de zone a l'autre : lissage (le jeu interpole sur camint = 120 images).
    mV1Vise.x += (vise.x - mV1Vise.x) * 0.08f; mV1Vise.y += (vise.y - mV1Vise.y) * 0.08f; mV1Vise.z += (vise.z - mV1Vise.z) * 0.08f;
    mV1Oeil.x += (oeil.x - mV1Oeil.x) * 0.08f; mV1Oeil.y += (oeil.y - mV1Oeil.y) * 0.08f; mV1Oeil.z += (oeil.z - mV1Oeil.z) * 0.08f;
    oeil = mV1Oeil;
    MR::setProgrammableCameraParam(this, mV1Vise, mV1Oeil, haut);
    MR::setProgrammableCameraParamFovy(this, fovy);
    if (mFrame % 120 == 1) std::fprintf(stderr, "[v1-carte] camera de zone %d %s : vise %.0f,%.0f,%.0f champ %.0f\n",
        int(mPointLayer[mCursor]), mV1Gauche ? "gauche" : "droite", mV1Vise.x, mV1Vise.y, mV1Vise.z, fovy);
    if (mFrame % 120 == 1) { const TVec3f cp = MR::getCamPos(); const TVec3f cz = MR::getCamZdir();
        std::fprintf(stderr, "[v1-carte] camera cible %.0f,%.0f,%.0f oeil %.0f,%.0f,%.0f curseur %d ; reelle %.0f,%.0f,%.0f dir %.2f,%.2f,%.2f\n",
        mV1Cible.x, mV1Cible.y, mV1Cible.z, oeil.x, oeil.y, oeil.z, int(mCursor), cp.x, cp.y, cp.z, cz.x, cz.y, cz.z); }
}
void WorldMapV1::control() {
    v1Camera();
    if (mV1SortieBlanc && !MR::isSystemWipeActive()) {
        mV1SortieBlanc = false; gV1OuvrirBlanc = true;
        std::fprintf(stderr, "[v1-carte] fondu blanc ferme, retour au vaisseau\n");
        NativeMarioFixture::v1RetourAuVaisseau();
    }
    if (mDecided) return;
    ++mFrame;
    if (mMoveWait > 0) --mMoveWait;
    mV1Zoom += ((mV1Confirme ? 1.0f : 0.0f) - mV1Zoom) * 0.15f;
    if (mV1Parole == 1) {
        // Premiere ouverture : Lubba parle ; A fait avancer son texte, la carte attend la fin.
        // Test : PETARI_V1_CARTE="IMAGE:a" (minuscule) = un vrai appui A de manette (WPadButton, 20 images) pendant que
        // Lubba parle, comme le joueur qui fait defiler ses pages ; ignore une fois le dialogue fini.
        if (const char* script = std::getenv("PETARI_V1_CARTE")) {
            for (const char* p = script; p && *p;) {
                unsigned at = 0;
                if (std::sscanf(p, "%u:a", &at) == 1 && p[std::strcspn(p, ":") + 1] == 97 && unsigned(mFrame) == at) {
                    gV1AppuiCarteA = 20; std::fprintf(stderr, "[v1-carte] image de carte %u : appui A de manette (dialogue de Lubba)\n", at);
                }
                p = std::strchr(p, 59);
                if (p) ++p;
            }
        }
        if (v1LubbaParler()) { mV1Parole = 2; std::fprintf(stderr, "[v1-carte] dialogue de Lubba fini, carte au joueur\n"); }
        return;
    }
    if (mV1EnRoute) { v1Rouler(); return; }
    f32 x = MR::getSubPadStickX(0), y = MR::getSubPadStickY(0);
    bool a = MR::testCorePadTriggerA(0), b = MR::testCorePadTriggerB(0);
    s32 vise = -2;  // -2 : lire le vrai pointeur
    // Test seulement : PETARI_V1_CARTE="IMAGE:x,y;IMAGE:A" en images de carte, à la place du stick et de A.
    if (const char* script = std::getenv("PETARI_V1_CARTE")) {
        for (const char* p = script; p && *p;) {
            unsigned at = 0; f32 sx = 0.0f, sy = 0.0f;
            if (std::sscanf(p, "%u:%f,%f", &at, &sx, &sy) == 3) { if (unsigned(mFrame) == at) { x = sx; y = sy; mMoveWait = 0; } }
            else if (std::sscanf(p, "%u:A", &at) == 1 && p[std::strcspn(p, ":") + 1] == 65) { if (unsigned(mFrame) == at) a = true; }
            else if (std::sscanf(p, "%u:B", &at) == 1 && p[std::strcspn(p, ":") + 1] == 66) { if (unsigned(mFrame) == at) b = true; }
            else { s32 n = -1; if (std::sscanf(p, "%u:P%d", &at, &n) == 2 && unsigned(mFrame) == at) { a = true; vise = n; } }
            p = std::strchr(p, 59);
            if (p) ++p;
        }
    }
    if (mV1Confirme) {
        if (b) { mV1Confirme = false; MR::startSystemSE("SE_SY_WMAP_ZOOM_OUT_GALAXY", -1, -1); std::fprintf(stderr, "[v1-carte] B : retour a la carte\n"); }
        else if (a && mCursor != cShipPoint) {
            std::fprintf(stderr, "[v1-carte] Fly to This Galaxy\n[v1-carte] galaxie choisie %s\n", galaxyAt(mCursor));
            mDecided = true;
            NativeMarioFixture::v1AllerAuNiveau(true);
        }
        else if (a) {
            std::fprintf(stderr, "[v1-carte] To Starship Mario\n");
            mDecided = true;
            MR::closeSystemWipeWhiteFade(-1); mV1SortieBlanc = true;  // DOL 0x804F548C
            std::fprintf(stderr, "[v1-carte] fondu blanc vers le vaisseau\n");
        }
        return;
    }
    if (a) {
        if (vise == -2) vise = v1PointVise();
        if (vise >= 0 && vise < mPointNum && vise != mCursor) {
            if (v1Joignable(vise)) {
                std::fprintf(stderr, "[v1-carte] pointeur : route vers le point %d %s\n", int(vise), galaxyAt(vise));
                v1Partir(vise);
                return;
            } else {
                std::fprintf(stderr, "[v1-carte] pointeur : point %d %s hors des routes ouvertes\n", int(vise), galaxyAt(vise));
                MR::startSystemSE("SE_SY_GALAXY_DECIDE_CANCEL", -1, -1);
                return;
            }
        }
        decide();
        return;
    }
    if (mMoveWait == 0 && (x * x + y * y) > 0.25f) {
        tryMove(x, y);
        mMoveWait = cMoveRepeat;
    }
}
// Point sous le pointeur : le plus proche a l'ecran, a moins de 6 % de la largeur. -1 sans pointeur ou sans point vise.
s32 WorldMapV1::v1PointVise() const {
    if (!MR::isCorePadPointInScreen(0)) return -1;
    TVec2f ptr; MR::getCorePadPointingPosBasedOnScreen(&ptr, 0);
    s32 best = -1; f32 bestD = 1e30f;
    for (s32 p = 0; p < mPointNum; ++p) {
        TVec2f s; if (!MR::calcScreenPosition(&s, mPointPos[p])) continue;
        const f32 dx = s.x - ptr.x, dy = s.y - ptr.y, d = dx * dx + dy * dy;
        if (d < bestD) { bestD = d; best = p; }
    }
    const f32 seuil = 0.06f * 640.0f;  // ecran de 640 de large (repere de calcScreenPosition, a verifier dans la trace)
    std::fprintf(stderr, "[v1-carte] pointeur %.0f,%.0f ; point le plus proche %d a %.0f (seuil %.0f)\n", ptr.x, ptr.y, int(best), std::sqrt(bestD), seuil);
    return bestD <= seuil * seuil ? best : -1;
}
// Trajet : plus court chemin (en troncons) par les routes ouvertes, puis parcours image par image (v1Rouler).
bool WorldMapV1::v1Partir(s32 dest) {
    if (dest < 0 || dest >= mPointNum || dest == mCursor) return false;
    s32 pere[cMaxPoint]; for (s32 i = 0; i < cMaxPoint; ++i) pere[i] = -2;
    s32 file[cMaxPoint]; s32 n = 0, i = 0;
    pere[mCursor] = -1; file[n++] = mCursor;
    while (i < n && pere[dest] == -2) {
        const s32 c = file[i++];
        for (s32 l = 0; l < mLinkNum; ++l) {
            const s32 o = mLinkA[l] == c ? mLinkB[l] : mLinkB[l] == c ? mLinkA[l] : -1;
            if (o < 0 || o >= mPointNum || pere[o] != -2 || !isOpenLink(l)) continue;
            pere[o] = c; file[n++] = o;
        }
    }
    if (pere[dest] == -2) return false;
    s32 inverse[cMaxPoint]; s32 k = 0;
    for (s32 p = dest; p != mCursor && k < cMaxPoint; p = pere[p]) inverse[k++] = p;
    mV1CheminN = k; for (s32 j = 0; j < k; ++j) mV1Chemin[j] = inverse[k - 1 - j];
    mV1Pas = 0; mV1Img = 0; mV1EnRoute = true; mV1Nouvelles = false;
    mV1Pos = mPointPos[mCursor]; mV1Vit.set(0.0f, 0.0f, 0.0f);
    std::fprintf(stderr, "[v1-carte] vaisseau : trajet du point %d au point %d %s en %d troncons\n", int(mCursor), int(dest), galaxyAt(dest), int(k));
    return true;
}
// Nerf de deplacement du DOL (0x804F7920), image par image.
void WorldMapV1::v1Rouler() {
    if (mV1Img == 0) {
        const s32 suivant = mV1Chemin[mV1Pas];
        mV1PrecPos = mPointPos[mCursor];
        if (std::fabs(mPointPos[mCursor].x - mPointPos[suivant].x) > 1000.0f) mV1Gauche = mPointPos[suivant].x <= mPointPos[mCursor].x;
        mCursor = suivant; ++mV1Pas;  // camera de zone du point vise des le depart (0x804F82C0)
        for (const char* son : {"SE_SY_WMAP_SHIP_MOVE", "SE_OJ_WMAP_SHIP_STEAM_RUN", "SE_SY_WMAP_SHIP_MOVE_CLICK_TOP"}) MR::startSystemSE(son, -1, -1);
        if (mV1Pas >= mV1CheminN) { mV1Libre = mV1Pos; mV1Depart = mV1Pos; mV1Vit.set(0.0f, 0.0f, 0.0f); }
        std::fprintf(stderr, "[v1-carte] vaisseau : troncon %d/%d vers le point %d %s (image de carte %d)\n", int(mV1Pas), int(mV1CheminN), int(mCursor), galaxyAt(mCursor), int(mFrame));
    }
    const bool dernier = mV1Pas >= mV1CheminN;
    const TVec3f cible = mPointPos[mCursor];
    TVec3f dir(cible.x - mV1Pos.x, cible.y - mV1Pos.y, cible.z - mV1Pos.z);
    const f32 longueur = PSVECMag(&dir);
    if (longueur > 0.0f) dir.set(dir.x / longueur, dir.y / longueur, dir.z / longueur);
    if (dernier) {
        mV1Libre.set(mV1Libre.x + dir.x * 85.0f, mV1Libre.y + dir.y * 85.0f, mV1Libre.z + dir.z * 85.0f);  // 100 x 0,85
        f32 t = f32(mV1Img) / 26.0f; if (t > 1.0f) t = 1.0f;
        t = MR::getEaseOutValue(t, 0.0f, 1.0f, 1.0f);
        const TVec3f l(mV1Depart.x + (cible.x - mV1Depart.x) * t, mV1Depart.y + (cible.y - mV1Depart.y) * t, mV1Depart.z + (cible.z - mV1Depart.z) * t);
        mV1Pos.set(mV1Libre.x + (l.x - mV1Libre.x) * t, mV1Libre.y + (l.y - mV1Libre.y) * t, mV1Libre.z + (l.z - mV1Libre.z) * t);
    } else {
        mV1Vit.set((mV1Vit.x + dir.x * 100.0f) * 0.85f, (mV1Vit.y + dir.y * 100.0f) * 0.85f, (mV1Vit.z + dir.z * 100.0f) * 0.85f);
        const f32 v = PSVECMag(&mV1Vit);
        if (v > 400.0f) mV1Vit.set(mV1Vit.x * 400.0f / v, mV1Vit.y * 400.0f / v, mV1Vit.z * 400.0f / v);
        mV1Pos.set(mV1Pos.x + mV1Vit.x, mV1Pos.y + mV1Vit.y, mV1Pos.z + mV1Vit.z);
    }
    {   // objet suivi par la camera : du point quitte au point vise en 20 images
        f32 t = f32(mV1Img) / 20.0f; if (t > 1.0f) t = 1.0f;
        t = MR::getEaseOutValue(t, 0.0f, 1.0f, 1.0f);
        mV1Cible.set(mV1PrecPos.x + (cible.x - mV1PrecPos.x) * t, mV1PrecPos.y + (cible.y - mV1PrecPos.y) * t, mV1PrecPos.z + (cible.z - mV1PrecPos.z) * t);
    }
    std::fprintf(stderr, "[v1-carte] vaisseau image %d : %.0f,%.0f,%.0f ; camera suit %.0f,%.0f,%.0f\n", int(mV1Img), mV1Pos.x, mV1Pos.y, mV1Pos.z, mV1Cible.x, mV1Cible.y, mV1Cible.z);
    ++mV1Img;
    TVec3f e(cible.x - mV1Pos.x, cible.y - mV1Pos.y, cible.z - mV1Pos.z);
    const f32 reste = PSVECMag(&e);
    bool fin = dernier && mV1Img >= 27;
    if (!fin) {
        if (reste < 10.0f && PSVECMag(&mV1Vit) < 1.0f) fin = true;
        else if (!dernier && reste < 1000.0f) fin = true;
    }
    if (!fin) return;
    if (!dernier) { mV1Img = 0; return; }
    mV1Pos = cible; mV1Cible = cible; mV1Vit.set(0.0f, 0.0f, 0.0f); mV1EnRoute = false;  // 0x804E86E0
    MR::startSystemSE("SE_SY_WMAP_SHIP_MOVE_CLICK", -1, -1);  // ActionSound MiniPlayerRocket MoveClick
    std::fprintf(stderr, "[v1-carte] curseur point=%d %s (arrivee du vaisseau, image de carte %d)\n", int(mCursor), galaxyAt(mCursor), int(mFrame));
}
// Joignable : chemin du curseur au point par des routes ouvertes (isOpenLink).
bool WorldMapV1::v1Joignable(s32 point) const {
    bool vu[cMaxPoint] = {}; s32 file[cMaxPoint]; s32 n = 0, i = 0;
    vu[mCursor] = true; file[n++] = mCursor;
    while (i < n) {
        const s32 c = file[i++];
        if (c == point) return true;
        for (s32 l = 0; l < mLinkNum; ++l) {
            const s32 o = mLinkA[l] == c ? mLinkB[l] : mLinkB[l] == c ? mLinkA[l] : -1;
            if (o < 0 || o >= mPointNum || vu[o] || !isOpenLink(l)) continue;
            vu[o] = true; file[n++] = o;
        }
    }
    return false;
}

// Le vaisseau rouvre le fondu blanc ferme par la carte (appele au demarrage de scene, NativeMarioFixture).
bool gV1OuvrirBlanc = false;
void v1OuvrirBlancSiCarte() {
    if (!gV1OuvrirBlanc) return;
    gV1OuvrirBlanc = false;
    MR::openSystemWipeWhiteFade(-1);
    std::fprintf(stderr, "[v1-carte] fondu blanc ouvert au vaisseau\n");
}
NameObj* createV1WorldMap(const char* pName) {
    return new WorldMapV1(pName);
}
