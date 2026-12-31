#include <cstdlib>
#include <cstring>
unsigned gV1AppuiCarteA = 0;
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/System/WPadButton.cpp"
#include "Game/System/WPadButton.hpp"
#include "Game/System/WPad.hpp"

WPadButton::WPadButton(const WPad* pPad)
    : mPad(pPad), mHold(0), mTrigger(0), mRelease(0), mRepeat(0), mDelaySec(1.0f / 2.4f), mPulseSec(1.0f / 6.0f) {
    KPADSetBtnRepeat(mPad->mChannel, mDelaySec, mPulseSec);
}

void WPadButton::update() {
    KPADStatus* pStatus = mPad->getKPadStatus(0);

    if (pStatus == nullptr) {
        return;
    }

    if (mHold != 0) {
        mTrigger = pStatus->trig & ~mHold & KPAD_BUTTON_MASK;
    } else {
        mTrigger = pStatus->trig;
    }

    if (pStatus->wpad_err == WPAD_ERR_NONE || pStatus->wpad_err == WPAD_ERR_BUSY) {
        mHold = pStatus->hold;
        mRelease = pStatus->release;
    }

    if(mPad->mChannel==0&&std::getenv("PETARI_DIAG_TIR")){static unsigned frame=0;++frame;if(frame%60<20)mHold|=WPAD_BUTTON_B;else mHold&=~WPAD_BUTTON_B;if(frame%60==0)mTrigger|=WPAD_BUTTON_B;if(frame%60==20)mRelease|=WPAD_BUTTON_B;}
    if(mPad->mChannel==0&&std::getenv("PETARI_DIAG_A")){static unsigned fa=0;static const unsigned per=[]{unsigned n=unsigned(std::atoi(std::getenv("PETARI_DIAG_A")));return n>6?n:90u;}();++fa;if(fa%per<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;if(fa%per==0)mTrigger|=WPAD_BUTTON_A;if(fa%per==6)mRelease|=WPAD_BUTTON_A;}
    if(mPad->mChannel==0&&std::getenv("PETARI_DIAG_TICO_A")){static unsigned frameA=0;const unsigned periodA=unsigned(std::atoi(std::getenv("PETARI_DIAG_TICO_A")));++frameA;const unsigned phase=frameA%periodA;if(phase<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;if(phase==0)mTrigger|=WPAD_BUTTON_A;if(phase==6)mRelease|=WPAD_BUTTON_A;}
    if(mPad->mChannel==0&&std::getenv("PETARI_DIAG_LANCEUR")){static unsigned frame=0;++frame;if(frame%150<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;if(frame%150==0)mTrigger|=WPAD_BUTTON_A;if(frame%150==6)mRelease|=WPAD_BUTTON_A;}
    if(mPad->mChannel==0){static const char* const diagA=std::getenv("PETARI_DIAG_A");if(diagA){static unsigned frame=0;const unsigned period=unsigned(std::atoi(diagA));const char* stop=std::strchr(diagA,':');const unsigned until=stop?unsigned(std::atoi(stop+1)):~0u;++frame;if(frame>until){mHold&=~WPAD_BUTTON_A;mTrigger&=~WPAD_BUTTON_A;}else if(frame%period<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;if(frame%period==0)mTrigger|=WPAD_BUTTON_A;else mTrigger&=~WPAD_BUTTON_A;}}
    if(mPad->mChannel==0){static const char* const v1=std::getenv("PETARI_V1_TOUCHES");if(v1){static unsigned frame=0;++frame;
        for(const char* p=v1;p&&*p;){const unsigned at=unsigned(std::atoi(p));const char* c=std::strchr(p,58);if(!c)break;++c;u32 mask=0;for(;*c&&*c!=59;++c){if(*c==65)mask|=WPAD_BUTTON_A;if(*c==66)mask|=WPAD_BUTTON_B;}
            if(frame>=at&&frame<at+20)mHold|=mask;if(frame==at)mTrigger|=mask;if(frame==at+20){mHold&=~mask;mRelease|=mask;}p=*c?c+1:nullptr;}}}
    if (mPad->mChannel == 0 && gV1AppuiCarteA) {
        if (gV1AppuiCarteA == 20) mTrigger |= WPAD_BUTTON_A;
        mHold |= WPAD_BUTTON_A;
        if (--gV1AppuiCarteA == 0) { mHold &= ~WPAD_BUTTON_A; mRelease |= WPAD_BUTTON_A; }
    }
    mRepeat = mTrigger;

    if ((pStatus->hold & KPAD_BUTTON_RPT) != 0) {
        mRepeat |= mHold;
    }
}

bool WPadButton::testButtonUp() const {
    return (mHold & WPAD_BUTTON_UP) != 0;
}

bool WPadButton::testButtonDown() const {
    return (mHold & WPAD_BUTTON_DOWN) != 0;
}

bool WPadButton::testButtonLeft() const {
    return (mHold & WPAD_BUTTON_LEFT) != 0;
}

bool WPadButton::testButtonRight() const {
    return (mHold & WPAD_BUTTON_RIGHT) != 0;
}

bool WPadButton::testButtonA() const {
    return (mHold & WPAD_BUTTON_A) != 0;
}

bool WPadButton::testButtonB() const {
    return (mHold & WPAD_BUTTON_B) != 0;
}

bool WPadButton::testButtonMinus() const {
    return (mHold & WPAD_BUTTON_MINUS) != 0;
}

bool WPadButton::testButtonPlus() const {
    return (mHold & WPAD_BUTTON_PLUS) != 0;
}

bool WPadButton::testButton1() const {
    return (mHold & WPAD_BUTTON_1) != 0;
}

bool WPadButton::testButton2() const {
    return (mHold & WPAD_BUTTON_2) != 0;
}

bool WPadButton::testButtonC() const {
    return (mHold & WPAD_BUTTON_C) != 0;
}

bool WPadButton::testButtonZ() const {
    return (mHold & WPAD_BUTTON_Z) != 0;
}

bool WPadButton::testTriggerUp() const {
    return (mTrigger & WPAD_BUTTON_UP) != 0;
}

bool WPadButton::testTriggerDown() const {
    return (mTrigger & WPAD_BUTTON_DOWN) != 0;
}

bool WPadButton::testTriggerLeft() const {
    return (mTrigger & WPAD_BUTTON_LEFT) != 0;
}

bool WPadButton::testTriggerRight() const {
    return (mTrigger & WPAD_BUTTON_RIGHT) != 0;
}

bool WPadButton::testTriggerA() const {
    return (mTrigger & WPAD_BUTTON_A) != 0;
}

bool WPadButton::testTriggerB() const {
    return (mTrigger & WPAD_BUTTON_B) != 0;
}

bool WPadButton::testTriggerMinus() const {
    return (mTrigger & WPAD_BUTTON_MINUS) != 0;
}

bool WPadButton::testTriggerHome() const {
    return (mTrigger & WPAD_BUTTON_HOME) != 0;
}

bool WPadButton::testTriggerPlus() const {
    return (mTrigger & WPAD_BUTTON_PLUS) != 0;
}

bool WPadButton::testTrigger1() const {
    return (mTrigger & WPAD_BUTTON_1) != 0;
}

bool WPadButton::testTrigger2() const {
    return (mTrigger & WPAD_BUTTON_2) != 0;
}

bool WPadButton::testTriggerC() const {
    return (mTrigger & WPAD_BUTTON_C) != 0;
}

bool WPadButton::testTriggerZ() const {
    return (mTrigger & WPAD_BUTTON_Z) != 0;
}

bool WPadButton::testReleaseZ() const {
    return (mRelease & WPAD_BUTTON_Z) != 0;
}

bool WPadButton::isChangeAnyState() const {
    return mTrigger != 0 || mRelease != 0;
}
