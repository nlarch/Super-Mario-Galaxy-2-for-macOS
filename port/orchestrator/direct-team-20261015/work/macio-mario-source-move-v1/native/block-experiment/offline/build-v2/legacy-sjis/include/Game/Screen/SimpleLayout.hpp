#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Screen/SimpleLayout.hpp"
#pragma once

#include "Game/Screen/LayoutActor.hpp"

class SimpleLayout : public LayoutActor {
public:
    SimpleLayout(const char*, const char*, u32, int);
};

class SimpleEffectLayout : public SimpleLayout {
public:
    SimpleEffectLayout(const char*, const char*, u32, int);
};
