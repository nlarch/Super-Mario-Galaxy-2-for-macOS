#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/LiveActor/ShadowVolumeModel.hpp"
#pragma once

#include "Game/LiveActor/ShadowVolumeDrawer.hpp"

class J3DModelData;

class ShadowVolumeModel : public ShadowVolumeDrawer {
public:
    ShadowVolumeModel(const char*);

    virtual ~ShadowVolumeModel();
    virtual void drawShape() const;

    void initVolumeModel(const char*);

    /* 0x1C */ J3DModelData* mModelData;
};

inline ShadowVolumeModel::~ShadowVolumeModel() {
}
