#include <cstdlib>
#include <cstdio>
#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/Screen/FileSelectInfo.cpp"
#include "Game/Screen/FileSelectInfo.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/NerveUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include <JSystem/J3DGraphAnimator/J3DAnimation.hpp>

namespace {
    static const f32 sDisappearAnimRate = 0.25f;
}  // namespace

namespace {
    NEW_NERVE(FileSelectInfoNrvAppear, FileSelectInfo, Appear);
    NEW_NERVE(FileSelectInfoNrvDisplay, FileSelectInfo, Display);
    NEW_NERVE(FileSelectInfoNrvDisappear, FileSelectInfo, Disappear);
}  // namespace

namespace FileSelectInfoSub {
    NEW_NERVE(SlideStateNrvNormalPos, SlideState, NormalPos);
    NEW_NERVE(SlideStateNrvSliding, SlideState, Sliding);
    NEW_NERVE(SlideStateNrvSlidePos, SlideState, SlidePos);
    NEW_NERVE(SlideStateNrvSlidingBack, SlideState, SlidingBack);
}  // namespace FileSelectInfoSub

namespace FileSelectInfoSub {
    NEW_NERVE(CharaStateNrvMario, CharaState, Mario);
    NEW_NERVE(CharaStateNrvToLuigi, CharaState, ToLuigi);
    NEW_NERVE(CharaStateNrvLuigi, CharaState, Luigi);
    NEW_NERVE(CharaStateNrvToMario, CharaState, ToMario);
}  // namespace FileSelectInfoSub

FileSelectInfo::FileSelectInfo(s32 nameBufferSize, const char* pName)
    : LayoutActor(pName, 1), mNumber(), mStarNum(), mStarPieceNum(), mNameBufferSize(nameBufferSize), mName(new PetariChar16[nameBufferSize]),
      mMissNum(-1), mIsSelectedMarioPrev(true), mIsSelectedMario(true), mIsViewNormalEnding(), mIsViewCompleteEnding() {
    mSlideState = new FileSelectInfoSub::SlideState(this);
    mCharaState = new FileSelectInfoSub::CharaState(this);

    MR::zeroMemory(mName, nameBufferSize * sizeof(PetariChar16));
}

void FileSelectInfo::init(const JMapInfoIter& rIter) {
    initLayoutManager("FileInfo", 3);
    MR::connectToSceneLayout(this);
    initNerve(GET_NERVE_ANON(FileSelectInfoNrvAppear));
}

void FileSelectInfo::appear() {
    f32 animFrame;

    if (!MR::isDead(this) && isNerve(GET_NERVE_ANON(FileSelectInfoNrvDisappear))) {
        animFrame = MR::getAnimFrame(this, 0);

        MR::startAnim(this, "Appear", 0);
        MR::setAnimFrame(this, animFrame, 0);
    } else {
        MR::startAnim(this, "Appear", 0);
    }

    setNerve(GET_NERVE_ANON(FileSelectInfoNrvAppear));
    LayoutActor::appear();
}

void FileSelectInfo::disappear() {
    f32 animFrame;

    if (!MR::isDead(this) && !isNerve(GET_NERVE_ANON(FileSelectInfoNrvDisappear))) {
        if (isNerve(GET_NERVE_ANON(FileSelectInfoNrvAppear))) {
            animFrame = MR::getAnimFrame(this, 0);
        } else {
            MR::startAnim(this, "Appear", 0);

            animFrame = MR::getAnimCtrl(this, 0)->getEnd() - 1.0f;
        }

        MR::startAnim(this, "Appear", 0);
        MR::setAnimFrame(this, animFrame, 0);
        MR::setAnimRate(this, 0.0f, 0);
        setNerve(GET_NERVE_ANON(FileSelectInfoNrvDisappear));
    }
}

void FileSelectInfo::slide() {
    mSlideState->setNerve(GET_NERVE_DIRECT(FileSelectInfoSub, SlideStateNrvSliding));
}

void FileSelectInfo::slideBack() {
    mSlideState->setNerve(GET_NERVE_DIRECT(FileSelectInfoSub, SlideStateNrvSlidingBack));
}

void FileSelectInfo::setInfo(u16* pName, s32 number, s32 starNum, s32 starPieceNum, bool isSelectedMario, bool isViewNormalEnding,
                             bool isViewCompleteEnding, const PetariChar16* pDateMessage, const PetariChar16* pTimeMessage, s32 missNum) {
    mNumber = number;
    mStarNum = starNum;
    mStarPieceNum = starPieceNum;

    MR::copyMemory(mName, pName, mNameBufferSize * sizeof(u16));

    mIsSelectedMario = isSelectedMario;
    mIsViewNormalEnding = isViewNormalEnding;
    mIsViewCompleteEnding = isViewCompleteEnding;

    MR::copyString(mDateMessage, pDateMessage, ARRAY_SIZE(mDateMessage));
    MR::copyString(mTimeMessage, pTimeMessage, ARRAY_SIZE(mTimeMessage));

    mMissNum = missNum;
}

void FileSelectInfo::change() {
    FileSelectInfoSub::CharaState* pCharaState;

    if (mIsSelectedMarioPrev && !mIsSelectedMario) {
        pCharaState = mCharaState;

        if (!pCharaState->isNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvLuigi)) &&
            !pCharaState->isNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvToLuigi))) {
            pCharaState->setNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvToLuigi));
        }
    } else if (!mIsSelectedMarioPrev && mIsSelectedMario) {
        pCharaState = mCharaState;

        if (!pCharaState->isNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvMario)) &&
            !pCharaState->isNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvToMario))) {
            pCharaState->setNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvToMario));
        }
    }

    mIsSelectedMarioPrev = mIsSelectedMario;
}

void FileSelectInfo::forceChange() {
    if (mIsSelectedMarioPrev && !mIsSelectedMario) {
        mCharaState->setNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvLuigi));
        reflectInfo();
    } else if (!mIsSelectedMarioPrev && mIsSelectedMario) {
        mCharaState->setNerve(GET_NERVE_DIRECT(FileSelectInfoSub, CharaStateNrvMario));
        reflectInfo();
    }

    mIsSelectedMarioPrev = mIsSelectedMario;
}

void FileSelectInfo::exeAppear() {
    if (MR::isFirstStep(this)) {
        reflectInfo();
    }

    if (MR::isAnimStopped(this, 0)) {
        setNerve(GET_NERVE_ANON(FileSelectInfoNrvDisplay));
    }
}

void FileSelectInfo::exeDisplay() {
    if (MR::isFirstStep(this)) {
    }
}

void FileSelectInfo::exeDisappear() {
    if (MR::isFirstStep(this)) {
        MR::setAnimRate(this, -::sDisappearAnimRate, 0);
    }

    if (MR::getAnimFrame(this, 0) - ::sDisappearAnimRate <= 0.0f) {
        kill();
    }
}

void FileSelectInfo::control() {
    mSlideState->updateNerve();
    mCharaState->updateNerve();
}

void FileSelectInfo::reflectInfo() {
    MR::setTextBoxNumberRecursive(this, "FileNumber", mNumber);
    MR::setTextBoxMessageRecursive(this, "FileName", mName);
    if (std::getenv("PETARI_V1")) MR::setTextBoxArgNumberRecursive(this, "Star", mStarNum, 0);
    else MR::setTextBoxNumberRecursive(this, "Star", mStarNum);
    MR::setTextBoxNumberRecursive(this, "StarPiece", mStarPieceNum);
    MR::setTextBoxMessageRecursive(this, "TxtDay", mDateMessage);
    MR::setTextBoxMessageRecursive(this, "TxtTime", mTimeMessage);

    if (mMissNum >= 0) {
        MR::setTextBoxNumberRecursive(this, "MissCounter", mMissNum);
        MR::showPane(this, "MissCounter");
    } else {
        MR::hidePane(this, "MissCounter");
    }

    if (mIsViewNormalEnding) {
        MR::showPane(this, "Complete1");
    } else {
        MR::hidePane(this, "Complete1");
    }

    if (mIsViewCompleteEnding) {
        MR::showPane(this, "Complete2");
    } else {
        MR::hidePane(this, "Complete2");
    }

    bool bVar1 = !mIsSelectedMarioPrev || mIsViewCompleteEnding;

    if (bVar1) {
        MR::showPane(this, "BrosIcon");

        if (mIsSelectedMarioPrev) {
            MR::showPane(this, "TxtMario");
            MR::hidePane(this, "TxtLuigi");
        } else {
            MR::hidePane(this, "TxtMario");
            MR::showPane(this, "TxtLuigi");
        }
    } else {
        MR::hidePane(this, "BrosIcon");
    }
    if (std::getenv("PETARI_V1")) {
        const s32 grandeEtoile = 0;
        char id[32];
        if (mStarNum > 241) std::snprintf(id, sizeof(id), "FileInfo_Message_08");
        else if (mIsViewCompleteEnding) std::snprintf(id, sizeof(id), "FileInfo_Message_07");
        else std::snprintf(id, sizeof(id), "FileInfo_Message_%02d", int(grandeEtoile));
        MR::setTextBoxLayoutMessageRecursive(this, "Message", id);
        std::fprintf(stderr, "[v1-fichiers] message %s etoiles=%d\n", id, int(mStarNum));
        // Couronne (setCompleteness, 0x8046DDE0) : cachee sous les paliers ; >241 etoiles -> _02,
        // drapeau du fichier (0x80250F50, non identifie ; ici la fin complete vue) -> _01, >119 -> _00.
        if (mStarNum > 241) MR::setTextBoxLayoutMessageRecursive(this, "Complete", "FileInfo_Complete_02");
        else if (mIsViewCompleteEnding) MR::setTextBoxLayoutMessageRecursive(this, "Complete", "FileInfo_Complete_01");
        else if (mStarNum > 119) MR::setTextBoxLayoutMessageRecursive(this, "Complete", "FileInfo_Complete_00");
        if (mStarNum > 241 || mIsViewCompleteEnding || mStarNum > 119) MR::showPane(this, "Complete"); else MR::hidePane(this, "Complete");
        // Compteur de vies perdues (setMissCounter, 0x8046DD70) : seulement au-dela de 241 etoiles.
        if (mStarNum > 241) { MR::setTextBoxNumberRecursive(this, "MissCounter", mMissNum); MR::showPane(this, "MissCounter"); }
        else MR::hidePane(this, "MissCounter");
    }
}

namespace FileSelectInfoSub {
    SlideState::SlideState(FileSelectInfo* pHost) : NerveExecutor("\203\130\203\211\203\103\203\150\217\363\221\324"), mHost(pHost) {
        initNerve(GET_NERVE_GLOBAL(SlideStateNrvNormalPos));
    }

    void SlideState::exeNormalPos() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "ButtonAppear", 1);
            MR::stopAnim(mHost, 1);
        }
    }

    void SlideState::exeSliding() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "ButtonAppear", 1);
        }

        if (MR::isAnimStopped(mHost, 1)) {
            setNerve(GET_NERVE_GLOBAL(SlideStateNrvSlidePos));
        }
    }

    void SlideState::exeSlidePos() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "ButtonEnd", 1);
            MR::stopAnim(mHost, 1);
        }
    }

    void SlideState::exeSlidingBack() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "ButtonEnd", 1);
        }

        if (MR::isAnimStopped(mHost, 1)) {
            setNerve(GET_NERVE_GLOBAL(SlideStateNrvNormalPos));
        }
    }
}  // namespace FileSelectInfoSub

namespace FileSelectInfoSub {
    CharaState::CharaState(FileSelectInfo* pHost) : NerveExecutor("\203\114\203\203\203\211\221\111\221\360\217\363\221\324"), mHost(pHost) {
        initNerve(GET_NERVE_GLOBAL(CharaStateNrvMario));
    }

    void CharaState::exeMario() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "MarioWait", 2);
        }
    }

    void CharaState::exeToLuigi() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "MariottoLuigi", 2);
        }

        if (MR::isStep(this, 10)) {
            mHost->reflectInfo();
        }

        if (MR::isAnimStopped(mHost, 2)) {
            setNerve(GET_NERVE_GLOBAL(CharaStateNrvLuigi));
        }
    }

    void CharaState::exeLuigi() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "LuigiWait", 2);
        }
    }

    void CharaState::exeToMario() {
        if (MR::isFirstStep(this)) {
            MR::startAnim(mHost, "LuigitoMario", 2);
        }

        if (MR::isStep(this, 10)) {
            mHost->reflectInfo();
        }

        if (MR::isAnimStopped(mHost, 2)) {
            setNerve(GET_NERVE_GLOBAL(CharaStateNrvMario));
        }
    }
}  // namespace FileSelectInfoSub
