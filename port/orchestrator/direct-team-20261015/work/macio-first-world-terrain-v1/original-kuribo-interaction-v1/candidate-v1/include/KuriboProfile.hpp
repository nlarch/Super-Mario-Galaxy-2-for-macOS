#pragma once
#include "NativeOriginalKuribo.hpp"
#include "NativeKuriboInteractionAPI.hpp"
#include "Game/Util/JMapInfo.hpp"
#include <JSystem/JGeometry.hpp>
class ResourceHolder;
class LiveActor;
class WalkerStateParam;
namespace NativeOriginalKuribo {
bool usesG2WalkerParams(const WalkerStateParam*);
struct ItemEntry {
    const char* action=nullptr;
    const char* joint=nullptr;
    int kind=0,units=0,count=1;
    bool enabled=true;
};
struct ReactionEntry {
    const char* name=nullptr;
    const char* effect=nullptr;
    float betweenOffset=0;
    const char* sound=nullptr;
    const char* rumble=nullptr;
    const char* cameraShake=nullptr;
    int stopFrames=-1;
    bool hitEffectStop=true; // Source ctor defaults1; CSVx does not clear it.
};
struct YoshiTarget {
    YoshiTarget(LiveActor* host,MtxPtr joint,const TVec3f& offset)
      :host(host),joint(joint),offset(offset),requested(false){}
    LiveActor* host;
    MtxPtr joint;
    TVec3f offset;
    bool requested;
};
class Profile {
public:
    Profile(Kuribo&,StageDataHolder&,MarioActor&,unsigned long long);
    ~Profile();
    Status preflight(const JMapInfoIter&);
    void initCommon(const JMapInfoIter&);
    void initTarget();
    void checkCurrent(const char*) const;
    [[noreturn]] void unsupportedInteraction(const char*) const;
    Kuribo& actor;
    StageDataHolder& root;
    MarioActor& mario;
    unsigned long long generation;
    unsigned long long controls=0;
    ResourceHolder* resources=nullptr;
    ItemEntry items[3];
    ReactionEntry reactions[2];
    YoshiTarget* target=nullptr;
    NativeKuriboInteraction::Context* interaction=nullptr;
};
namespace Detail {
bool exactTable(const void*,unsigned,const unsigned char*,unsigned,JMapInfo&);
bool parseSuffixTables(JMapInfo& items,JMapInfo& reactions,ItemEntry (&)[3],ReactionEntry (&)[2]);
}
}
