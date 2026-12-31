#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/GalaxySelectInfo.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class GalaxyInfoLayoutSetter;
class NameObjArchiveListCollector;
class ValueControl;

class GalaxySelectInfo : public LayoutActor {
public:
    GalaxySelectInfo(bool);

    virtual void init(const JMapInfoIter& rIter);
    virtual void draw() const;
    virtual void appear();
    virtual void kill();
    virtual void control();

    bool show(const char*, u32, int);
    static void makeArchiveList(NameObjArchiveListCollector* pCollector, const JMapInfoIter& rIter);
    bool show(const char*, u32, bool, int);
    void exeWait();
    void exeDisappear() NO_INLINE;

    /* 0x20 */ bool _20;
    /* 0x24 */ const char* _24;
    /* 0x28 */ bool _28;
    /* 0x2C */ ValueControl* mFadeinoutControl;
    /* 0x30 */ GalaxyInfoLayoutSetter* mInfoLayoutSetter;
};
