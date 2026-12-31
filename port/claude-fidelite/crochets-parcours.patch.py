# Crochets de test du parcours (mode diagnostic). À exécuter depuis patches.py, après objets.patch.py et reprise.patch.py :
#   exec(open(str(BASE/"claude-fidelite/crochets-parcours.patch.py"), encoding="utf-8").read())
# PETARI_DIAG_MORT=TICK : à l'image TICK, Mario meurt par le vrai chemin du jeu (MR::forceKillPlayerByAbyss), sans téléportation.
PATCHES["NativeMarioFixture"]["prefix"] = PATCHES["NativeMarioFixture"]["prefix"].replace(
    b"static void diagTeleport(unsigned long long tick){\n",
    b"static void diagTeleport(unsigned long long tick){\n"
    b'    if(const char* k=std::getenv("PETARI_DIAG_MORT")){static bool done=false;if(!done&&tick==std::strtoull(k,nullptr,10)){done=true;'
    b'std::fprintf(stderr,"[diag-mort] forceKillPlayerByAbyss, image %llu\\n",tick);MR::forceKillPlayerByAbyss();}}\n', 1)
# PETARI_DIAG_CRISTAL=1 : un CrystalCageOpa reçoit le vrai message de rotation quand Mario est à moins de 700 unités
# (essai toutes les 120 images d'attente) : le bloc ne se brise plus pendant le vol d'introduction, avant l'arrivée de Mario.
PATCHES["CrystalCageOpa"]["prefix"] = b"#include <cstdlib>\n" + PATCHES["CrystalCageOpa"].get("prefix", b"")
PATCHES["CrystalCageOpa"]["edits"].append((
    b"void CrystalCageOpa::exeWait() {\n",
    b"void CrystalCageOpa::exeWait() {\n"
    b'    static const bool autoTestOn = std::getenv("PETARI_DIAG_CRISTAL") != nullptr;\n'
    b"    if (autoTestOn && getNerveStep() % 120 == 119 && mPosition.distance(*MR::getPlayerPos()) < 700.0f) {\n"
    b'        const bool done = receiveMsgPlayerAttack(ACTMES_PLAYER_PUNCH, getSensor("Body"), getSensor("Hit"));\n'
    b'        std::fprintf(stderr, "[diag-crystal] auto coup, accepte=%d\\n", int(done));\n'
    b"    }\n"))

# PETARI_DIAG_A=N : appui simulé sur A (joueur 1, 6 images toutes les N images ; N <= 6 ou « 1 » : 90) : lance et fait avancer les dialogues du Tico sans manette réelle.
PATCHES["WPadButton"]["edits"].append((
    b"    mRepeat = mTrigger;\n",
    b'    if(mPad->mChannel==0&&std::getenv("PETARI_DIAG_A")){static unsigned fa=0;static const unsigned per=[]{unsigned n=unsigned(std::atoi(std::getenv("PETARI_DIAG_A")));return n>6?n:90u;}();++fa;if(fa%per<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;'
    b'if(fa%per==0)mTrigger|=WPAD_BUTTON_A;if(fa%per==6)mRelease|=WPAD_BUTTON_A;}\n'
    b"    mRepeat = mTrigger;\n"))

# PETARI_DIAG_TOUPIE=N : coup de toupie simulé toutes les N images (N >= 30, sinon 240) : le geste de secousse est remplacé par un
# verrou de secousse d'une image dans WPadHVSwing::update, donc Mario lance son VRAI coup de toupie et les blocs reçoivent le vrai message.
PATCHES["WPadHVSwing"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/System/WPadHVSwing.cpp",
    "object": "WPadHVSwing.cpp.o",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b"    mIsTriggerSwing = false;\n    if (mSwingLatchedFrames == 1) {\n",
         b"    mIsTriggerSwing = false;\n"
         b'    if (std::getenv("PETARI_DIAG_TOUPIE")) { static unsigned ft = 0; static const unsigned per = []{ unsigned n = unsigned(std::atoi(std::getenv("PETARI_DIAG_TOUPIE"))); return n >= 30 ? n : 240u; }(); if (++ft % per == 0) mSwingLatchedFrames = 1; }\n'
         b"    if (mSwingLatchedFrames == 1) {\n"),
    ],
}
