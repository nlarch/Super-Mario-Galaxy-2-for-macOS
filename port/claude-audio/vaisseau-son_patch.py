# vaisseau-son (9 novembre) : musique de fond du vaisseau en V1, d'apres le DOL G2. A brancher apres audio (SoundUtil) et titre-son2.
# G2 : ScenarioBgmInfo.bcsv n'a pas de musique pour MarioFaceShipGalaxy (BgmIdName vide) ; startStageBGMFromStageName n'y lance donc
# rien. La musique vient de MR::startMarioFaceShipBGM (0x8001BDA0), appele par GameSequenceInGame : avec 1 a la premiere image de la
# demo de depart du vaisseau (fn_804B5AD0 ; demos « depuis l'ecran des fichiers », « depuis la carte du monde », « depuis la salle de
# changement », et les autres dont « スター１個目直後のゲームスタート », depart juste apres la premiere etoile) et a la fin de demo
# (fn_804B5340) ; avec 0 au retour d'un niveau avec resultat (fn_804B4990). Regle de 0x8001BDA0, k = argument :
#   fin du jeu (hasStageResultSequence et isClearedGrandStarVsKoopaLv3GalaxyFirstTime) -> k = 0 ;
#   sinon grandes etoiles >= 4 -> 4, >= 2 -> 3, sinon etoiles > 1 -> 2 (k inchange sinon) ;
#   1 MBGM_SMG2_GALAXY_INTER, 2 MBGM_SMG2_MARIO_SHIP01, 3 _SHIP02, 4 _SHIP03, chacune par startStageBGMIfNotPlaying (0x8001ACD0).
# Le port n'a ni la sequence G2 ni cet appel : le vaisseau restait muet (c192). On l'appelle ici avec k = 1, au demarrage de la scene
# du vaisseau en V1, la ou la table ne donne rien : c'est le chemin de la demo de depart. La fin du jeu n'existe pas en V1 (k = 0 omis).
# calcCurrentGrandStarNum (0x804D2710) : grandes etoiles 1 a 6 possedees (hasGrandStar).
PATCHES["SoundUtil"]["prefix"] = PATCHES["SoundUtil"].get("prefix", b"") + b'#include <cstdlib>\n#include <cstring>\n#include "Game/System/GameDataFunction.hpp"\n'
PATCHES["SoundUtil"]["edits"].append((
    b"    JAISoundHandle* startStageBGMFromStageName(const char* pSceneName, const char* pStageName, s32 scenarioNo) {\n",
    b"    JAISoundHandle* startStageBGM(const char*, bool);\n"
    b"    bool isPlayingStageBgmName(const char*);\n"
    b"    static JAISoundHandle* v1StartMarioFaceShipBGM(int k) {\n"
    b"        int grandes = 0;\n"
    b"        for (int i = 1; i < 7; i++) if (GameDataFunction::hasGrandStar(i)) grandes++;\n"
    b"        const int etoiles = GameDataFunction::calcCurrentPowerStarNum();\n"
    b"        if (grandes >= 4) k = 4; else if (grandes >= 2) k = 3; else if (etoiles > 1) k = 2;\n"
    b"        static const char* const cNoms[] = {nullptr, \"MBGM_SMG2_GALAXY_INTER\", \"MBGM_SMG2_MARIO_SHIP01\", \"MBGM_SMG2_MARIO_SHIP02\", \"MBGM_SMG2_MARIO_SHIP03\"};\n"
    b"        const char* nom = k >= 1 && k <= 4 ? cNoms[k] : nullptr;\n"
    b"        const bool deja = nom && isPlayingStageBgmName(nom);\n"
    b"        JAISoundHandle* h = nom && !deja ? startStageBGM(nom, false) : nullptr;\n"
    b"        std::fprintf(stderr, \"[audio-v1] vaisseau etoiles=%d grandes=%d musique=%s deja=%d\\n\", etoiles, grandes, nom ? nom : \"aucune\", int(deja));\n"
    b"        return h;\n"
    b"    }\n\n"
    b"    JAISoundHandle* startStageBGMFromStageName(const char* pSceneName, const char* pStageName, s32 scenarioNo) {\n"))
PATCHES["SoundUtil"]["edits"].append((
    b'        std::fprintf(stderr,"[audio-bgm] fromStage scene=%s stage=%s scenario=%d id=0x%08x\\n",pSceneName,pStageName,(int)scenarioNo,(unsigned)(u32)id);\n',
    b'        std::fprintf(stderr,"[audio-bgm] fromStage scene=%s stage=%s scenario=%d id=0x%08x\\n",pSceneName,pStageName,(int)scenarioNo,(unsigned)(u32)id);\n'
    b'        if (std::getenv("PETARI_V1") && id.isAnonymous() && pStageName && !std::strcmp(pStageName, "MarioFaceShipGalaxy")) return v1StartMarioFaceShipBGM(1);\n'))
