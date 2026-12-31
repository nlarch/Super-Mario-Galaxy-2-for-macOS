# sons9 : ondes du niveau chargees groupe par groupe, comme G2. A brancher apres sons8.
# sons3 a sons7 chargeaient en entier les jeux 19, 20, 26, 51, 55, 57, 58 et 59 (32 groupes chacun pour 57 a 59). Le tas des
# ondes (0xE00000 dans le port ; 0xDB0000 dans G2, init_JAS_JAI 0x80077560) se remplit et les derniers groupes ne se chargent pas :
# mesure diag15, JINARI_GENERAL (banque 79, prog 70) demande l'onde 53, declaree dans les groupes 9 et 12 du jeu 58, non charges.
# G2 (FUN_800879a0 -> FUN_80088160, FUN_80087a90) : pour chaque (banque, programme) d'un son, il rassemble les ondes de
# l'instrument, cherche du dernier groupe au premier un groupe du jeu de la banque qui les contient toutes, et ne charge que lui
# (groupe 0 ou aucun : groupes 1 a n-1, ou 0 s'il est seul). Les instruments sont ceux de data/wave-need.json pour ces jeux.
# Avec la musique du niveau, le tas restait plein : le jeu 48 (musique du titre, 3,26 Mo) chargé a l'ecran de fichiers n'etait
# jamais libere. Dans G2 il appartient a la scene de l'ecran de fichiers ; il est libere ici a l'entree du niveau.
PATCHES["AudSceneMgr"]["prefix"] = PATCHES["AudSceneMgr"].get("prefix", b"") + (b'#include <cstdio>\n#include <cstdlib>\n'
    b'#include "JSystem/JAudio2/JAUSectionHeap.hpp"\n#include "JSystem/JAudio2/JASBasicWaveBank.hpp"\n'
    b'#include "JSystem/JAudio2/JASTrack.hpp"\n#include "JSystem/JAudio2/JASBank.hpp"\n#include "JSystem/JAudio2/JASBasicInst.hpp"\n')
PATCHES["AudSceneMgr"]["edits"].append((b"void AudG2LoadWaves(AudSceneMgr* mgr) {\n    for (s32 ws : {19, 20, 26, 51, 55, 57, 58, 59}) mgr->mSectionHeap->loadWaveArc(ws);\n",
    b"int AudG2LoadInstWaves(AudSceneMgr* mgr, u32 numBanque, u32 prog, const char* pourquoi) {\n"
    b"    JASBank* bank = JASTrack::sDefaultBankTable.getBank(numBanque);\n"
    b"    if (!mgr || !mgr->mSectionHeap || !bank || !bank->getWaveBank()) return -1;\n"
    b"    static u32 ondes[2048]; int n = 0;\n"
    b"    for (int k = 0; k < 128; k++) for (int v = 0; v < 128; v++) {\n"
    b"        JASInstParam pr;\n"
    b"        if (!bank->getInstParam(prog, k, v, &pr)) continue;\n"
    b"        bool deja = false; for (int i = 0; i < n; i++) deja |= ondes[i] == (u32)pr._18;\n"
    b"        if (!deja && n < 2048) ondes[n++] = pr._18;\n"
    b"    }\n"
    b"    int ws = -1;\n"
    b"    for (int i = 0; i < 255; i++) if (mgr->mSectionHeap->getWaveBankTable().getWaveBank(i) == bank->getWaveBank()) { ws = i; break; }\n"
    b"    JASBasicWaveBank* wb = (JASBasicWaveBank*)bank->getWaveBank();\n"
    b"    const int nb = (int)wb->mGroupCount;\n"
    b"    int g = 0;\n"
    b"    if (nb > 1) {\n"
    b"        for (g = nb - 1; g >= 0; g--) {\n"
    b"            JASBasicWaveBank::TWaveGroup* gr = wb->getWaveGroup(g); int i = 0;\n"
    b"            for (; i < n; i++) { u32 w = 0; for (; w < gr->getWaveCount(); w++) if (gr->getWaveID(w) == ondes[i]) break; if (w == gr->getWaveCount()) break; }\n"
    b"            if (i == n) break;\n"
    b"        }\n"
    b"    }\n"
    b"    int charges = 0;\n"
    b"    if (g < 1) { if (nb < 2) charges += wb->getWaveGroup(0)->load(nullptr); else for (int a = 1; a < nb; a++) charges += wb->getWaveGroup(a)->load(nullptr); }\n"
    b"    else charges += wb->getWaveGroup(g)->load(nullptr);\n"
    b"    if (std::getenv(\"PETARI_AUDIO_TRACE\") || pourquoi[0] == 'd') std::fprintf(stderr, \"[audio-ondes] %s banque %u prog %u : %d ondes, jeu %d, groupe %d/%d, %d chargement(s)\\n\", pourquoi, numBanque, prog, n, ws, g, nb, charges);\n"
    b"    return g;\n"
    b"}\n\n"
    b"void AudG2LoadWaves(AudSceneMgr* mgr) {\n"
    b"    static const u16 instruments[][2] = {{75, 17}, {75, 21}, {75, 26}, {77, 17}, {77, 26}, {77, 33}, {77, 43}, {77, 64}, {77, 65}, {77, 76}, {78, 35}, {78, 45}, {78, 53}, {78, 60}, {78, 63}, {78, 71}, {78, 94}, {78, 100}, {78, 134}, {79, 28}, {79, 44}, {79, 66}, {79, 70}, {79, 89}, {79, 92}, {79, 102}, {79, 137}, {83, 7}, {83, 8}, {83, 9}, {83, 10}, {84, 0}, {84, 4}, {88, 6}, {125, 1}, {125, 2}, {125, 4}, {125, 5}, {125, 7}, {125, 11}, {125, 13}, {125, 16}, {125, 29}};\n"
    b"    if (mgr && mgr->mSectionHeap) {\n"
    b"        JASBasicWaveBank* titre = (JASBasicWaveBank*)mgr->mSectionHeap->getWaveBankTable().getWaveBank(48);\n"
    b"        int liberes = 0;\n"
    b"        for (u32 a = 0; titre && a < titre->mGroupCount; a++) { JASBasicWaveBank::TWaveGroup* g = titre->getWaveGroup(a); if (g && g->getStatus() != 0) liberes += g->erase(); }\n"
    b"        if (std::getenv(\"PETARI_AUDIO_TRACE\")) std::fprintf(stderr, \"[audio-ondes] jeu 48 (musique du titre) libere : %d groupe(s)\\n\", liberes);\n"
    b"    }\n"
    b"    for (const auto& ip : instruments) AudG2LoadInstWaves(mgr, ip[0], ip[1], \"niveau\");\n"
    b"    if (std::getenv(\"PETARI_AUDIO_TRACE\") && mgr && mgr->mSectionHeap) {\n"
    b"        u32 total = 0;\n"
    b"        for (int i = 0; i < 255; i++) {\n"
    b"            JASBasicWaveBank* wb = (JASBasicWaveBank*)mgr->mSectionHeap->getWaveBankTable().getWaveBank(i);\n"
    b"            if (!wb) continue;\n"
    b"            u32 n = 0, octets = 0;\n"
    b"            for (u32 a = 0; a < wb->mGroupCount; a++) { JASBasicWaveBank::TWaveGroup* g = wb->getWaveGroup(a); if (g && g->getStatus() != 0) { n++; octets += g->getFileSize(); } }\n"
    b"            total += octets;\n"
    b"            if (n) std::fprintf(stderr, \"[audio-ondes] tas : jeu %d, %u/%u groupes, %u octets\\n\", i, n, (unsigned)wb->mGroupCount, octets);\n"
    b"        }\n"
    b"        std::fprintf(stderr, \"[audio-ondes] tas : total %u octets\\n\", total);\n"
    b"    }\n"))
# Reprise a la demande : une note dont l'onde n'est pas declaree charge le groupe G2 de son instrument (une fois par instrument).
PATCHES["OverwriteJAudio"] = {"source": LEG / "Game/AudioLib/OverwriteJAudio.cpp", "object": "OverwriteJAudio.cpp.o",
    "prefix": b'#include "Game/AudioLib/AudWrap.hpp"\nclass AudSceneMgr;\nint AudG2LoadInstWaves(AudSceneMgr*, u32, u32, const char*);\n',
    "edits": [(
     b"    if (channel == nullptr) {\n        if (AudUtil::isProperCurrentStageOrAudioDebugMode()) {\n",
     b"    if (channel == nullptr && bank && bank->getWaveBank()) {\n"
     b"        JASInstParam pr;\n"
     b"        if (bank->getInstParam(mProgNumber, JSULoByte(pitch), JSULoByte(velocity), &pr) && !bank->getWaveBank()->getWaveHandle(pr._18)) {\n"
     b"            static u32 faits[256]; static int nf = 0; const u32 cle = (u32)mBankNumber << 16 | mProgNumber; bool deja = false;\n"
     b"            for (int i = 0; i < nf; i++) deja |= faits[i] == cle;\n"
     b"            if (!deja && nf < 256) { faits[nf++] = cle; AudG2LoadInstWaves(AudWrap::getSceneMgr(), mBankNumber, mProgNumber, \"demande\"); }\n"
     b"        }\n"
     b"    }\n"
     b"    if (channel == nullptr) {\n        if (AudUtil::isProperCurrentStageOrAudioDebugMode()) {\n")]}
