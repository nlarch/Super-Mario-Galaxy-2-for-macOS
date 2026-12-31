#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NameObj/NameObjFinder.hpp"
#pragma once

class NameObj;

/// @brief Class that supplies a static function to find a NameObj contained in the global NameObjHolder.
class NameObjFinder {
public:
    static NameObj* find(const char*);
};
