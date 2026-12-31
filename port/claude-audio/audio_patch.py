# Bloc audio pour patches.py : exécuté avant def main() (voir audio.patch.py). Lit les tables G2 et trace le BGM.
LEG = BASE / "orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src"
AUDLOG = b'#include <cstdio>\n#include <cstdlib>\n'
PATCHES["AudBgmMgr"] = {
    "source": LEG / "Game/AudioLib/AudBgmMgr.cpp",
    "object": "AudBgmMgr.cpp.o",
    "recipe": "compile-audbgmmgr.json",
    "prefix": AUDLOG,
    "edits": [
        (b"JAISoundHandle* AudBgmMgr::start(s32 bgmIndex, u32 soundID, bool lock) {\n",
         b'JAISoundHandle* AudBgmMgr::start(s32 bgmIndex, u32 soundID, bool lock) {\n'
         b'    std::fprintf(stderr,"[audio-bgm] start index=%d id=0x%08x lock=%d\\n",(int)bgmIndex,(unsigned)soundID,(int)lock);\n'),
    ],
}
PATCHES["SoundUtil"] = {
    "source": LEG / "Game/Util/SoundUtil.cpp",
    "object": "SoundUtil.cpp.o",
    "recipe": "compile-soundutil.json",
    "prefix": AUDLOG,
    "edits": [
        (b"    JAISoundHandle* startStageBGMFromStageName(const char* pSceneName, const char* pStageName, s32 scenarioNo) {\n"
         b"        JAISoundID id = AudStageBgmWrap::changeStageNameToSoundID(pSceneName, pStageName, scenarioNo);\n",
         b"    JAISoundHandle* startStageBGMFromStageName(const char* pSceneName, const char* pStageName, s32 scenarioNo) {\n"
         b"        JAISoundID id = AudStageBgmWrap::changeStageNameToSoundID(pSceneName, pStageName, scenarioNo);\n"
         b'        std::fprintf(stderr,"[audio-bgm] fromStage scene=%s stage=%s scenario=%d id=0x%08x\\n",pSceneName,pStageName,(int)scenarioNo,(unsigned)(u32)id);\n'),
    ],
}

# Tables G2 lues comme le DOL : 0x80083920 (MultiBgmInfo), 0x80089C20 (StageBgmInfo), 0x80083890 (cBgmSettingInfo).
def _dol_rodata(addr, size):
    import struct
    d = (BASE / "orig/SB4E01/sys/main.dol").read_bytes()
    off = struct.unpack(">11I", d[28:72]); va = struct.unpack(">11I", d[100:144]); sz = struct.unpack(">11I", d[172:216])
    for o, a, s in zip(off, va, sz):
        if a <= addr < a + s:
            return d[o + addr - a:o + addr - a + size]
    raise SystemExit("adresse DOL absente")

_SET = _dol_rodata(0x80645DA0, 0x1EC)
_MUTE = _dol_rodata(0x80645F8C, 30 * 0x6E)
_SET_C = b",".join(b"{0x%08xu,%d,%d}" % (int.from_bytes(_SET[i:i+4], "big"),
                                         int.from_bytes(_SET[i+4:i+8], "big", signed=True),
                                         int.from_bytes(_SET[i+8:i+12], "big", signed=True)) for i in range(0, 0x1EC, 12))
_MUTE_C = b",".join(b"0x%02x" % b for b in _MUTE)

_G2 = b'''
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <revolution/dvd.h>
namespace AudG2 {
struct Set { unsigned id; int mute; int extra; };
static const Set cSet[41] = {''' + _SET_C + b'''};
static const unsigned char cMute[30 * 0x6E] = {''' + _MUTE_C + b'''};
struct Multi { unsigned id, seq, stream; float beat; int intro, loop, start, end; };
static Multi sMulti[128]; static int sNumMulti = 0;
static unsigned rd32(const unsigned char* p) { return (unsigned)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static unsigned char* readAll(const char* path, unsigned* outSize) {
    DVDFileInfo info;
    if (!DVDOpen(path, &info)) { std::fprintf(stderr, "[audio-g2] ouverture impossible %s\\n", path); return nullptr; }
    unsigned size = info.length, rounded = (size + 31) & ~31u;
    unsigned char* raw = (unsigned char*)aligned_alloc(32, rounded);
    if (DVDReadPrio(&info, raw, rounded, 0, 2) < 0) { std::fprintf(stderr, "[audio-g2] lecture impossible %s\\n", path); return nullptr; }
    DVDClose(&info);
    if (std::memcmp(raw, "Yaz0", 4)) { *outSize = size; return raw; }
    unsigned out = rd32(raw + 4), i = 16, o = 0;
    unsigned char* d = (unsigned char*)std::malloc(out);
    while (o < out) {
        unsigned c = raw[i++];
        for (int k = 0; k < 8 && o < out; k++) {
            if (c & (0x80 >> k)) { d[o++] = raw[i++]; continue; }
            unsigned h = raw[i], l = raw[i + 1]; i += 2;
            unsigned back = ((h & 15) << 8 | l) + 1, n = h >> 4;
            if (n == 0) n = raw[i++] + 0x12; else n += 2;
            while (n--) { d[o] = d[o - back]; o++; }
        }
    }
    std::free(raw); *outSize = out; return d;
}
struct Table { const unsigned char* d; unsigned rows, cols, dataOff, rowSize; };
static bool findTable(const unsigned char* a, const char* name, Table* t) {
    unsigned dataOff = rd32(a + 0x0C) + 0x20, info = 0x20;
    unsigned nf = rd32(a + info + 8), fo = rd32(a + info + 12) + info, so = rd32(a + info + 20) + info;
    for (unsigned i = 0; i < nf; i++) {
        const unsigned char* e = a + fo + i * 20;
        if (std::strcmp((const char*)a + so + (rd32(e + 4) & 0xFFFFFF), name)) continue;
        t->d = a + dataOff + rd32(e + 8);
        t->rows = rd32(t->d); t->cols = rd32(t->d + 4); t->dataOff = rd32(t->d + 8); t->rowSize = rd32(t->d + 12);
        return true;
    }
    return false;
}
static unsigned hashName(const char* s) { unsigned h = 0; while (*s) h = h * 31 + (unsigned char)*s++; return h; }
static const unsigned char* cell(const Table& t, unsigned row, const char* col, unsigned* mask, int* shift) {
    unsigned h = hashName(col);
    for (unsigned c = 0; c < t.cols; c++) {
        const unsigned char* e = t.d + 16 + c * 12;
        if (rd32(e) != h) continue;
        *mask = rd32(e + 4); *shift = e[10];
        return t.d + t.dataOff + row * t.rowSize + ((e[8] << 8) | e[9]);
    }
    return nullptr;
}
static int getInt(const Table& t, unsigned row, const char* col) {
    unsigned m; int s; const unsigned char* p = cell(t, row, col, &m, &s);
    return p ? (int)((rd32(p) & m) >> s) : 0;
}
static float getF(const Table& t, unsigned row, const char* col) {
    unsigned m; int s; const unsigned char* p = cell(t, row, col, &m, &s);
    unsigned v = p ? rd32(p) : 0; float f; std::memcpy(&f, &v, 4); return f;
}
static const char* getS(const Table& t, unsigned row, const char* col) {
    unsigned m; int s; const unsigned char* p = cell(t, row, col, &m, &s);
    return p ? (const char*)t.d + t.dataOff + t.rows * t.rowSize + rd32(p) : "";
}
static void loadMulti() {
    static bool done = false; if (done) return; done = true;
    unsigned size; unsigned char* a = readAll("/AudioRes/Info/MultiBgmInfo.arc", &size); Table t;
    if (!a || !findTable(a, "MultiBgmInfo.bcsv", &t)) return;
    AudSoundNameConverter* conv = AudWrap::getSoundNameConverter();
    for (unsigned r = 0; r < t.rows && sNumMulti < 128; r++) {
        Multi& m = sMulti[sNumMulti++];
        m.id = (u32)conv->getSoundID(getS(t, r, "MultiBgmName"));
        m.seq = (u32)conv->getSoundID(getS(t, r, "BgmName"));
        m.stream = (u32)conv->getSoundID(getS(t, r, "StreamName"));
        m.beat = getF(t, r, "BeatRatio"); m.intro = getInt(t, r, "IntoBeat"); m.loop = getInt(t, r, "LoopBeat");
        m.start = getInt(t, r, "LoopStartSample"); m.end = getInt(t, r, "LoopEndSample");
    }
    std::fprintf(stderr, "[audio-g2] MultiBgmInfo %d lignes\\n", sNumMulti);
}
static const Multi& multi(u32 id) {
    loadMulti();
    static const Multi none = {0xFFFFFFFFu, 0xFFFFFFFFu, 0xFFFFFFFFu, 1.0f, 0, 0, 0, 0};
    u32 key = id & ~0x01010000u;
    for (int i = 0; i < sNumMulti; i++) if ((sMulti[i].id & ~0x01010000u) == key) return sMulti[i];
    std::fprintf(stderr, "[audio-g2] multi inconnu 0x%08x\\n", (unsigned)id);
    return none;
}
unsigned scenarioBgm(const char* stage, int scenario) {
    static unsigned char* a = nullptr; static Table t; static bool ok = false;
    if (!a) { unsigned size; a = readAll("/AudioRes/Info/StageBgmInfo.arc", &size); ok = a && findTable(a, "ScenarioBgmInfo.bcsv", &t); }
    if (!ok) return 0xFFFFFFFFu;
    const char* first = nullptr; const char* exact = nullptr;
    for (unsigned r = 0; r < t.rows; r++) {
        if (std::strcmp(getS(t, r, "StageName"), stage)) continue;
        int no = getInt(t, r, "ScenarioNo");
        if (no == 0) first = getS(t, r, "BgmIdName");
        if (no == scenario) exact = getS(t, r, "BgmIdName");
    }
    const char* name = exact && *exact ? exact : first;   // 0x80089B40 : colonne 0 si le scenario n'a pas de valeur
    if (!name || !*name) return 0xFFFFFFFFu;
    u32 id = (u32)AudWrap::getSoundNameConverter()->getSoundID(name);
    std::fprintf(stderr, "[audio-g2] %s scenario %d -> %s 0x%08x\\n", stage, scenario, name, (unsigned)id);
    return id;
}
}  // namespace AudG2
unsigned AudG2ScenarioBgm(const char* stage, int scenario) { return AudG2::scenarioBgm(stage, scenario); }
'''

PATCHES["AudBgmSetting"] = {
    "source": LEG / "Game/AudioLib/AudBgmSetting.cpp",
    "object": "AudBgmSetting.cpp.o",
    "recipe": "compile-audbgmsetting.json",
    "edits": [
        (b'#include "Game/AudioLib/AudSoundId.hpp"\n',
         b'#include "Game/AudioLib/AudSoundId.hpp"\n#include "Game/AudioLib/AudWrap.hpp"\n#include "Game/AudioLib/AudSoundNameConverter.hpp"\n' + _G2),
        (b"        if (cBgmSettingInfo[soundID.getWaveID()].mMuteStateIndex < 0) {\n",
         b"        for (const AudG2::Set& s : AudG2::cSet) { if (s.id == (u32)soundID) { return s.mute < 0 ? nullptr : (const MuteState*)(AudG2::cMute + s.mute * 0x6E + track * 10); } }\n"
         b"        return nullptr;\n"
         b"        if (cBgmSettingInfo[soundID.getWaveID()].mMuteStateIndex < 0) {\n"),
        (b"        if (cBgmSettingInfo[soundID.getWaveID()].mExtraChordIndex < 0) {\n",
         b"        return (u16)-1;  // 41 lignes du DOL : aucune n'a d'accord supplementaire\n"
         b"        if (cBgmSettingInfo[soundID.getWaveID()].mExtraChordIndex < 0) {\n"),
        (b"        return cMultiBgmSet[bgmId].mSeqId;\n", b"        return AudG2::multi(bgmId).seq;\n"),
        (b"        return cMultiBgmSet[bgmId].mStreamId;\n", b"        return AudG2::multi(bgmId).stream;\n"),
        (b"        return cMultiBgmSet[bgmId].mBeatMul;\n", b"        return AudG2::multi(bgmId).beat;\n"),
        (b"        return cMultiBgmSet[bgmId].mIntroBeats;\n", b"        return AudG2::multi(bgmId).intro;\n"),
        (b"        return cMultiBgmSet[bgmId].mLoopBeats;\n", b"        return AudG2::multi(bgmId).loop;\n"),
        (b"        return cMultiBgmSet[bgmId].mLoopStartSamples;\n", b"        return AudG2::multi(bgmId).start;\n"),
        (b"        return cMultiBgmSet[bgmId].mLoopEndSamples;\n", b"        return AudG2::multi(bgmId).end;\n"),
    ],
}
PATCHES["SoundUtil"]["edits"][0] = (PATCHES["SoundUtil"]["edits"][0][0],
    b"    JAISoundHandle* startStageBGMFromStageName(const char* pSceneName, const char* pStageName, s32 scenarioNo) {\n"
    b"        JAISoundID id = AudG2ScenarioBgm(pStageName, scenarioNo);\n"
    b'        std::fprintf(stderr,"[audio-bgm] fromStage scene=%s stage=%s scenario=%d id=0x%08x\\n",pSceneName,pStageName,(int)scenarioNo,(unsigned)(u32)id);\n')
PATCHES["SoundUtil"]["prefix"] = AUDLOG + b"unsigned AudG2ScenarioBgm(const char*, int);\n"

PATCHES["AudBgm"] = {
    "source": LEG / "Game/AudioLib/AudBgm.cpp",
    "object": "AudBgm.cpp.o",
    "recipe": "compile-audbgm.json",
    "prefix": AUDLOG,
    "edits": [
        (b"    AudWrap::getSystem()->getStreamMgr().startSound(streamID, &mHandle, nullptr);\n    if (mHandle.isSoundAttached()) {\n        mHandle->lockWhenPrepared();\n",
         b'    std::fprintf(stderr,"[audio-bgm] multi prepare id=0x%08x seq=0x%08x stream=0x%08x seqAttached=%d\\n",(unsigned)id,(unsigned)seqID,(unsigned)streamID,(int)mRhythmHandle.isSoundAttached());\n'
         b"    AudWrap::getSystem()->getStreamMgr().startSound(streamID, &mHandle, nullptr);\n"
         b'    std::fprintf(stderr,"[audio-bgm] multi stream attached=%d\\n",(int)mHandle.isSoundAttached());\n'
         b"    if (mHandle.isSoundAttached()) {\n        mHandle->lockWhenPrepared();\n"),
        (b"void AudMultiBgm::updateSyncProcess() {\n    pauseSyncProcess();\n",
         b'void AudMultiBgm::updateSyncProcess() {\n    pauseSyncProcess();\n'
         b'    static int tick=0; static const bool tr=std::getenv("PETARI_AUDIO_TRACE")!=nullptr; if(tr&&_1F4&&++tick%120==1)std::fprintf(stderr,"[audio-bgm] etat sync=%d locked=%d seq=%d/%d stream=%d/%d faders=%.2f,%.2f vol=%.2f\\n",(int)_1F4,(int)mIsLocked,(int)mRhythmHandle.isSoundAttached(),mRhythmHandle.isSoundAttached()?(int)mRhythmHandle->isPrepared():-1,(int)mHandle.isSoundAttached(),mHandle.isSoundAttached()?(int)mHandle->isPrepared():-1,(double)mFader[0].getVolume(),(double)mFader[1].getVolume(),mVolumeController?(double)mVolumeController->getVolume():-1.0);\n'),
    ],
}

PATCHES["AudSystem"] = {
    "source": LEG / "Game/AudioLib/AudSystem.cpp",
    "object": "AudSystem.cpp.o",
    "recipe": "compile-audsystem.json",
    "prefix": AUDLOG,
    "edits": [
        (b"bool AudSystem::startSound(JAISoundID soundID, JAISoundHandle* pHandle, const TVec3f* pPos) {\n",
         b'bool AudSystem::startSound(JAISoundID soundID, JAISoundHandle* pHandle, const TVec3f* pPos) {\n'
         b'    std::fprintf(stderr,"[audio-se] start 0x%08x\\n",(unsigned)(u32)soundID);\n'),
        (b"bool AudSystem::startLevelSound(JAISoundID soundID, JAISoundHandle* pHandle, const TVec3f* pPos) {\n",
         b'bool AudSystem::startLevelSound(JAISoundID soundID, JAISoundHandle* pHandle, const TVec3f* pPos) {\n'
         b'    std::fprintf(stderr,"[audio-se] level 0x%08x\\n",(unsigned)(u32)soundID);\n'),
    ],
}

# Mesure A/B : temps d'audio.raw a chaque son, musique coupable, sons de Mario bloquables.
_STAMP = (b'#include <sys/stat.h>\n'
          b'static long audRawSize(){static const char* p=std::getenv("SDL_AUDIO_DISK_OUTPUT_FILE");struct stat s;return p&&!stat(p,&s)?(long)s.st_size:-1;}\n')
PATCHES["AudSystem"]["prefix"] = AUDLOG + _STAMP
_block = (b'    { unsigned g=((u32)soundID>>16)&0xFF; static const bool bm=std::getenv("PETARI_AUDIO_BLOCK_MARIO")!=nullptr;'
          b' static const bool tr=std::getenv("PETARI_AUDIO_TRACE")!=nullptr; if(tr)std::fprintf(stderr,"[audio-se] %%s 0x%%08x rawsize=%%ld\\n","%s",(unsigned)(u32)soundID,audRawSize());'
          b' if(bm&&(u32)soundID<0x01000000u&&(g==1||g==2))return false; }\n')
PATCHES["AudSystem"]["edits"][0] = (PATCHES["AudSystem"]["edits"][0][0],
    b"bool AudSystem::startSound(JAISoundID soundID, JAISoundHandle* pHandle, const TVec3f* pPos) {\n" + _block % b"start")
PATCHES["AudSystem"]["edits"][1] = (PATCHES["AudSystem"]["edits"][1][0],
    b"bool AudSystem::startLevelSound(JAISoundID soundID, JAISoundHandle* pHandle, const TVec3f* pPos) {\n" + _block % b"level")
PATCHES["SoundUtil"]["edits"][0] = (PATCHES["SoundUtil"]["edits"][0][0],
    PATCHES["SoundUtil"]["edits"][0][1] + b'        if(std::getenv("PETARI_AUDIO_NO_BGM"))return nullptr;\n')
