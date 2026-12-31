#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/Util/MessageUtil.hpp"
#pragma once

#include <revolution/types.h>

namespace MR {
    const PetariChar16* getSystemMessageDirect(const char*);
    const PetariChar16* getGameMessageDirect(const char*);
    const PetariChar16* getLayoutMessageDirect(const char*);
    const PetariChar16* getCurrentGalaxyNameOnCurrentLanguage();
    const PetariChar16* getCurrentGalaxyNameShortOnCurrentLanguage();
    const PetariChar16* getCurrentScenarioNameOnCurrentLanguage();
    const PetariChar16* getRaceNameOnCurrentLanguage(int);
    bool isExistGameMessage(const char*);
    const PetariChar16* getMessageLine(PetariChar16*, u32, const PetariChar16*, u32);
    s32 countMessageLine(const PetariChar16*);
    s32 countMessageChar(const PetariChar16*);
    s32 countMessageFigure(s32);
    const PetariChar16* getNextMessagePage(const PetariChar16*);
    const PetariChar16* getGalaxyNameOnCurrentLanguage(const char*);
    const PetariChar16* getGalaxyNameShortOnCurrentLanguage(const char*);
    const PetariChar16* getScenarioNameOnCurrentLanguage(const char*, s32);
    void getLayoutMessageID(char*, const char*, const char*);
    void makeCometMessageID(char*, u32, const char*);
};  // namespace MR
