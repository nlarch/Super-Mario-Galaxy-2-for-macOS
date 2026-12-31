#include <cstdio>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/hud-data-v29/InformationMessage.cpp"
#include "Game/Screen/InformationMessage.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/Screen/IconAButton.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/LayoutUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "native_stationed_profile.hpp"

namespace NrvInformationMessage {
    NEW_NERVE(InformationMessageNrvAppear, InformationMessage, Appear);
    NEW_NERVE(InformationMessageNrvWait, InformationMessage, Wait);
    NEW_NERVE(InformationMessageNrvDisappear, InformationMessage, Disappear);
};  // namespace NrvInformationMessage

InformationMessage::InformationMessage() : LayoutActor("\203\103\203\223\203\164\203\110\203\201\201\133\203\126\203\207\203\223\203\201\203\142\203\132\201\133\203\127", true), mAButtonIcon(nullptr), mIsCenter(false) {
}

void InformationMessage::init(const JMapInfoIter& rIter) {
    initLayoutManager("InformationWindow", 2);
    MR::createAndAddPaneCtrl(this, "AButtonPosC", 1);
    MR::createAndAddPaneCtrl(this, "AButtonPosU", 1);
    if (NativeStationedG2::active()) MR::createAndAddPaneCtrl(this, "AButtonPosD", 1);
    MR::connectToSceneLayoutDecoration(this);

    mAButtonIcon = new IconAButton(true, false);
    mAButtonIcon->initWithoutIter();

    if (MR::isExistSceneObj(SceneObj_DemoDirector)) {
        MR::registerDemoSimpleCastAll(this);
        MR::registerDemoSimpleCastAll(mAButtonIcon);
    }

    initNerve(GET_NERVE(InformationMessage, InformationMessageNrvAppear));
}

void InformationMessage::appear() {
    if (mIsCenter) {
        MR::hidePaneRecursive(this, "InfoWindowUp");
        MR::showPaneRecursive(this, "InfoWindowCenter");
    } else {
        MR::showPaneRecursive(this, "InfoWindowUp");
        MR::hidePaneRecursive(this, "InfoWindowCenter");
    }
    if (NativeStationedG2::active()) MR::hidePaneRecursive(this, "InfoWindowDown");

    MR::startAnim(this, "Appear", 0);
    MR::startAnim(this, "Line", 1);
    MR::setAnimFrameAndStopAdjustTextHeight(this, mIsCenter ? "InfConfirmC" : "InfConfirmU", 1);
    setNerve(GET_NERVE(InformationMessage, InformationMessageNrvAppear));
    LayoutActor::appear();
}

void InformationMessage::appearWithButtonLayout() {
    appear();
    mAButtonIcon->setFollowActorPane(this, mIsCenter ? "AButtonPosC" : "AButtonPosU");
    mAButtonIcon->openWithoutMessage();
    MR::requestMovementOn(mAButtonIcon);
}

void InformationMessage::disappear() {
    setNerve(GET_NERVE(InformationMessage, InformationMessageNrvDisappear));
}

void InformationMessage::setMessage(const char* pMessageId) {
    MR::setTextBoxGameMessageRecursive(this, nullptr, pMessageId);
}

void InformationMessage::setMessage(const PetariChar16* pMessage) {
    {unsigned n=0;if(pMessage)while(pMessage[n])++n;std::fprintf(stderr,"[v1-info] texte %u caracteres\n",n);}
    MR::setTextBoxMessageRecursive(this, nullptr, pMessage);
}

void InformationMessage::setReplaceString(const PetariChar16* pMessage, s32 param2) {
    MR::setTextBoxArgStringRecursive(this, nullptr, pMessage, param2);
}

void InformationMessage::exeAppear() {
    MR::setNerveAtAnimStopped(this, GET_NERVE(InformationMessage, InformationMessageNrvWait), 0);
}

void InformationMessage::exeWait() {
    MR::startAnimAtFirstStep(this, "Wait", 0);
}

void InformationMessage::exeDisappear() {
    if (MR::isFirstStep(this)) {
        MR::startAnim(this, "End", 0);

        if (!MR::isDead(mAButtonIcon)) {
            mAButtonIcon->term();
        }
    }

    MR::killAtAnimStopped(this, 0);
}
