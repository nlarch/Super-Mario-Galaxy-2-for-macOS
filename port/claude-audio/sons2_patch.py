# Sons du debrief c159, suite : mesure des effets musicaux (ME) et trace horodatee des sons ActionSound.
PATCHES["AudG2Action"]["edits"].append((b'            MR::startSystemSE(names[next++].c_str());\n',
    b'            if (names[next].compare(0, 3, "ME_") == 0) MR::startSystemME(names[next++].c_str()); else MR::startSystemSE(names[next++].c_str());\n'))
PATCHES["AudG2Action"]["edits"].append((b'    if (sTrace) std::fprintf(stderr, "[audio-action] %s %s\\n", r.trigger.c_str(), r.label.c_str());\n',
    b'    if (sTrace) std::fprintf(stderr, "[audio-action] %s %s rawsize=%ld\\n", r.trigger.c_str(), r.label.c_str(), rawSize());\n'))
# Pieces qui apparaissent (ennemis, cristaux) : l'effet musical ME_COIN_APPEAR_S ne sort pas dans le port
# (RMS 549 seul, contre 2949 pour SE_SY_COIN_APPEAR_S). On joue le son, ecart assume : pas de calage sur le rythme.
PATCHES["CoinHolder"]["edits"].append((b'        if (MR::hasME()) {\n            MR::startSystemME("ME_COIN_APPEAR_S");\n',
    b'        if (false && MR::hasME()) {\n            MR::startSystemME("ME_COIN_APPEAR_S");\n'))
