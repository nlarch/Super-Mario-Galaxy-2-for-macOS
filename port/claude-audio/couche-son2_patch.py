# couche-son2 (11 novembre) : a brancher juste apres couche-son. Sons de niveau qui se taisent par intermittence.
# Mesure (diag19, 3 prologues paralleles sur c204) : le vent SE_AT_LV_GRASSWIND_WEAK a deux pistes filles qui jouent chacune une
# note tenue sur 1 canal. Dans 1 run sur 3, au moment ou le jeu rame, les deux filles passent a 0 canal en restant RUN ; le son
# reste attache, pas en arret : la note tenue a perdu son canal DSP et la sequence ne la rejoue jamais. Silence jusqu'a la fin.
# Correctif du port (suppose : la cause de la perte du canal n'est pas trouvee) : si la piste racine tourne et que toutes ses
# filles ont perdu leurs canaux apres en avoir eu, le son est libere puis relance. Trace [audio-couche] canal perdu.
PATCHES["AudG2Action"]["prefix"] = PATCHES["AudG2Action"].get("prefix", b"") + b'#include "JSystem/JAudio2/JAISe.hpp"\n#include "JSystem/JAudio2/JASTrack.hpp"\n'
PATCHES["AudG2Action"]["edits"].append((
    b'    if (h && h->isSoundAttached()) (*h)->updateLifeTime(4);\n}\n',
    b'    if (h && h->isSoundAttached()) (*h)->updateLifeTime(4);\n'
    b'    if (h && h->isSoundAttached()) {\n'
    b'        JAISe* se = h->operator->()->asSe(); JASTrack* t = se ? se->getTrack() : nullptr;\n'
    b'        int filles = 0, muettes = 0;\n'
    b'        for (u32 c = 0; t && c < JASTrack::MAX_CHILDREN; c++) { JASTrack* f = t->getChild(c); if (f && f->getStatus() == JASTrack::STATUS_RUN) { filles++; if (f->getChannelCount() == 0) muettes++; } }\n'
    b'        if (filles > 0 && muettes == filles) { if (s->canaux) {\n'
    b'            h->releaseSound(); s->obj->startLevelSoundParam(s->label, -1, -1); s->canaux = false;\n'
    b'            std::fprintf(stderr, "[audio-couche] canal perdu, relance %s rawsize=%ld\\n", s->label, rawSize()); } }\n'
    b'        else if (filles > 0) s->canaux = true;\n'
    b'    }\n'
    b'}\n'))
PATCHES["AudG2Action"]["edits"].append((b'struct V1Son {', b'struct V1Son { bool canaux;'))
