#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/generic-area-volumes-v1/src/AreaObjContainer.cpp"
#include "NativeScenarioDreamerDeadCountAreaBinding.hpp"
#include "NativeScenarioNonSleepAreaBinding.hpp"
#include <revolution/os.h>
#include "NativeStageGenericAreaVolumes.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageAreaBinding.hpp"
#include "Game/AreaObj/AreaObjContainer.hpp"
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/AreaObj/CubeCamera.hpp"
#include "Game/AreaObj/GlaringLightArea.hpp"
#include "Game/AreaObj/ImageEffectArea.hpp"
#include "Game/AreaObj/LightAreaHolder.hpp"
#include "Game/AreaObj/WarpCube.hpp"
#include "Game/AreaObj/WaterArea.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include <algorithm>
#ifdef PETARI_NATIVE
#include <petari/game_compat.hpp>
#endif
#include <cstring>

namespace {
    struct IsManagerName : std::binary_function< AreaObjMgr*, const char*, bool > {
        bool operator()(const AreaObjMgr* pManager, const char* pName) const {
            const char* pMatch = strstr(pName, pManager->mName);
            return pMatch != nullptr && pMatch == pName;
        }
    };

    template < typename T >
    AreaObjMgr* createManager(s32 numMax, const char* pName) {
        return new T(numMax, pName);
    }

    const Name2CreateManagerFunc cCreateTable[] = {
        {
            "SwitchArea",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "RaceJudgeCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "NinForceWindCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "NinAbyssCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "CubeCamera",
            0xA0,
            createManager< CubeCameraMgr >,
        },
        {
            "BindEndCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "EffectCylinder",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "DeathArea",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "WarpCube",
            0x40,
            createManager< WarpCubeMgr >,
        },
        {
            "TripodBossStepStart",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "Water",
            0x40,
            createManager< WaterAreaMgr >,
        },
        {
            "PlaneModeCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "PlaneCircularModeCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "PipeModeCube",
            0x4,
            createManager< AreaObjMgr >,
        },
        {
            "TowerModeCylinder",
            0x4,
            createManager< AreaObjMgr >,
        },
        {
            "ShadeCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "PullBackCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "PullBackCylinder",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "RestartCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "ChangeBgmCube",
            0x20,
            createManager< AreaObjMgr >,
        },
        {
            "BgmProhibitArea",
            0x4,
            createManager< AreaObjMgr >,
        },
        {
            "SoundEmitterCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "SoundEmitterSphere",
            0x8,
            createManager< AreaObjMgr >,
        },
        {
            "PlaneCollisionCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "ForbidTriangleJumpCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "ForbidWaterSearchCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "QuakeEffectArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "HazeCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "AudioEffectArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "BigBubbleGoalArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "SunLightArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "GlaringLightArea",
            0x40,
            createManager< GlaringLightAreaMgr >,
        },
        {
            "ViewGroupCtrlCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "LensFlareArea",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "CameraRepulsiveArea",
            0x80,
            createManager< AreaObjMgr >,
        },
        {
            "LightArea",
            0x80,
            createManager< LightAreaHolder >,
        },
        {
            "FallsCube",
            0x20,
            createManager< AreaObjMgr >,
        },
        {
            "MercatorCube",
            0x1,
            createManager< AreaObjMgr >,
        },
        {
            "AstroChangeStageCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "ImageEffectArea",
            0x20,
            createManager< ImageEffectAreaMgr >,
        },
        {
            "BlueStarGuidanceCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "TicoSeedGuidanceCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "MessageArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "SmokeEffectColorArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "BeeWallShortDistArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "ExtraWallCheckArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "ExtraWallCheckCylinder",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "SpinGuidanceCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "HipDropGuidanceCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "TamakoroMoveGuidanceCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "TamakoroJumpGuidanceCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "BigBubbleGuidanceCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "HeavySteeringCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "NonSleepCube",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "AreaMoveSphere",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "DodoryuClosedCylinder",
            0x8,
            createManager< AreaObjMgr >,
        },
        {
            "DashChargeCylinder",
            0x8,
            createManager< AreaObjMgr >,
        },
        {
            "PlayerSeArea",
            0x8,
            createManager< AreaObjMgr >,
        },
        {
            "RasterScrollCube",
            0x8,
            createManager< AreaObjMgr >,
        },
        {
            "OnimasuCube",
            0x20,
            createManager< AreaObjMgr >,
        },
        {
            "ForbidJumpCube",
            0x8,
            createManager< AreaObjMgr >,
        },
        {
            "CollisionArea",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "AstroOverlookArea",
            0x8,
            createManager< AreaObjMgr >,
        },
        {
            "CelestrialSphere",
            0x4,
            createManager< AreaObjMgr >,
        },
        {
            "MirrorArea",
            0x10,
            createManager< AreaObjMgr >,
        },
        {
            "DarkMatterCube",
            0x40,
            createManager< AreaObjMgr >,
        },
        {
            "DarkMatterCylinder",
            0x20,
            createManager< AreaObjMgr >,
        },
    };
};  // namespace

AreaObjContainer::AreaObjContainer(const char* pName) : NameObj(pName) {
    mNumManagers = 0;
}

void AreaObjContainer::init(const JMapInfoIter& rIter) {
    if (NativeOriginalStageComposition::requested()) {
        unsigned sourceSlotCount = 0;
        for (const auto& entry : ::cCreateTable)
            if (std::strcmp(entry.mName, "NonSleepCube") == 0) ++sourceSlotCount;
        if (sourceSlotCount != 1 || mNumManagers != 0)
            OSPanic(__FILE__, __LINE__, "NonSleep source manager requires exactly one fresh donor slot");
    }
    if (NativeOriginalStageComposition::requested() &&
        (mNumManagers != 0 || ARRAY_SIZE(::cCreateTable) + 3 > ARRAY_SIZE(mManagerArray)))
        OSPanic(__FILE__, __LINE__, "G2 generic Area managers require fresh container and physical capacity");
    for (u32 i = 0; i < ARRAY_SIZE(::cCreateTable); i++) {
        const Name2CreateManagerFunc* pName2CreateManagerFunc = &::cCreateTable[i];
        const char* managerName = pName2CreateManagerFunc->mName;
        if (NativeOriginalStageComposition::requested() && std::strcmp(managerName, "NonSleepCube") == 0)
            managerName = "NonSleep";
        if (NativeOriginalStageComposition::requested() && std::strcmp(managerName, "SpinGuidanceCube") == 0)
            managerName = "SpinGuidance";
        if (NativeOriginalStageComposition::requested() && std::strcmp(managerName, "ViewGroupCtrlCube") == 0)
            managerName = "ViewGroupCtrl";
        AreaObjMgr* mgr = pName2CreateManagerFunc->mCreateFunc(pName2CreateManagerFunc->_4, managerName);
        mgr->init(JMapInfoIter());
        s32 num = mNumManagers;
        mNumManagers++;
        mManagerArray[num] = mgr;
    }
    if (NativeOriginalStageComposition::requested()) {
        if (mNumManagers < 0 || static_cast<unsigned>(mNumManagers) >= ARRAY_SIZE(mManagerArray))
            OSPanic(__FILE__, __LINE__, "G2 ForbidSupportTicoArea manager physical capacity exhausted");
        AreaObjMgr* mgr = createManager<AreaObjMgr>(32, "ForbidSupportTicoArea");
        mgr->init(JMapInfoIter());
        mManagerArray[mNumManagers++] = mgr;
        if (mNumManagers != static_cast<s32>(ARRAY_SIZE(::cCreateTable)) + 1 ||
            static_cast<unsigned>(mNumManagers) >= ARRAY_SIZE(mManagerArray))
            OSPanic(__FILE__, __LINE__, "G2 SpinSwitchArea requires real bounded manager append");
        AreaObjMgr* spin = createManager<AreaObjMgr>(64, "SpinSwitchArea");
        spin->init(JMapInfoIter());
        mManagerArray[mNumManagers++] = spin;
        if (mNumManagers != static_cast<s32>(ARRAY_SIZE(::cCreateTable)) + 2 ||
            static_cast<unsigned>(mNumManagers) >= ARRAY_SIZE(mManagerArray))
            OSPanic(__FILE__, __LINE__, "source DreamerDeadCountArea requires one real manager slot");
        AreaObjMgr* dreamer = createManager<AreaObjMgr>(1, "DreamerDeadCountArea");
        dreamer->init(JMapInfoIter());
        mManagerArray[mNumManagers++] = dreamer;
        if (std::getenv("PETARI_V1")) {
            if (static_cast<unsigned>(mNumManagers) >= ARRAY_SIZE(mManagerArray))
                OSPanic(__FILE__, __LINE__, "V1 StoryBookAreaText manager capacity exhausted");
            if (static_cast<unsigned>(mNumManagers) + 1 >= ARRAY_SIZE(mManagerArray))
                OSPanic(__FILE__, __LINE__, "V1 SceneChangeArea manager capacity exhausted");
            AreaObjMgr* fin = createManager<AreaObjMgr>(1, "SceneChangeArea");
            fin->init(JMapInfoIter());
            mManagerArray[mNumManagers++] = fin;
            AreaObjMgr* book = createManager<AreaObjMgr>(16, "StoryBookAreaText");
            book->init(JMapInfoIter());
            mManagerArray[mNumManagers++] = book;
            if (static_cast<unsigned>(mNumManagers) >= ARRAY_SIZE(mManagerArray))
                OSPanic(__FILE__, __LINE__, "V1 StoryBookAreaWarp manager capacity exhausted");
            AreaObjMgr* warp = createManager<AreaObjMgr>(16, "StoryBookAreaWarp");
            warp->init(JMapInfoIter());
            mManagerArray[mNumManagers++] = warp;
        }
    }
}

AreaObjMgr* AreaObjContainer::getManager(const char* pName) const {
    if (NativeOriginalStageComposition::requested() && pName && std::strncmp(pName, "DreamerDeadCountArea", 20) == 0) {
        if (mNumManagers < 0 || static_cast<unsigned>(mNumManagers) > ARRAY_SIZE(mManagerArray)) return nullptr;
        AreaObjMgr* selected = nullptr;
        for (s32 i = 0; i < mNumManagers; ++i) {
            auto* mgr = mManagerArray[i];
            if (!mgr || !mgr->mName) return nullptr;
            if (std::strncmp(pName, mgr->mName, std::strlen(mgr->mName)) == 0) {
                if (selected || std::strcmp(mgr->mName, "DreamerDeadCountArea") || mgr->_18 != 1) return nullptr;
                selected = mgr;
            }
        }
        return selected;
    }
    if (NativeOriginalStageComposition::requested() && pName && std::strncmp(pName, "NonSleep", 8) == 0) {
        if (mNumManagers < 0 || static_cast<unsigned>(mNumManagers) > ARRAY_SIZE(mManagerArray)) return nullptr;
        AreaObjMgr* selected = nullptr;
        for (s32 i = 0; i < mNumManagers; ++i) {
            auto* mgr = mManagerArray[i];
            if (!mgr || !mgr->mName) return nullptr;
            if (std::strncmp(pName, mgr->mName, std::strlen(mgr->mName)) == 0) {
                if (selected || std::strcmp(mgr->mName, "NonSleep") || mgr->_18 != 16) return nullptr;
                selected = mgr;
            }
        }
        return selected;
    }
    if (NativeOriginalStageComposition::requested() && pName && std::strcmp(pName, "SpinSwitchArea") == 0) {
        if (mNumManagers < 0 || static_cast<unsigned>(mNumManagers) > ARRAY_SIZE(mManagerArray)) return nullptr;
        AreaObjMgr* selected = nullptr;
        for (s32 i = 0; i < mNumManagers; ++i) {
            auto* mgr = mManagerArray[i];
            if (!mgr || !mgr->mName) return nullptr;
            if (std::strncmp(pName, mgr->mName, std::strlen(mgr->mName)) == 0) {
                if (selected || std::strcmp(mgr->mName, "SpinSwitchArea") || mgr->_18 != 64) return nullptr;
                selected = mgr;
            }
        }
        return selected;
    }
    if (NativeOriginalStageComposition::requested() && pName && std::strncmp(pName, "SpinGuidance", 12) == 0) {
        if (mNumManagers < 0 || mNumManagers > 0x50) return nullptr;
        AreaObjMgr* selected = nullptr;
        for (s32 i = 0; i < mNumManagers; ++i) {
            auto* manager = mManagerArray[i];
            if (!manager || !manager->mName) return nullptr;
            if (std::strncmp(pName, manager->mName, std::strlen(manager->mName)) == 0) {
                if (selected || std::strcmp(manager->mName, "SpinGuidance")) return nullptr;
                selected = manager;
            }
        }
        return selected;
    }
    if (NativeOriginalStageComposition::requested() && pName &&
        (std::strncmp(pName, "ViewGroupCtrl", 13) == 0 || std::strcmp(pName, "ForbidSupportTicoArea") == 0)) {
        if (mNumManagers < 0 || static_cast<unsigned>(mNumManagers) > ARRAY_SIZE(mManagerArray)) return nullptr;
        const char* expected = std::strncmp(pName, "ViewGroupCtrl", 13) == 0 ? "ViewGroupCtrl" : "ForbidSupportTicoArea";
        AreaObjMgr* selected = nullptr;
        for (s32 i = 0; i < mNumManagers; ++i) {
            auto* manager = mManagerArray[i];
            if (!manager || !manager->mName) return nullptr;
            if (std::strncmp(pName, manager->mName, std::strlen(manager->mName)) == 0) {
                if (selected || std::strcmp(manager->mName, expected)) return nullptr;
                selected = manager;
            }
        }
        return selected;
    }
    return *std::find_if(mManagerArray, mManagerArray + mNumManagers, std::binder2nd< IsManagerName, const char* >(IsManagerName(), pName));
}

AreaObj* AreaObjContainer::getAreaObj(const char* pName, const TVec3f& rVec) const {
    return getManager(pName)->find_in(rVec);
}

namespace MR {
    AreaObjContainer* getAreaObjContainer() {
        return MR::getSceneObj< AreaObjContainer >(SceneObj_AreaObjContainer);
    }
};  // namespace MR

namespace NativeOriginalStageComposition {
bool dreamerDeadCountAreaManagerFresh() {
    if (!requested() || !MR::isExistSceneObj(SceneObj_AreaObjContainer)) return false;
    const auto* container = MR::getAreaObjContainer();
    const auto* mgr = container ? container->getManager("DreamerDeadCountArea") : nullptr;
    return mgr && mgr->mName && std::strcmp(mgr->mName, "DreamerDeadCountArea") == 0 &&
        mgr->_18 == 1 && mgr->mArray.capacity() == 0 && mgr->getNumAreaObj() == 0;
}
bool nonSleepAreaManagerFresh() {
    if (!requested() || !MR::isExistSceneObj(SceneObj_AreaObjContainer)) return false;
    const auto* container = MR::getAreaObjContainer();
    const auto* raw = container ? container->getManager("NonSleepArea") : nullptr;
    const auto* query = container ? container->getManager("NonSleepCube") : nullptr;
    return raw && raw == query && raw->mName && std::strcmp(raw->mName, "NonSleep") == 0 &&
        raw->_18 == 16 && raw->mArray.capacity() == 0 && raw->getNumAreaObj() == 0;
}
bool spinManagerFresh() {
    if (!MR::isExistSceneObj(SceneObj_AreaObjContainer)) return false;
    const auto* container = MR::getAreaObjContainer();
    const auto* selected = container ? container->getManager("SpinGuidance") : nullptr;
    return selected && selected->_18 == 16 && selected->getNumAreaObj() == 0;
}
}

namespace NativeOriginalStageComposition {
bool genericVolumeManagerFresh(GenericVolumeKind kind) {
    if (kind != GenericVolumeKind::ViewGroup && kind != GenericVolumeKind::ForbidSupport) return false;
    const char* name = kind == GenericVolumeKind::ViewGroup ? "ViewGroupCtrl" : "ForbidSupportTicoArea";
    const int capacity = kind == GenericVolumeKind::ViewGroup ? 64 : 32;
    const auto* container = MR::isExistSceneObj(SceneObj_AreaObjContainer) ? MR::getAreaObjContainer() : nullptr;
    const auto* manager = container ? container->getManager(name) : nullptr;
    const bool fresh = manager && manager->mName && std::strcmp(manager->mName, name) == 0 &&
        manager->_18 == capacity && manager->getNumAreaObj() == 0;
    if (!fresh) OSReport("[native-stage-composition-generic-owner] areaContainer=%p manager=%p name=%s capacity=%d entries=%d\n",
        container, manager, manager && manager->mName ? manager->mName : "(none)",
        manager ? manager->_18 : -1, manager ? manager->getNumAreaObj() : -1);
    return fresh;
}
}
