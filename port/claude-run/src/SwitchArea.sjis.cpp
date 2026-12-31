#ifdef PETARI_NATIVE
#include <cstdlib>
#include <cstdio>
#include "NativeCompositionAvatarPositionBoundary.hpp"
#include "NativeOriginalStageComposition.hpp"
#endif
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/AreaObj/SwitchArea.cpp"
#include "Game/AreaObj/SwitchArea.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"

namespace MR {
    void getJMapInfoArg4NoInit(const JMapInfoIter&, s32*);
    bool isCurrentRushItemDrill();
    void startSystemSE(const char*, s32, s32);
}

#ifdef PETARI_NATIVE
SwitchArea::SwitchArea(int formType, const char* pName) : AreaObj(formType, pName), mReadSoundType(-1), mIsReadSoundPlayed(false) {
}
#else
SwitchArea::SwitchArea(const char* pName) : AreaObj(pName), mReadSoundType(-1), mIsReadSoundPlayed(false) {
}
#endif

void SwitchArea::init(const JMapInfoIter& rIter) {
    AreaObj::init(rIter);
    MR::getJMapInfoArg4NoInit(rIter, &mReadSoundType);
    MR::connectToSceneAreaObj(this);
}

void SwitchArea::movement() {
#ifdef PETARI_NATIVE
    if (std::getenv("PETARI_DIAG_PLACEMENT")) { static int tick=0; if (tick++==600) { std::fprintf(stderr,"[diag-area0] args=%d,%d,%d valideA=%d\n",int(mObjArg0),int(mObjArg1),int(mObjArg2),int(isValidSwitchA())); } }
#endif
    if (!isUpdate()) {
        return;
    }

    bool isSwitchBReady = false;

    if (!isValidSwitchB() || isOnSwitchB()) {
        isSwitchBReady = true;
    }

#ifdef PETARI_NATIVE
    // Source getPlayerPos may select Rock rush. Validate the real current position domain on this branch, never at init.
    if (isSwitchBReady && NativeOriginalStageComposition::requested())
        NativeCompositionAvatarBoundary::requireDirectMarioPosition();

    if (std::getenv("PETARI_DIAG_PLACEMENT")) { static int seen=0; if (isInVolume(*MR::getPlayerPos()) && seen++<40) std::fprintf(stderr,"[diag-area] args=%d,%d,%d switchB=%d sol=%d\n",int(mObjArg0),int(mObjArg1),int(mObjArg2),int(isValidSwitchB()),int(MR::isOnGroundPlayer())); }
#endif
    if (isSwitchBReady && isInVolume(*MR::getPlayerPos())) {
        if (mObjArg1 == -1) {
            onSwitchA();
        } else {
            offSwitchA();
        }

        if (mObjArg0 == 1) {
            mIsValid = false;
        }
    } else if (mObjArg0 == 0) {
        offSwitchA();
    }
}

const char* SwitchArea::getManagerName() const {
    return "SwitchArea";
}

void SwitchArea::onSwitchA() {
    if (std::getenv("PETARI_DIAG_PLACEMENT") && !isOnSwitchA()) std::fprintf(stderr, "[diag-switcharea] A allume args=%d,%d,%d,%d,%d mario=%.0f,%.0f,%.0f\n", int(mObjArg0), int(mObjArg1), int(mObjArg2), int(mObjArg4), int(mObjArg5), MR::getPlayerPos()->x, MR::getPlayerPos()->y, MR::getPlayerPos()->z);
    AreaObj::onSwitchA();

    if (!mIsReadSoundPlayed) {
        switch (mReadSoundType) {
        case 0:
            MR::startSystemSE("SE_SY_READ_RIDDLE_S", -1, -1);
            break;
        case 1:
            MR::startSystemSE("SE_SY_READ_RIDDLE_SS", -1, -1);
            break;
        }

        mIsReadSoundPlayed = true;
    }
}

bool SwitchArea::isUpdate() const {
    if (mObjArg2 != -1 && !MR::isOnGroundPlayer()) {
        return false;
    }

    if (!checkPlayerDrillRush()) {
        return false;
    }

    if (mObjArg0 == 0) {
        return true;
    }

    if (mObjArg1 == -1) {
        return !isOnSwitchA();
    }

    return isOnSwitchA();
}

bool SwitchArea::checkPlayerDrillRush() const {
    if (mObjArg5 == 0) {
        return MR::isCurrentRushItemDrill();
    }

    return true;
}
