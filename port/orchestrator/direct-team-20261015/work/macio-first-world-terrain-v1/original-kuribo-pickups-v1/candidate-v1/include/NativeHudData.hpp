#pragma once
#include "Game/Scene/ScenePlayingResult.hpp"
#include "NativeKuriboPickupState.hpp"
#include "Game/System/GameDataGalaxyStorage.hpp"
#include <cstring>
#include <strings.h>

namespace NativeHudData {
// Only G2 fields reached by the normal HUD. Not a binary overlay of the G2 class.
struct StageFields {
    bool collectedInStage;
    bool collectedSaved;
    bool newlySaved;
    unsigned int padMode;
    StageFields() { reset(); }
    void reset() { collectedInStage=false; collectedSaved=false; newlySaved=false; padMode=0; }
    bool inStage() const { return collectedInStage; }
    bool saved() const { return collectedInStage || collectedSaved; }
    bool dreamer() const { return padMode==1; }
    bool superDreamer() const { return padMode==2; }
};
struct GalaxyFields {
    unsigned char flags;
    GalaxyFields() : flags(0) {}
    void reset() { flags=0; }
    bool ticoCoin() const { return (flags & 1)!=0; }
};
class SceneResult final : public ScenePlayingResult {
public:
    StageFields g2;
    NativeKuriboPickups::StageState normalPickups;
    ~SceneResult() override {
        NativeKuriboPickups::destroyContext(normalPickups.context);
        normalPickups.context=nullptr;
    }
};
class GalaxyStorage final : public GameDataSomeGalaxyStorage {
public:
    explicit GalaxyStorage(const GalaxyStatusAccessor& accessor) : GameDataSomeGalaxyStorage(accessor) {}
    GalaxyFields g2;
};
// Factories remain inside genuine SceneObjHolder/AllGalaxyStorage.
StageFields& currentStageFields();
GalaxyFields& currentGalaxyFields(const char* stage);
inline bool same(const char* a,const char* b) { return a && ::strcasecmp(a,b)==0; }
inline bool storyBook(const char* stage,int scenario) {
    return (same(stage,"PeachCastleGalaxy") && (scenario==1 || scenario==2 || scenario==3))
        || (same(stage,"MarioFaceShipGalaxy") && scenario==3)
        || same(stage,"StaffRollGalaxy");
}
inline bool faceShipOrWorldMap(const char* stage) {
    if (same(stage,"MarioFaceShipGalaxy")) return true;
    static const char* const worlds[]={"WorldMap01Galaxy","WorldMap02Galaxy","WorldMap03Galaxy","WorldMap04Galaxy",
        "WorldMap05Galaxy","WorldMap06Galaxy","WorldMap07Galaxy","WorldMap08Galaxy"};
    for (const char* world:worlds) if (same(stage,world)) return true;
    return false;
}
}
