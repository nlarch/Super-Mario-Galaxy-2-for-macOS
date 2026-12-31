# Chantier 4 : Tico porté depuis le DOL. À exécuter dans patches.py juste avant `def main()`, après les autres patchs.
#   exec(compile(open(BASE / "claude-tico/tico.patch.py").read(), "tico.patch.py", "exec"))
# Recopier d'abord claude-tico/tico/ (Tico.src.cpp, Game/NPC/Tico.hpp) dans RUN/tico/. Testé sur la base c156 avec messages.patch.py (build tf1).
# Remplace toute l'unité G1 Tico et rend tico_rail.inc inutile.
PATCHES["Tico"] = {
    "source": RUN / "tico/Tico.src.cpp",
    "object": "Tico.cpp.o",
    "edits": [],
}

# Essai sans manette : PETARI_DIAG_TICO_A=N appuie sur A 6 images toutes les N images, joueur 1.
PATCHES["WPadButton"]["edits"].append((
    b"    mRepeat = mTrigger;\n",
    b"    if(mPad->mChannel==0&&std::getenv(\"PETARI_DIAG_TICO_A\")){static unsigned frameA=0;const unsigned periodA=unsigned(std::atoi(std::getenv(\"PETARI_DIAG_TICO_A\")));++frameA;const unsigned phase=frameA%periodA;if(phase<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;if(phase==0)mTrigger|=WPAD_BUTTON_A;if(phase==6)mRelease|=WPAD_BUTTON_A;}\n"
    b"    mRepeat = mTrigger;\n"))

# Essai sans manette du Tico 206 : PETARI_DIAG_TICO_CAGE=1 brise la grande cage dès que Mario est proche.
PATCHES["CrystalCageOpa"]["edits"] = PATCHES["CrystalCageOpa"].get("edits", []) + [(
    b"void CrystalCageOpa::exeWait() {\n",
    b"void CrystalCageOpa::exeWait() {\n"
    b"    if (std::getenv(\"PETARI_DIAG_TICO_CAGE\") && __fabsf(mPosition.x + 25890.0f) < 200.0f && __fabsf(mPosition.z + 20340.0f) < 200.0f && MR::isNearPlayer(this, 1500.0f)) { std::fprintf(stderr, \"[diag-tico] cage brisee\\n\"); setNerve(&NrvCrystalCageOpa::CrystalCageOpaNrvBreak::sInstance); return; }\n")]
PATCHES["CrystalCageOpa"]["prefix"] = b"#include <cstdlib>\n" + PATCHES["CrystalCageOpa"].get("prefix", b"")
