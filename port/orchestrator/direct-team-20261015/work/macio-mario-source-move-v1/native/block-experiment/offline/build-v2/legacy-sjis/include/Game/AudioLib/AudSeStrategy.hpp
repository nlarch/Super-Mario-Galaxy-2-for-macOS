#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudSeStrategy.hpp"
#pragma once

#include <JSystem/JAudio2/JAISound.hpp>
#include <JSystem/JAudio2/JASHeapCtrl.hpp>

class JAISe;
class JASSoundParams;

class AudSeStrategy : public JAISoundStrategy< JAISe >, public JASPoolAllocObject< AudSeStrategy > {
public:
    AudSeStrategy() {};

    virtual void calc(JAISe*);
    virtual void mix(JAISe*, JASSoundParams*);
};

class AudSeStrategyMgr : public JAISoundStrategyMgr< JAISe > {
public:
    AudSeStrategyMgr() {};

    virtual JAISoundStrategy< JAISe >* newStrategy(JAISoundID);
    virtual bool deleteStrategy(JAISoundStrategy< JAISe >*);
};
