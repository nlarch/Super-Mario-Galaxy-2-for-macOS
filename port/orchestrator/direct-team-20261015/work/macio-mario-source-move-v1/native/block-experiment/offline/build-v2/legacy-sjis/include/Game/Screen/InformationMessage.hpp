#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/InformationMessage.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class IconAButton;

class InformationMessage : public LayoutActor {
public:
    InformationMessage();

    virtual void init(const JMapInfoIter& rIter);
    virtual void appear();

    void appearWithButtonLayout();
    void disappear();
    void setMessage(const char* pMessageId);
    void setMessage(const PetariChar16* pMessage);
    void setReplaceString(const PetariChar16* pString, s32 param2);
    void exeAppear();
    void exeWait();
    void exeDisappear();

    void setCenter(bool isCenter) {
        mIsCenter = isCenter;
    }

private:
    /* 0x20 */ IconAButton* mAButtonIcon;
    /* 0x24 */ bool mIsCenter;
};
