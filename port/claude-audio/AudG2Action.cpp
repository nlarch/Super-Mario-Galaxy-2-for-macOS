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
struct Row { std::string trigger, label; int tt, st, start, end; };
struct Bgm { std::string bck, name; float frame; int state, fade; bool stop; };
struct Key { std::vector<Row> rows; std::vector<Bgm> bgm; };
struct Live { Key* key; std::string bck; float last; std::vector<bool> done; };
std::map<std::string, Key> sKeys;
std::map<const LiveActor*, Live> sLive;
bool sTrace = false;
// Acteurs sans dispatch natif : les autres (Takobo, Kuribo, Coin, StarPiece, PowerStar) jouent deja leurs lignes.
const char* const cAllow[] = {"DinoPackunBaby", "DinoPackunBabyShellDemo", "LiftFlower", "StarPieceCluster"};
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
        std::string path = "/ObjectData/" + k.first + ".arc";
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
    if (sTrace) std::fprintf(stderr, "[audio-action] %s %s\n", r.trigger.c_str(), r.label.c_str());
    if (r.st == 2) MR::startSystemSE(r.label.c_str());
    else if (r.st == 1) MR::startLevelSound(a, r.label.c_str());
    else MR::startSound(a, r.label.c_str());
}
}  // namespace
void AudG2ActionRegister(const LiveActor* a, const char* model) {
    if (!a || !model) return;
    loadTables();
    auto it = sKeys.find(model);
    if (it != sKeys.end()) sLive[a] = {&it->second, "", -1.0f, {}};
}
bool AudG2ActionSound(const LiveActor* a, const char* trigger) {
    auto l = sLive.find(a);
    if (l == sLive.end()) return false;
    bool hit = false;
    for (const Row& r : l->second.key->rows) if (r.tt == -1 && r.trigger == trigger) { play(a, r); hit = true; }
    return hit;
}
void AudG2ActionTick(LiveActor* a) {
    if (sLive.empty()) return;
    static const char* bank = std::getenv("PETARI_AUDIO_BANK");   // mesure : joue une liste de sons un par un
    if (bank) {
        static std::vector<std::string> names; static size_t next = 0; static long at = 40 * 176400;
        if (names.empty()) { FILE* f = std::fopen(bank, "r"); char n[80]; while (f && std::fscanf(f, "%79s", n) == 1) names.push_back(n); if (f) std::fclose(f); }
        const long size = rawSize();
        if (size >= at && next < names.size()) {
            at = size + 264600;   // 1,5 s entre deux sons
            std::fprintf(stderr, "[audio-bank] %s rawsize=%ld\n", names[next].c_str(), size);
            MR::startSystemSE(names[next++].c_str());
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
        s.last = -1.0f;   // boucle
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
