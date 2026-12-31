#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AudioLib/AudAnmSoundObject.hpp"
#pragma once

#include "Game/AudioLib/AudSoundObject.hpp"
#include <JSystem/JAudio2/JAUSoundAnimator.hpp>

class JAISoundStarter;
class JASSoundParams;
class JAUSoundAnimationSound;

class AudAnmSoundObject : public AudSoundObject, public JAUSoundAnimator {
public:
    AudAnmSoundObject(TVec3f*, u8, JKRHeap*);

    void update(f32);
    void modifySoundParams(JASSoundParams*, const JAUSoundAnimationSound*, f32);
    bool playsSound(const JAUSoundAnimationSound*, const TVec3f&, f32);
    u32 getSoundID(const JAUSoundAnimationSound*, const TVec3f&, f32);
    JAISoundHandle* getFreeHandle(const JAUSoundAnimationSound*);
    void skip(f32);
    void setStartPos(f32);
    bool hasAnim() const {
        return mSoundAnimation != nullptr;
    }
    void updateAnimSound(f32, const TVec3f&, JAISoundStarter*);
    void startAnimSound(const TVec3f&, f32, JAISoundStarter*);
    bool releaseHandleIfNecessary(JAISoundHandle*, u32);

    JAISoundHandles* getAnimatorHandles() {
        return JAUSoundAnimator::mHandles;
    }
};
