#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class SwitchArea : public AreaObj {
public:
#ifdef PETARI_NATIVE
    SwitchArea(int, const char*);
#else
    SwitchArea(const char*);
#endif

    virtual void init(const JMapInfoIter&);
    virtual void movement();

    virtual const char* getManagerName() const;

    void onSwitchA();
    bool isUpdate() const;
    bool checkPlayerDrillRush() const;

    /* 0x48 */ s32 mReadSoundType;
    /* 0x4C */ bool mIsReadSoundPlayed;
};
