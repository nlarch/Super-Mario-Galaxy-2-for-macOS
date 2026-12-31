# voix-son (11 novembre) : prologue de c208, retour de Nicolas (claude-run/partie-v1-20261111-233453).
# 1. « Bruits de pas pendant les scenes » : dans MeetKoopa, l'atterrissage de Bowser (feuille ActionSound, DemoKoopa, bck
#    DemoMeetKoopa, SE_BV/BM_OP_D_KOOPA_LAND aux images 26 et 28) rejouait a chaque pause de la demo (7 fois au lieu d'une,
#    run pk0 sur c208). Le lecteur AudG2ActionTick prenait toute image qui recule pour une boucle et rejouait les lignes deja
#    passees depuis l'image 0. Or pendant la pause, le port boucle l'animation sur la partie en cours (trace pk3 : 429 -> 190,
#    549 -> 430...) : seules les lignes a partir de l'image ou l'animation repart doivent pouvoir rejouer. Une animation qui
#    repart a l'image 0 ou 1 (page tournee TurnPageShort, meme nom a chaque page) rejoue toutes ses lignes, comme avant.
PATCHES["AudG2Action"]["edits"].append((b'    } else if (frame < s.last) {\n        s.last = -1.0f;   // boucle\n    }\n',
    b'    } else if (frame < s.last) {\n'
    b'        s.last = frame <= 1.0f ? -1.0f : frame - 1.0f;   // voix-son : reprise au debut de l\'animation, ou de la partie en boucle\n'
    b'    }\n'))
# 2. Volume des musiques : G2 lit AudioRes/Info/BgmParam.arc dans AudSceneMgr::loadStaticResource (0x80085230 -> 0x80089480) :
#    pour chaque ligne, SoundIdName -> identifiant ; si la ligne de la table des sons existe et que son type a le bit 0x40,
#    l'octet de volume (JAUSoundTableItem::mVolume, lu /255 par JAUStdSoundInfo) prend la colonne Volume. Le port ne le lisait pas.
PATCHES["AudG2Action"]["edits"].append((b'void AudG2ActionTick(LiveActor* a) {\n',
    b'#include "Game/AudioLib/AudWrap.hpp"\n'
    b'#include "Game/AudioLib/AudSoundNameConverter.hpp"\n'
    b'#include "JSystem/JAudio2/JAUSoundTable.hpp"\n'
    b'void AudG2LoadBgmParam() {  // voix-son : 0x80089480\n'
    b'    static bool fait = false;\n'
    b'    if (fait) return;\n'
    b'    fait = true;\n'
    b'    unsigned size; unsigned char* a = AudG2::readAll("/AudioRes/Info/BgmParam.arc", &size); AudG2::Table t;\n'
    b'    if (!a || !AudG2::findTable(a, "BgmParam.bcsv", &t)) { std::fprintf(stderr, "[audio-bgmparam] table absente\\n"); if (a) std::free(a); return; }\n'
    b'    JAUSoundTable* tab = JASGlobalInstance< JAUSoundTable >::getInstance();\n'
    b'    AudSoundNameConverter* cv = AudWrap::getSoundNameConverter();\n'
    b'    int n = 0;\n'
    b'    for (unsigned k = 0; tab && cv && k < t.rows; k++) {\n'
    b'        const char* nom = AudG2::getS(t, k, "SoundIdName");\n'
    b'        const int vol = AudG2::getInt(t, k, "Volume");\n'
    b'        if (!nom) continue;\n'
    b'        const JAISoundID id = cv->getSoundID(nom);\n'
    b'        JAUSoundTableItem* d = tab->getData(id);\n'
    b'        if (!d || !(tab->getTypeID(id) & 0x40)) continue;\n'
    b'        if (sTrace) std::fprintf(stderr, "[audio-bgmparam] %s 0x%08x %d -> %d\\n", nom, (unsigned)(u32)id, (int)d->mVolume, vol);\n'
    b'        d->mVolume = (u8)vol;\n'
    b'        n++;\n'
    b'    }\n'
    b'    std::fprintf(stderr, "[audio-bgmparam] %d musiques sur %u lignes\\n", n, t.rows);\n'
    b'    std::free(a);\n'
    b'}\n'
    b'void AudG2ActionTick(LiveActor* a) {\n'))
# G2 l'appelle dans AudSceneMgr::loadStaticResource, que le port n'appelle jamais : appel une seule fois avant la premiere musique.
PATCHES["AudBgmMgr"]["edits"] += [
    (b'JAISoundHandle* AudBgmMgr::start(s32 bgmIndex, u32 soundID, bool lock) {\n',
     b'void AudG2LoadBgmParam();\nJAISoundHandle* AudBgmMgr::start(s32 bgmIndex, u32 soundID, bool lock) {\n    AudG2LoadBgmParam();  // voix-son : 0x80085230 -> 0x80089480 dans G2\n'),
]
