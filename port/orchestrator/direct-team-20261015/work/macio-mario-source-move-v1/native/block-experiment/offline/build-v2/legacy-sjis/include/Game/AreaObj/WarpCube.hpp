#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/include/Game/AreaObj/WarpCube.hpp"
#pragma once

#include "Game/AreaObj/AreaObj.hpp"

class ActorCameraInfo;
class JMapIdInfo;

class WarpCube : public AreaObj {
public:
    WarpCube(int formType, const char* pName) : AreaObj(formType, pName), mMapIdInfo() {
    }

    virtual ~WarpCube();

    virtual void init(const JMapInfoIter& rIter);
    virtual void movement();
    virtual void draw() const;

    /* 0x3C */ JMapIdInfo* mMapIdInfo;
    /* 0x40 */ ActorCameraInfo* mCameraInfo;
    /* 0x44 */ char* mEventName;
    /* 0x48 */ u16 mInvalidateTimer;
};

class WarpCubeMgr : public AreaObjMgr {
public:
    WarpCubeMgr(s32 formType, const char* pName) : AreaObjMgr(formType, pName), mWarpCube() {
    }

    virtual ~WarpCubeMgr() {
    }

    WarpCube* getPairCube(const AreaObj* pObj);
    void setInvalidateTimer(AreaObj* pAreaObj, u16 a2);
    void startEventCamera(const AreaObj* pAreaObj);
    void endEventCamera();

    /* 0x1C */ const WarpCube* mWarpCube;
};
