#include <cstdlib>
#include <cstddef>
#include <map>
#include <new>
#include <string>
#include <vector>
template<class T> struct DiagMalloc { using value_type=T; DiagMalloc()=default; template<class U> DiagMalloc(const DiagMalloc<U>&){}
 T* allocate(std::size_t n){return static_cast<T*>(std::malloc(n*sizeof(T)));} void deallocate(T* p,std::size_t){std::free(p);}
 template<class U> bool operator==(const DiagMalloc<U>&) const {return true;} template<class U> bool operator!=(const DiagMalloc<U>&) const {return false;} };
using DiagStr=std::basic_string<char,std::char_traits<char>,DiagMalloc<char>>;
template<class T> using DiagVec=std::vector<T,DiagMalloc<T>>;
template<class K,class V> using DiagMap=std::map<K,V,std::less<K>,DiagMalloc<std::pair<const K,V>>>;
class AudSceneMgr;
void AudG2LoadWaves(AudSceneMgr*);
namespace AudWrap { AudSceneMgr* getSceneMgr(); }
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/System/ScenarioDataParser.hpp"
#include "Game/AudioLib/AudSoundObject.hpp"
#include "Game/AudioLib/AudMicWrap.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "JSystem/JAudio2/JAISound.hpp"
#include "JSystem/JKernel/JKRHeap.hpp"
#include <cmath>
#include "JSystem/JAudio2/JAISe.hpp"
#include "JSystem/JAudio2/JASTrack.hpp"
#include <petari/utf16.h>
// Sons et musiques pilotes par les donnees de Galaxy 2.
// ActionSound.bcsv : 0x802205A0, 0x8021F4D0, 0x8021F470. ActionBgmCtrl.bcsv : 0x80228F20, 0x80228E40, 0x80229190.
// JointName, PitchChangeType et VolumeChangeType ne sont pas appliques.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/SoundUtil.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
namespace AudG2 {
struct Table { const unsigned char* d; unsigned rows, cols, dataOff, rowSize; };
unsigned char* readAll(const char* path, unsigned* outSize);
bool findTable(const unsigned char* a, const char* name, Table* t);
int getInt(const Table& t, unsigned row, const char* col);
float getF(const Table& t, unsigned row, const char* col);
const char* getS(const Table& t, unsigned row, const char* col);
const unsigned char* cell(const Table& t, unsigned row, const char* col, unsigned* mask, int* shift);
}
#include <sys/stat.h>
static long rawSize() { static const char* p = std::getenv("SDL_AUDIO_DISK_OUTPUT_FILE"); struct stat st; return p && !stat(p, &st) ? (long)st.st_size : -1; }
namespace {
struct Row { DiagStr trigger, label; int tt, st, start, end; };
struct Bgm { DiagStr bck, name; float frame; int state, fade; bool stop; };
struct Key { DiagVec<Row> rows; DiagVec<Bgm> bgm; };
struct Live { Key* key; DiagStr bck; float last; DiagVec<bool> done; };
DiagMap<DiagStr, Key> sKeys;
DiagMap<const LiveActor*, Live> sLive;
bool sTrace = false;
// Acteurs sans dispatch natif : les autres (Takobo, Kuribo, Coin, StarPiece, PowerStar) jouent deja leurs lignes.
const char* const cAllow[] = {"DinoPackunBaby", "DinoPackunBabyShellDemo", "LiftFlower", "StarPieceCluster", "RestartObj", "PetitPorter", "PowerStar", "StoryBook", "TicoBaby", "DemoKoopa", "Peach", "PeachShootingStar", "WorldMapAccessPanel",
                              "MeetTicoBaby", "MeetKoopa", "RideSpinDriver", "EarthenPipe"};
int byteAt(const AudG2::Table& t, unsigned r, const char* c) {
    unsigned m; int s; const unsigned char* p = AudG2::cell(t, r, c, &m, &s);
    return p ? (signed char)p[0] : 0;
}
int shortAt(const AudG2::Table& t, unsigned r, const char* c) {
    unsigned m; int s; const unsigned char* p = AudG2::cell(t, r, c, &m, &s);
    return p ? (short)((p[0] << 8) | p[1]) : 0;
}
void loadTables() {
    static bool done = false; if (done) return; done = true;
    sTrace = std::getenv("PETARI_AUDIO_TRACE") != nullptr;
    for (const char* n : cAllow) sKeys[n];
    unsigned size; unsigned char* a = AudG2::readAll("/AudioRes/Info/ActionSound.arc", &size); AudG2::Table t;
    if (a && AudG2::findTable(a, "ActionSound.bcsv", &t)) {
        for (unsigned r = 0; r < t.rows; r++) {
            auto it = sKeys.find(AudG2::getS(t, r, "ObjName"));
            if (it == sKeys.end()) continue;
            it->second.rows.push_back({AudG2::getS(t, r, "TriggerName"), AudG2::getS(t, r, "SoundLabel"), byteAt(t, r, "TriggerType"),
                                       byteAt(t, r, "SoundType"), shortAt(t, r, "StartFrame"), shortAt(t, r, "EndFrame")});
        }
    }
    for (auto& k : sKeys) {
        DiagStr path = "/ObjectData/" + k.first + ".arc";
        unsigned char* o = AudG2::readAll(path.c_str(), &size);
        if (!o || !AudG2::findTable(o, "ActionBgmCtrl.bcsv", &t)) continue;
        for (unsigned r = 0; r < t.rows; r++) {
            k.second.bgm.push_back({AudG2::getS(t, r, "BckName"), AudG2::getS(t, r, "BgmName"), AudG2::getF(t, r, "BckStartFrame"),
                                    AudG2::getInt(t, r, "BgmStateNo"), AudG2::getInt(t, r, "BgmFadeStep"), AudG2::getS(t, r, "IsBgmStop")[0] == 'o'});
        }
    }
    for (auto& k : sKeys) std::fprintf(stderr, "[audio-action] %s %d sons %d bgm\n", k.first.c_str(), (int)k.second.rows.size(), (int)k.second.bgm.size());
}
void play(const LiveActor* a, const Row& r) {
    if (sTrace) std::fprintf(stderr, "[audio-action] %s %s rawsize=%ld\n", r.trigger.c_str(), r.label.c_str(), rawSize());
    if (r.st == 3) MR::startSystemLevelSE(r.label.c_str());
    else if (r.st == 2) MR::startSystemSE(r.label.c_str());
    else if (r.st == 1) MR::startLevelSound(a, r.label.c_str());
    else MR::startSound(a, r.label.c_str());
}
}  // namespace
void AudG2ActionRegister(const LiveActor* a, const char* model) {
    if (!a || !model) return;
    loadTables();
    auto it = sKeys.find(model);
    if (it != sKeys.end()) sLive[a] = {&it->second, "", -1.0f, {}};
    else sLive.erase(a);
}
// prologue-son : declencheur ActionSound d'un objet de demo (ObjName = nom de la demo), joue en son systeme.
bool AudG2DemoSound(const char* demo, const char* trigger) {
    loadTables();
    auto it = sKeys.find(demo ? demo : "");
    if (it == sKeys.end() || !trigger || !*trigger) return false;
    bool hit = false;
    for (const Row& r : it->second.rows) if (r.tt == -1 && r.trigger == trigger) {
        std::fprintf(stderr, "[audio-prologue] demo %s %s : %s\n", demo, trigger, r.label.c_str());
        if (r.st == 1) MR::startSystemLevelSE(r.label.c_str(), -1, -1); else MR::startSystemSE(r.label.c_str(), -1, -1);
        hit = true;
    }
    if (!hit) std::fprintf(stderr, "[audio-prologue] demo %s %s : aucune ligne ActionSound\n", demo, trigger);
    return hit;
}
bool AudG2ActionStart(const LiveActor* a, const char* action) {  // panneau-son : lignes TriggerType 1
    auto l = sLive.find(a);
    if (l == sLive.end() || !action) return false;
    bool hit = false;
    for (const Row& r : l->second.key->rows) if (r.tt == 1 && r.trigger == action) { play(a, r); hit = true; }
    return hit;
}
void AudG2PlayerDemoBck(const char* bck, int frame) {
    static DiagVec<Row> rows; static bool lu = false;
    if (!lu) { lu = true; unsigned size; unsigned char* a = AudG2::readAll("/AudioRes/Info/ActionSound.arc", &size); AudG2::Table t;
        if (a && AudG2::findTable(a, "ActionSound.bcsv", &t))
            for (unsigned r = 0; r < t.rows; r++) if (DiagStr(AudG2::getS(t, r, "ObjName")) == "Mario")
                rows.push_back({AudG2::getS(t, r, "TriggerName"), AudG2::getS(t, r, "SoundLabel"), byteAt(t, r, "TriggerType"),
                                byteAt(t, r, "SoundType"), shortAt(t, r, "StartFrame"), shortAt(t, r, "EndFrame")});
        std::fprintf(stderr, "[v1-tuyau] lignes ActionSound Mario : %d\n", (int)rows.size()); }
    if (!bck) return;
    for (const Row& r : rows) if (r.tt == 0 && r.trigger == bck && r.start == frame) {
        std::fprintf(stderr, "[v1-tuyau] Mario %s image %d : %s\n", bck, frame, r.label.c_str());
        MR::startSystemSE(r.label.c_str(), -1, -1); }
}
bool AudG2ActionSound(const LiveActor* a, const char* trigger) {
    auto l = sLive.find(a);
    if (l == sLive.end()) return false;
    bool hit = false;
    for (const Row& r : l->second.key->rows) if (r.tt == -1 && r.trigger == trigger) { play(a, r); hit = true; }
    return hit;
}
namespace {
enum { V1_ZONE_SON = 0, V1_CUBE = 1, V1_POINT = 2, V1_BGM_CHANGE = 3, V1_BGM_VOLUME = 4 };
struct V1Son { bool canaux;
    int genre; s32 zone; int a[8]; float lx, ly, lz, x0, x1, y0, y1, z0, z1;
    char label[64]; int st; bool dedans, valide; int amorce; unsigned relances, appels;
    TVec3f rail[64]; int nrail; TVec3f pos; AudSoundObject* obj;
};
V1Son sV1Sons[96];
int sV1N = 0;
char sV1Etape[64];
const void* sV1Scene = nullptr;
char sV1Change[5][64];
int sV1Etat[5];
unsigned sV1Attente = 0;
const char* const cV1Calques[17] = {"Common", "LayerA", "LayerB", "LayerC", "LayerD", "LayerE", "LayerF", "LayerG", "LayerH",
                                    "LayerI", "LayerJ", "LayerK", "LayerL", "LayerM", "LayerN", "LayerO", "LayerP"};
unsigned v1Be32(const unsigned char* p) { return (unsigned(p[0]) << 24) | (unsigned(p[1]) << 16) | (unsigned(p[2]) << 8) | p[3]; }
struct V1Rarc { const unsigned char* a; unsigned dataOff, nn, no, nf, fo, so; };
bool v1Rarc(const unsigned char* a, V1Rarc* r) {
    if (!a || std::memcmp(a, "RARC", 4)) return false;
    const unsigned info = 0x20; r->a = a; r->dataOff = v1Be32(a + 0x0C) + 0x20;
    r->nn = v1Be32(a + info); r->no = v1Be32(a + info + 4) + info; r->nf = v1Be32(a + info + 8);
    r->fo = v1Be32(a + info + 12) + info; r->so = v1Be32(a + info + 20) + info; return true;
}
const char* v1NomFichier(const V1Rarc& r, unsigned k) { return (const char*)r.a + r.so + (v1Be32(r.a + r.fo + k * 20 + 4) & 0xFFFFFF); }
AudG2::Table v1Table(const V1Rarc& r, unsigned k) {
    AudG2::Table t; t.d = r.a + r.dataOff + v1Be32(r.a + r.fo + k * 20 + 8);
    t.rows = v1Be32(t.d); t.cols = v1Be32(t.d + 4); t.dataOff = v1Be32(t.d + 8); t.rowSize = v1Be32(t.d + 12); return t;
}
bool v1TableNommee(const V1Rarc& r, const char* nom, AudG2::Table* t) {
    for (unsigned k = 0; k < r.nf; k++) if (!std::strcmp(v1NomFichier(r, k), nom)) { *t = v1Table(r, k); return true; }
    return false;
}
void v1Copier(char* dst, const char* src, size_t n) { std::snprintf(dst, n, "%s", src ? src : ""); }
void v1Label(const AudG2::Table& at, bool ok, const char* obj, V1Son* s) {
    s->label[0] = 0; s->st = 0;
    for (unsigned k = 0; ok && k < at.rows; k++) {
        const char* o = AudG2::getS(at, k, "ObjName"); const char* tr = AudG2::getS(at, k, "TriggerName");
        if (o && tr && !std::strcmp(o, obj) && !std::strcmp(tr, "PlaySound")) { v1Copier(s->label, AudG2::getS(at, k, "SoundLabel"), sizeof(s->label)); s->st = byteAt(at, k, "SoundType"); return; }
    }
}
void v1Rail(const char* zn, int id, V1Son* s) {
    s->nrail = 0;
    if (id < 0 || id >= 0xFFFF) return;
    char path[256]; std::snprintf(path, sizeof(path), "/StageData/%s/%sMap.arc", zn, zn);
    unsigned sz; unsigned char* m = AudG2::readAll(path, &sz); V1Rarc r; AudG2::Table t;
    if (v1Rarc(m, &r) && v1TableNommee(r, "CommonPathInfo", &t)) {
        for (unsigned k = 0; k < t.rows; k++) if (AudG2::getInt(t, k, "l_id") == id) {
            char nom[48]; std::snprintf(nom, sizeof(nom), "CommonPathPointInfo.%d", shortAt(t, k, "no"));
            AudG2::Table p;
            if (v1TableNommee(r, nom, &p)) for (unsigned i = 0; i < p.rows && s->nrail < 64; i++)
                s->rail[s->nrail++].set(AudG2::getF(p, i, "pnt0_x"), AudG2::getF(p, i, "pnt0_y"), AudG2::getF(p, i, "pnt0_z"));
            break;
        }
    }
    if (m) std::free(m);
}
void v1ChargerCouche() {
    sV1N = 0;
    for (int i = 0; i < 5; i++) { sV1Change[i][0] = 0; sV1Etat[i] = -1; }
    unsigned size;
    unsigned char* sb = AudG2::readAll("/AudioRes/Info/StageBgmInfo.arc", &size); AudG2::Table tb;
    if (sb && AudG2::findTable(sb, "StageBgmInfo.bcsv", &tb)) for (unsigned k = 0; k < tb.rows; k++) {
        const char* e = AudG2::getS(tb, k, "StageName");
        if (!e || std::strcmp(e, sV1Etape)) continue;
        for (int i = 0; i < 5; i++) {
            char col[32]; std::snprintf(col, sizeof(col), "ChangeBgmIdName%d", i); v1Copier(sV1Change[i], AudG2::getS(tb, k, col), sizeof(sV1Change[i]));
            std::snprintf(col, sizeof(col), "ChangeBgmState%d", i); sV1Etat[i] = AudG2::getInt(tb, k, col);
        }
    }
    if (sb) std::free(sb);
    unsigned char* as = AudG2::readAll("/AudioRes/Info/ActionSound.arc", &size); AudG2::Table at;
    const bool okAs = as && AudG2::findTable(as, "ActionSound.bcsv", &at);
    const s32 scenario = MR::getCurrentScenarioNo();
    for (s32 z = 0; z < MR::getZoneNum(); z++) {
        const char* zn = MR::getZoneNameFromZoneId(z);
        if (!zn) continue;
        const u32 calques = ScenarioDataFunction::getCurrentCommonLayers(zn) | ScenarioDataFunction::getCurrentScenarioLayers(zn, scenario);
        char path[256]; std::snprintf(path, sizeof(path), "/StageData/%s/%sSound.arc", zn, zn);
        unsigned sz; unsigned char* a = AudG2::readAll(path, &sz); V1Rarc r;
        if (!v1Rarc(a, &r)) { std::fprintf(stderr, "[audio-couche] %s : pas d'archive Sound\n", zn); if (a) std::free(a); continue; }
        int lus = 0;
        for (unsigned n = 0; n < r.nn; n++) {
            const unsigned char* nd = r.a + r.no + n * 16;
            const char* nomNoeud = (const char*)r.a + r.so + v1Be32(nd + 4);
            int calque = -1;
            for (int c = 0; c < 17; c++) if (!std::strcmp(nomNoeud, cV1Calques[c])) calque = c;
            if (calque < 0 || !(calques & (1u << calque))) continue;
            const unsigned nb = (unsigned(nd[10]) << 8) | nd[11], premier = v1Be32(nd + 12);
            for (unsigned k = premier; k < premier + nb; k++) {
                const char* fichier = v1NomFichier(r, k);
                if (std::strcmp(fichier, "AreaObjInfo") && std::strcmp(fichier, "ObjInfo")) continue;
                const AudG2::Table t = v1Table(r, k);
                for (unsigned i = 0; i < t.rows && sV1N < 96; i++) {
                    const char* nom = AudG2::getS(t, i, "name");
                    if (!nom) continue;
                    int genre = -1;
                    if (!std::strcmp(nom, "SoundPlayArea")) genre = V1_ZONE_SON;
                    else if (!std::strcmp(nom, "SoundEmitterCube")) genre = V1_CUBE;
                    else if (!std::strcmp(nom, "SoundEmitterPoint")) genre = V1_POINT;
                    else if (!std::strcmp(nom, "BgmChangeArea")) genre = V1_BGM_CHANGE;
                    else if (!std::strcmp(nom, "BgmVolumeFadeArea")) genre = V1_BGM_VOLUME;
                    V1Son* s = &sV1Sons[sV1N]; std::memset((void*)s, 0, sizeof(*s));
                    s->genre = genre; s->zone = z; s->valide = true;
                    for (int q = 0; q < 8; q++) { char col[16]; std::snprintf(col, sizeof(col), "Obj_arg%d", q); s->a[q] = AudG2::getInt(t, i, col); }
                    s->lx = AudG2::getF(t, i, "pos_x"); s->ly = AudG2::getF(t, i, "pos_y"); s->lz = AudG2::getF(t, i, "pos_z");
                    const int sw = AudG2::getInt(t, i, "SW_APPEAR");
                    if (genre < 0 || (genre == V1_POINT && sw >= 0)) {
                        std::fprintf(stderr, "[audio-couche] %s %s %s arg0 %d : non porte%s\n", zn, cV1Calques[calque], nom, s->a[0], genre == V1_POINT ? " (SW_APPEAR)" : "");
                        continue;
                    }
                    if (genre != V1_POINT) {
                        const float hx = 500.0f * AudG2::getF(t, i, "scale_x"), hy = 500.0f * AudG2::getF(t, i, "scale_y"), hz = 500.0f * AudG2::getF(t, i, "scale_z");
                        const int forme = shortAt(t, i, "AreaShapeNo");
                        if (forme != 0 && forme != 1) { std::fprintf(stderr, "[audio-couche] %s %s forme %d non portee\n", zn, nom, forme); continue; }
                        s->x0 = s->lx - hx; s->x1 = s->lx + hx; s->z0 = s->lz - hz; s->z1 = s->lz + hz;
                        if (forme == 1) { s->y0 = s->ly - hy; s->y1 = s->ly + hy; } else { s->y0 = s->ly; s->y1 = s->ly + 2.0f * hy; }
                    } else {
                        v1Rail(zn, shortAt(t, i, "CommonPath_ID"), s);
                    }
                    char obj[48];
                    if (genre == V1_ZONE_SON || genre == V1_CUBE || genre == V1_POINT) {
                        std::snprintf(obj, sizeof(obj), "%s%d", nom, s->a[0]);
                        v1Label(at, okAs, obj, s);
                        if (!s->label[0]) { std::fprintf(stderr, "[audio-couche] %s %s : aucune ligne ActionSound\n", zn, obj); continue; }
                        s->obj = new (MR::getCurrentHeap(), 0) AudSoundObject(&s->pos, 4, MR::getCurrentHeap());
                    } else std::snprintf(obj, sizeof(obj), "%s", nom);
                    std::fprintf(stderr, "[audio-couche] %s %s %s : %s (type %d) args %d,%d,%d,%d rail %d\n", zn, cV1Calques[calque], obj,
                                 s->label[0] ? s->label : "-", s->st, s->a[0], s->a[1], s->a[2], s->a[3], s->nrail);
                    sV1N++; lus++;
                }
            }
        }
        std::fprintf(stderr, "[audio-couche] %s : %d objet(s) actif(s), calques 0x%x\n", zn, lus, (unsigned)calques);
        std::free(a);
    }
    if (as) std::free(as);
}
const TPos3f* v1Mtx(s32 zone) { const TPos3f* m = MR::getZonePlacementMtx(zone); return reinterpret_cast<uintptr_t>(m) < 0x10000 ? nullptr : m; }
bool v1Dans(const V1Son& s, const TVec3f& monde) {
    const TPos3f* m = v1Mtx(s.zone); TVec3f q(monde);
    if (m) m->multTranspose(monde, q);
    return q.x >= s.x0 && q.x < s.x1 && q.y >= s.y0 && q.y < s.y1 && q.z >= s.z0 && q.z < s.z1;
}
void v1VersMonde(const V1Son& s, const TVec3f& local, TVec3f* monde) {
    const TPos3f* m = v1Mtx(s.zone);
    if (m) m->mult(local, *monde); else monde->set(local);
}
float v1Distance(const TVec3f& a, const TVec3f& b) { const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z; return std::sqrt(x * x + y * y + z * z); }
void v1Niveau(V1Son* s) {
    if (!s->obj) return;
    s->appels++;
    if (s->amorce < 61) { if (s->amorce == 0) s->obj->startLevelSoundParam(s->label, -1, -1); s->amorce++; return; }
    JAISoundHandle* h = s->obj->startLevelSoundParam(s->label, -1, -1);
    if (h && h->isSoundAttached() && (*h)->isStopping()) {
        h->releaseSound(); h = s->obj->startLevelSoundParam(s->label, -1, -1); s->relances++;
        if (s->relances < 6 || s->relances % 100 == 0) std::fprintf(stderr, "[audio-couche] relance %s (%u) rawsize=%ld\n", s->label, s->relances, rawSize());
    }
    if (h && h->isSoundAttached()) (*h)->updateLifeTime(4);
    if (h && h->isSoundAttached()) {
        JAISe* se = h->operator->()->asSe(); JASTrack* t = se ? se->getTrack() : nullptr;
        int filles = 0, muettes = 0;
        for (u32 c = 0; t && c < JASTrack::MAX_CHILDREN; c++) { JASTrack* f = t->getChild(c); if (f && f->getStatus() == JASTrack::STATUS_RUN) { filles++; if (f->getChannelCount() == 0) muettes++; } }
        if (filles > 0 && muettes == filles) { if (s->canaux) {
            h->releaseSound(); s->obj->startLevelSoundParam(s->label, -1, -1); s->canaux = false;
            std::fprintf(stderr, "[audio-couche] canal perdu, relance %s rawsize=%ld\n", s->label, rawSize()); } }
        else if (filles > 0) s->canaux = true;
    }
}
void v1Oubli(V1Son* s) { if (s->amorce > 0 && s->amorce < 61) s->amorce++; }
}  // namespace
// couche-son : appele a chaque image d'une scene V1 ordinaire demarree (NativeMarioFixture).
void AudG2SoundLayerTick() {
    const char* etape = MR::getCurrentStageName();
    if (!etape || MR::getZoneNum() <= 0) return;
    const void* scene = MR::getSceneObjHolder();
    if (scene != sV1Scene || std::strcmp(etape, sV1Etape)) {
        sV1Scene = scene; v1Copier(sV1Etape, etape, sizeof(sV1Etape));
        v1ChargerCouche(); sV1Attente = 90;
        std::fprintf(stderr, "[audio-couche] etape %s scenario %d : %d objet(s), musiques de changement %s|%s|%s\n", sV1Etape,
                     (int)MR::getCurrentScenarioNo(), sV1N, sV1Change[0], sV1Change[1], sV1Change[2]);
    }
    if (sV1Attente) { sV1Attente--; return; }
    const TVec3f* joueur = MR::getPlayerPos();
    const TVec3f* centre = MR::getPlayerCenterPos();
    if (!joueur || !centre) return;
    const TVec3f regard = MR::getCameraWatchPos();
    const TVec3f camera = MR::getCamPos();
    const bool mort = MR::isPlayerDead();
    for (int i = 0; i < sV1N; i++) {
        V1Son* s = &sV1Sons[i];
        if (s->zone > 0 && !v1Mtx(s->zone)) { static bool dit[96]; if (!dit[i]) { dit[i] = true; std::fprintf(stderr, "[audio-couche] %s : zone %d non placee, objet inactif\n", s->label[0] ? s->label : "-", (int)s->zone); } continue; }
        switch (s->genre) {
        case V1_ZONE_SON: {
            s->pos = AudMicWrap::getMicPos();  // ecart au DOL : centre de la zone (voir l'en-tete)
            const bool in = v1Dans(*s, *joueur);
            if (in != s->dedans) std::fprintf(stderr, "[audio-couche] SoundPlayArea%d %s : %s rawsize=%ld\n", s->a[0], in ? "entree" : "sortie", s->label, rawSize());
            if (in && s->st == 1) v1Niveau(s);
            else if (in && !s->dedans) MR::startSystemSE(s->label, -1, -1);  // son ponctuel : non positionne (aucun cas en V1)
            else v1Oubli(s);
            s->dedans = in;
            break;
        }
        case V1_CUBE: {
            const TPos3f* m = v1Mtx(s->zone);
            const TVec3f ecoute = s->a[1] == 0 ? regard : AudMicWrap::getMicPos();
            TVec3f q(ecoute);
            if (m) m->multTranspose(ecoute, q);
            q.x = q.x < s->x0 ? s->x0 : (q.x > s->x1 ? s->x1 : q.x);
            q.y = q.y < s->y0 ? s->y0 : (q.y > s->y1 ? s->y1 : q.y);
            q.z = q.z < s->z0 ? s->z0 : (q.z > s->z1 ? s->z1 : q.z);
            v1VersMonde(*s, q, &s->pos);
            const bool in = v1Distance(s->pos, *centre) < 20000.0f;
            if (in != s->dedans) std::fprintf(stderr, "[audio-couche] SoundEmitterCube%d %s : %s rawsize=%ld\n", s->a[0], in ? "audible" : "loin", s->label, rawSize());
            if (in) v1Niveau(s); else v1Oubli(s);
            s->dedans = in;
            break;
        }
        case V1_POINT: {
            TVec3f local(s->lx, s->ly, s->lz);
            if (s->nrail > 0) {
                const TPos3f* m = v1Mtx(s->zone);
                const TVec3f ecoute = s->a[1] == 0 ? regard : camera;
                TVec3f q(ecoute);
                if (m) m->multTranspose(ecoute, q);
                float meilleur = 3.0e38f; local = s->rail[0];
                for (int k = 0; k + 1 < s->nrail || (k == 0 && s->nrail == 1); k++) {
                    const TVec3f& p0 = s->rail[k]; const TVec3f& p1 = s->rail[s->nrail == 1 ? 0 : k + 1];
                    const float dx = p1.x - p0.x, dy = p1.y - p0.y, dz = p1.z - p0.z, l2 = dx * dx + dy * dy + dz * dz;
                    float u = l2 > 0.0f ? ((q.x - p0.x) * dx + (q.y - p0.y) * dy + (q.z - p0.z) * dz) / l2 : 0.0f;
                    u = u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
                    const TVec3f c(p0.x + u * dx, p0.y + u * dy, p0.z + u * dz);
                    const float d = v1Distance(c, q);
                    if (d < meilleur) { meilleur = d; local = c; }
                }
            }
            v1VersMonde(*s, local, &s->pos);
            const bool in = v1Distance(s->pos, camera) < 14000.0f;
            if (in != s->dedans) std::fprintf(stderr, "[audio-couche] SoundEmitterPoint%d %s : %s rawsize=%ld\n", s->a[0], in ? "audible" : "decoupe", s->label, rawSize());
            if (in) v1Niveau(s); else v1Oubli(s);
            s->dedans = in;
            break;
        }
        case V1_BGM_CHANGE: {
            if (!s->valide) break;
            if (mort) { s->valide = false; break; }
            const bool in = v1Dans(*s, *joueur);
            const int fondu = s->a[2] < 0 ? 30 : s->a[2];
            if (!in) {
                if (s->dedans && s->a[4] == 0) { MR::setStageBGMState(0, fondu); std::fprintf(stderr, "[audio-couche] BgmChangeArea sortie : etat 0\n"); }
                s->dedans = false; break;
            }
            if (s->dedans) break;
            s->dedans = true;
            if (s->a[0] == 0) {
                if (s->a[1] < 1 || s->a[1] > 5 || !sV1Change[s->a[1] - 1][0]) { std::fprintf(stderr, "[audio-couche] BgmChangeArea entree : musique %d non portee ou vide\n", s->a[1]); }
                else {
                    const char* nom = sV1Change[s->a[1] - 1];
                    const bool deja = MR::isPlayingStageBgmName(nom);
                    if (!deja) MR::startStageBGM(nom, false);
                    std::fprintf(stderr, "[audio-couche] BgmChangeArea entree : musique %s deja=%d rawsize=%ld\n", nom, (int)deja, rawSize());
                }
                if (s->a[2] >= 0 && s->a[2] < 5 && sV1Etat[s->a[2]] >= 0) MR::setStageBGMState(sV1Etat[s->a[2]], 0);
            } else if (s->a[0] == 1) {
                const int t = s->a[1] < 0 ? 90 : s->a[1];
                MR::stopStageBGM(t);
                std::fprintf(stderr, "[audio-couche] BgmChangeArea entree : arret de la musique en %d images rawsize=%ld\n", t, rawSize());
            } else if (s->a[0] == 2) {
                const int e = s->a[1] < 0 ? 0 : (s->a[1] < 5 ? sV1Etat[s->a[1]] : -1);
                if (e >= 0) MR::setStageBGMState(e, fondu);
                std::fprintf(stderr, "[audio-couche] BgmChangeArea entree : etat %d\n", e);
            }
            break;
        }
        case V1_BGM_VOLUME: {
            const bool in = v1Dans(*s, *joueur);
            const int t = s->a[0] < 0 ? 90 : s->a[0];
            if (in && !s->dedans) { const float v = s->a[1] < 0 ? 1.0f : s->a[1] / 100.0f; MR::moveVolumeStageBGM(v, t); std::fprintf(stderr, "[audio-couche] BgmVolumeFadeArea entree : volume %.2f\n", v); }
            if (!in && s->dedans) { MR::moveVolumeStageBGM(1.0f, t); std::fprintf(stderr, "[audio-couche] BgmVolumeFadeArea sortie\n"); }
            s->dedans = in;
            break;
        }
        }
        if (s->obj) s->obj->process();
    }
}
#include "Game/AudioLib/AudWrap.hpp"
#include "Game/AudioLib/AudSoundNameConverter.hpp"
#include "JSystem/JAudio2/JAUSoundTable.hpp"
void AudG2LoadBgmParam() {  // voix-son : 0x80089480
    static bool fait = false;
    if (fait) return;
    fait = true;
    unsigned size; unsigned char* a = AudG2::readAll("/AudioRes/Info/BgmParam.arc", &size); AudG2::Table t;
    if (!a || !AudG2::findTable(a, "BgmParam.bcsv", &t)) { std::fprintf(stderr, "[audio-bgmparam] table absente\n"); if (a) std::free(a); return; }
    JAUSoundTable* tab = JASGlobalInstance< JAUSoundTable >::getInstance();
    AudSoundNameConverter* cv = AudWrap::getSoundNameConverter();
    int n = 0;
    for (unsigned k = 0; tab && cv && k < t.rows; k++) {
        const char* nom = AudG2::getS(t, k, "SoundIdName");
        const int vol = AudG2::getInt(t, k, "Volume");
        if (!nom) continue;
        const JAISoundID id = cv->getSoundID(nom);
        JAUSoundTableItem* d = tab->getData(id);
        if (!d || !(tab->getTypeID(id) & 0x40)) continue;
        if (sTrace) std::fprintf(stderr, "[audio-bgmparam] %s 0x%08x %d -> %d\n", nom, (unsigned)(u32)id, (int)d->mVolume, vol);
        d->mVolume = (u8)vol;
        n++;
    }
    std::fprintf(stderr, "[audio-bgmparam] %d musiques sur %u lignes\n", n, t.rows);
    std::free(a);
}
void AudG2ActionTick(LiveActor* a) {
    if (sLive.empty()) return;
    static bool g2Waves = false;
    if (!g2Waves) { g2Waves = true; AudG2LoadWaves(AudWrap::getSceneMgr()); }
    static const char* bank = std::getenv("PETARI_AUDIO_BANK");   // mesure : joue une liste de sons un par un
    if (bank) {
        static DiagVec<DiagStr> names; static size_t next = 0; static long at = 40 * 176400;
        if (names.empty()) { FILE* f = std::fopen(bank, "r"); char n[80]; while (f && std::fscanf(f, "%79s", n) == 1) names.push_back(n); if (f) std::fclose(f); }
        const long size = rawSize();
        if (size >= at && next < names.size()) {
            at = size + 264600;   // 1,5 s entre deux sons
            std::fprintf(stderr, "[audio-bank] %s rawsize=%ld\n", names[next].c_str(), size);
            if (names[next].compare(0, 3, "ME_") == 0) MR::startSystemME(names[next++].c_str()); else MR::startSystemSE(names[next++].c_str());
        }
    }
    auto l = sLive.find(a);
    if (l == sLive.end() || !a->mSoundObject || !MR::getBckCtrl(a)) return;
    Live& s = l->second;
    const char* name = MR::getPlayingBckName(a);
    if (!name) return;
    const float frame = MR::getBckFrame(a);
    if (s.bck != name) {
        s.bck = name; s.last = -1.0f; s.done.assign(s.key->bgm.size(), false);
        if (sTrace) std::fprintf(stderr, "[audio-action] bck %s\n", name);
    } else if (frame < s.last) {
        s.last = frame <= 1.0f ? -1.0f : frame - 1.0f;   // voix-son : reprise au debut de l'animation, ou de la partie en boucle
    }
    for (const Row& r : s.key->rows) {
        if (r.tt != 0 || r.trigger != name) continue;
        if (r.st == 1) { if (frame >= r.start && (r.end < 0 || frame <= r.end)) play(a, r); }
        else if (s.last < r.start && frame >= r.start) play(a, r);
    }
    for (size_t i = 0; i < s.key->bgm.size(); i++) {
        const Bgm& b = s.key->bgm[i];
        if (s.done[i] || b.bck != name || frame < b.frame) continue;
        s.done[i] = true;
        std::fprintf(stderr, "[audio-action] bgm %s image %.0f : %s stop=%d\n", name, frame, b.name.c_str(), (int)b.stop);
        if (!b.name.empty()) MR::startStageBGM(b.name.c_str(), false);
        if (b.state >= 0) MR::setStageBGMState(b.state, b.fade);
        if (b.stop) MR::stopStageBGM(b.fade);
    }
    s.last = frame;
}
