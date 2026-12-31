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
    initModelManagerWithAnm("WorldMap01Model", nullptr, false);
    MR::connectToSceneMapObj(this);
    MR::invalidateClipping(this);
    // Le ciel de la carte et les mini-galaxies : objets de modèle simples, sans leurs animations.
    MR::createModelObjMapObj("VR_GrandGalaxy", "VR_GrandGalaxy", nullptr)->makeActorAppeared();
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
            obj->mPosition.set(mPointPos[point]);
            obj->makeActorAppeared();
        }
        std::fprintf(stderr, "[v1-carte] galaxie %s point=%d %s\n", mGalaxyName[point], int(point), v1IsGalaxyOpen(mGalaxyName[point]) ? "ouverte" : "fermee");
    }
    MR::forceOpenSystemWipeFade();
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
    mCursor = best;
    std::fprintf(stderr, "[v1-carte] curseur point=%d %s\n", int(mCursor), galaxyAt(mCursor));
}

void WorldMapV1::decide() {
    const char* name = galaxyAt(mCursor);
    if (mCursor == cShipPoint) {
        std::fprintf(stderr, "[v1-carte] To Starship Mario\n");
        mDecided = true;
        NativeMarioFixture::v1RetourAuVaisseau();
        return;
    }
    if (!name[0]) return;
    if (!v1IsGalaxyOpen(name) || std::strcmp(name, "IslandFleetGalaxy") != 0) {
        std::fprintf(stderr, "[v1-carte] galaxie refusee %s\n", name);
        MR::startSystemSE("SE_SY_GALAXY_DECIDE_CANCEL", -1, -1);
        return;
    }
    std::fprintf(stderr, "[v1-carte] galaxie choisie %s\n", name);
    mDecided = true;
    NativeMarioFixture::v1AllerAuNiveau(true);
}

void WorldMapV1::control() {
    if (mDecided) return;
    ++mFrame;
    if (mMoveWait > 0) --mMoveWait;
    f32 x = MR::getSubPadStickX(0), y = MR::getSubPadStickY(0);
    bool a = MR::testCorePadTriggerA(0);
    // Test seulement : PETARI_V1_CARTE="IMAGE:x,y;IMAGE:A" en images de carte, à la place du stick et de A.
    if (const char* script = std::getenv("PETARI_V1_CARTE")) {
        for (const char* p = script; p && *p;) {
            unsigned at = 0; f32 sx = 0.0f, sy = 0.0f;
            if (std::sscanf(p, "%u:%f,%f", &at, &sx, &sy) == 3) { if (unsigned(mFrame) == at) { x = sx; y = sy; mMoveWait = 0; } }
            else if (std::sscanf(p, "%u:A", &at) == 1 && unsigned(mFrame) == at) a = true;
            p = std::strchr(p, 59);
            if (p) ++p;
        }
    }
    if (mMoveWait == 0 && (x * x + y * y) > 0.25f) {
        tryMove(x, y);
        mMoveWait = cMoveRepeat;
    }
    if (a) decide();
}

NameObj* createV1WorldMap(const char* pName) {
    return new WorldMapV1(pName);
}
