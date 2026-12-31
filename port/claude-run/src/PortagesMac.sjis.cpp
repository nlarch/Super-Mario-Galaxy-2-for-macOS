#include <cstdio>
class LiveActor;
bool AudG2ActionSound(const LiveActor*, const char*);
// Fonctions G2 appelées par les portages et absentes du code G1 lancé sur Mac.
// Ce ne sont pas des copies du jeu : équivalents Mac, à remplacer quand leur sujet sera porté.
// Vide = effet G2 non lu ou sans objet sur Mac pour l'instant.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/NameObj/NameObj.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/LightUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SequenceUtil.hpp"
#include "Game/Util/SoundUtil.hpp"

void fn_80024F50() {}
void fn_8005BBE0(bool) {}
void fn_8007AB30(s32) {}
void fn_802654A0() {}
bool fn_804D7EE0() { return false; }

s32 fn_802DEFF0(const NameObj* pNameObj, s32 id, bool* pIsGot) {
    if (pIsGot != nullptr) {
        *pIsGot = MR::hasPowerStarInCurrentStageWithDeclarer(pNameObj->mName, id);
    }

    return MR::isPowerStarGreenInCurrentStageWithDeclarer(pNameObj->mName, id) ? 2 : 0;
}

s32 fn_802DF0C0(bool* pIsGot) {
    if (pIsGot != nullptr) {
        *pIsGot = MR::hasPowerStarAtResultSequence();
    }

    return MR::isPowerStarGreenAtResultSequence() ? 2 : 0;
}

namespace GameSequenceFunction {
    void setClearedPowerStarNum(s32 id) { MR::sendStageResultSequenceParam(id); }
}

namespace MR {
    s32 getPlayerLife() { return MR::isPlayerDead() ? 0 : 1; }
    void startActionSound(const LiveActor* pActor, const char* pTrigger, s32, s32, s32) { AudG2ActionSound(pActor, pTrigger); }
    void requestPointLight(const LiveActor* pActor, TVec3f pos, Color8 color, f32 a, f32, s32 b) { MR::requestPointLight(pActor, pos, color, a, b); }
    void startStarGetJingle() { MR::startSystemSE("SE_SY_STAR_GET_JINGLE", -1, -1); std::fprintf(stderr, "[audio-v1] SE_SY_STAR_GET_JINGLE\n"); }
    void startGrandStarGetJingle() { MR::startSystemSE("SE_SY_GRAND_STAR_GET_JINGLE", -1, -1); }
    bool isStageScoreAttack() { return false; }
    bool isSupportPlayActive() { return false; }
    void startStarChanceBGM2(bool) {}
    bool isStagePlayStarChance(s32) { return false; }
    bool isCurrentRushItemDrill() { return false; }
    bool isPlayerElementModeYoshi() { return false; }
    bool isPowerStarBronzeInCurrentStage(s32) { return false; }
    bool startAnimCameraTargetSelf(const LiveActor* pActor, const ActorCameraInfo* pInfo, const char* pName, s32 a, bool, f32 b) {
        MR::startAnimCameraTargetSelf(pActor, pInfo, pName, a, b);
        return true;
    }
}
