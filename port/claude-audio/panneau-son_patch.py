# panneau-son (11 novembre) : sons du panneau de la carte au vaisseau (WorldMapAccessPanel). A brancher apres lettre-son.
# Partie de Nicolas sur c206 (claude-run/partie-v1-20261111-182432) : quand Mario monte sur le panneau, le port joue
# « SE_OJ_WORLD_MAP_PANEL_ON », qui n'existe pas dans G2 : « [sound] missing sound ... operation skipped ». Aucun son.
# G2 (DOL, Ghidra, startActionSound 0x80008390 ; feuille ActionSound, ObjName WorldMapAccessPanel) :
#  - attente (0x8032CCE0) : Mario monte -> RideOnTrg = SE_OJ_M_SHIP_ENGINE_SWITCH_RIDE ;
#  - allume (0x8032CD50) : Mario descend 10 images -> RideOff = SE_OJ_M_SHIP_ENGINE_SWITCH_OFF ; sans interrupteur A seulement :
#    EngineStarting a chaque image et Activate au depart de la demo (le panneau du vaisseau a l'interrupteur A 22 : non joues) ;
#  - demo vers la carte (0x8032CEA0) : startAction « Access » (ligne TriggerType 1 SE_OJ_M_SHIP_ENGINE_SWITCH_ON) a la premiere
#    image, et EngineStarting (son de niveau SE_OJ_LV_M_SHIP_ENGINE_START_UP) a chaque image avant l'image 30.
# Les sons passent par le lecteur ActionSound du port (AudG2Action) : le panneau rejoint sa liste.
PATCHES["AudG2Action"]["edits"].append((b'"Peach", "PeachShootingStar",',
    b'"Peach", "PeachShootingStar", "WorldMapAccessPanel",'))  # ancre hors de celle de claude-village/tuyau
# TriggerType 1 de la feuille ActionSound (55 lignes : Kuribo FlatDown, BlowDown, Break...) : son joue au depart de l'action
# (MR::startAction). Le lecteur du port ne jouait que -1 (declencheur nomme) et 0 (bck). Nouvelle entree AudG2ActionStart.
PATCHES["AudG2Action"]["edits"].append((b'bool AudG2ActionSound(const LiveActor* a, const char* trigger) {\n',
    b'bool AudG2ActionStart(const LiveActor* a, const char* action) {  // panneau-son : lignes TriggerType 1\n'
    b'    auto l = sLive.find(a);\n'
    b'    if (l == sLive.end() || !action) return false;\n'
    b'    bool hit = false;\n'
    b'    for (const Row& r : l->second.key->rows) if (r.tt == 1 && r.trigger == action) { play(a, r); hit = true; }\n'
    b'    return hit;\n'
    b'}\n'
    b'bool AudG2ActionSound(const LiveActor* a, const char* trigger) {\n'))
PATCHES["WorldMapAccessPanel"]["edits"] += [
    (b'#include "Game/Util/MathUtil.hpp"\n',
     b'#include "Game/Util/MathUtil.hpp"\nbool AudG2ActionSound(const LiveActor*, const char*);\nbool AudG2ActionStart(const LiveActor*, const char*);\n'),
    (b'        MR::startSound(this, "SE_OJ_WORLD_MAP_PANEL_ON", -1, -1);\n',
     b'        const bool son = AudG2ActionSound(this, "RideOnTrg");  // panneau-son : 0x8032CCE0\n'
     b'        std::fprintf(stderr, "[audio-panneau] RideOnTrg %s\\n", son ? "joue" : "sans ligne");\n'),
    (b'        std::fprintf(stderr, "[v1-panneau] Mario descend\\n");\n',
     b'        AudG2ActionSound(this, "RideOff");  // panneau-son : 0x8032CD50\n'
     b'        std::fprintf(stderr, "[v1-panneau] Mario descend\\n");\n'),
    (b'    if (MR::isStep(this, cWipeFrame)) MR::closeSystemWipeCircle(-1);\n',
     b'    if (MR::isFirstStep(this)) {  // panneau-son : startAction Access (0x8032CEA0)\n'
     b'        const bool son = AudG2ActionStart(this, "Access");  // SE_OJ_M_SHIP_ENGINE_SWITCH_ON\n'
     b'        std::fprintf(stderr, "[audio-panneau] action Access %s\\n", son ? "joue" : "sans ligne");\n'
     b'    }\n'
     b'    if (getNerveStep() < cRequestFrame) AudG2ActionSound(this, "EngineStarting");  // panneau-son : avant l\'image 30\n'
     b'    if (MR::isStep(this, cWipeFrame)) MR::closeSystemWipeCircle(-1);\n'),
]
# Onde de SE_OJ_M_SHIP_ENGINE_SWITCH_RIDE (banque 78, prog 104 ; jeu 57, groupe 15) non prechargee : sons9 la chargeait a la
# demande au moment de la note, perdue (« [audio-ondes] demande banque 78 prog 104 », runs pn1 et pn2). Meme cas que lettre-son :
# l'instrument rejoint la liste de AudG2LoadWaves, apres celui de la lettre.
PATCHES["AudSceneMgr"]["edits"].append((b"{115, 0}};", b"{115, 0}, {78, 104}};"))
