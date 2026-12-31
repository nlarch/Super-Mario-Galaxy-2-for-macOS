#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudRemixSequencer.hpp"
#pragma once

#include <revolution/types.h>

class JAISoundID;
class RemixNoteData;
class RemixNoteTrackData;

class AudRmxSeqNoteOnTimer {
public:
    AudRmxSeqNoteOnTimer();

    void initData();
    void setData(const RemixNoteTrackData*, const RemixNoteData*);
    bool update(f32);
    JAISoundID getFreeSeID();

    f32 _0;
    f32 _4;
    const RemixNoteData* _8;
    const RemixNoteTrackData* _C;
};

class AudRemixSequencer {
public:
    AudRemixSequencer();

    void initNoteOnBuff();
    void update();
    void setTempo(f32) NO_INLINE;
    AudRmxSeqNoteOnTimer* newNoteOnTimer();
    void addNoteData(const RemixNoteTrackData*, const RemixNoteData*);

    AudRmxSeqNoteOnTimer _0[0x20];
    f32 _200;
    f32 _204;
};
