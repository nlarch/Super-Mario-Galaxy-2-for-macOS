#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/MapObj/ClipFieldMapParts.hpp"
#pragma once

#include "Game/MapObj/GeneralMapParts.hpp"

class ClipFieldMapParts : public GeneralMapParts {
public:
    /// @brief Creates a new `ClipFieldMapParts`.
    /// @param pName A pointer to the null-terminated name of the object.
    ClipFieldMapParts(const char* pName);

    virtual ~ClipFieldMapParts();
    virtual void init(const JMapInfoIter& rIter);
    virtual void control();
    virtual void connectToScene();
};
