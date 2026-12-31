#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/NPC/TicoAstro.hpp"
#pragma once

#include "Game/NPC/Tico.hpp"

class TicoAstro : public Tico {
public:
    TicoAstro(const char*);

    virtual ~TicoAstro();
    virtual void init(const JMapInfoIter&);
};
