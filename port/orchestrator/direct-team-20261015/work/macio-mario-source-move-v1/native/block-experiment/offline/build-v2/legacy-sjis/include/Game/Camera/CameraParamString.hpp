#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Camera/CameraParamString.hpp"
#pragma once

class CameraParamString {
public:
    CameraParamString();

    CameraParamString& operator=(const CameraParamString&);

    void setCharPtr(const char*);
    const char* getCharPtr() const;
    void copy(const char*);

    /* 0x00 */ const char* mString;
};
