# Sons du parcours, retour de Nicolas sur c167 : musique apres le teleporteur, bris des blocs de glace opaques.
# 1. Musique : le jeu garde la musique en cours au depart du teleporteur (0x802D8D10 : isPlayingStageBgm, puis son nom
#    et son etat dans le porteur) et la relance quand Mario revient (0x802D91E0 : startStageBGM, setStageBGMState).
#    Le port l'arretait sans jamais la relancer. L'etat des pistes (setStageBGMState) n'est pas repris ici.
#    On garde l'identifiant demande (0x0101001c, musique multiple) : AudBgm::getSoundID ne rend que sa partie flux
#    (0x0200001c), et la relancer seule ne rejoue pas la sequence (mesure du 3 novembre, son4/r-s1).
PATCHES["SoundUtil"]["edits"] += [
    (b'    JAISoundHandle* startStageBGM(const char* pName, bool param2) {\n',
     b'    static u32 sG2LastStageBgm = 0;\n\n    JAISoundHandle* startStageBGM(const char* pName, bool param2) {\n'),
    (b'        return AudWrap::startStageBgm(id, param2);\n',
     b'        sG2LastStageBgm = (u32)id;\n        return AudWrap::startStageBgm(id, param2);\n'),
    (b'        JAISoundHandle* pSoundHandle = AudWrap::startStageBgm(id, false);\n',
     b'        sG2LastStageBgm = (u32)id;\n        JAISoundHandle* pSoundHandle = AudWrap::startStageBgm(id, false);\n'),
]
PATCHES["SoundUtil"]["edits"].append((b'    bool isPlayingStageBgmID(u32 id) {\n',
    b'    unsigned int g2StageBgmId() {\n'
    b'        AudBgm* pStageBgm = AudWrap::getStageBgm();\n'
    b'        return (pStageBgm != nullptr && !pStageBgm->isStopping()) ? (unsigned int)sG2LastStageBgm : 0;\n'
    b'    }\n\n'
    b'    void g2RestartStageBgm(unsigned int id) {\n'
    b'        JAISoundID sid((u32)id);\n'
    b'        AudWrap::startStageBgm(sid, false);\n'
    b'    }\n\n'
    b'    bool isPlayingStageBgmID(u32 id) {\n'))
_P = PATCHES["PetitPorter"]
_P["prefix"] = _P.get("prefix", b"") + b"namespace MR { unsigned int g2StageBgmId(); void g2RestartStageBgm(unsigned int); }\nstatic unsigned int sG2PorterBgm = 0;\n"
_P["edits"] += [
    (b'        AudG2ActionSound(this, "WarpStart");\n        MR::stopStageBGM(0);\n',
     b'        AudG2ActionSound(this, "WarpStart");\n        sG2PorterBgm = MR::g2StageBgmId();\n        MR::stopStageBGM(0);\n'),
    (b'        MR::startAction(this, "Return");\n        MR::showPlayer();\n',
     b'        MR::startAction(this, "Return");\n        MR::showPlayer();\n'
     b'        if (sG2PorterBgm != 0) {\n'
     b'            std::fprintf(stderr, "[audio-bgm] PetitPorter reprise 0x%08x\\n", sG2PorterBgm);\n'
     b'            MR::g2RestartStageBgm(sG2PorterBgm);\n'
     b'            sG2PorterBgm = 0;\n'
     b'        }\n'),
]
# 2. Blocs de glace opaques (CrystalCageOpa, sans Star Bits ou avec) : le son vient d'ActionSound, ligne du modele de bris
#    (CrystalCageOpaBreak / Break : SE_OJ_CRYSTL_CAGE_NT_BREAK ; CrystalCageOpaLLBreak : SE_OJ_CRYSTL_CAGE_L_NT_BREAK),
#    au lancement de l'action Break. Le port ne le jouait pas. Joue ici sur le bloc lui-meme, qui a son objet son.
PATCHES["CrystalCageOpa"]["edits"].append((b'        mBreakModel->appear();\n        MR::startAction(mBreakModel, "Break");\n',
    b'        mBreakModel->appear();\n        MR::startAction(mBreakModel, "Break");\n'
    b'        MR::startSound(this, MR::isEqualString(mObjName, "CrystalCageOpaLL") ? "SE_OJ_CRYSTL_CAGE_L_NT_BREAK" : "SE_OJ_CRYSTL_CAGE_NT_BREAK");\n'))
# Ondes de ces sons : S_K_IRON_CAGE et S_K_GLASS_BREAK (jeu 57, deja charge), MS_G_BREAK_GLASS (jeu 55, ajoute).
PATCHES["AudSceneMgr"]["edits"].append((b"    for (s32 ws : {19, 20, 57, 58, 59}) mgr->mSectionHeap->loadWaveArc(ws);\n",
    b"    for (s32 ws : {19, 20, 55, 57, 58, 59}) mgr->mSectionHeap->loadWaveArc(ws);\n"))
