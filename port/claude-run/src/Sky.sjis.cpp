#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/common-normal-sky-binding-v1/src/Sky.cpp"
#include <JSystem/JKernel/JKRFileFinder.hpp>
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "NativeStageSkyBinding.hpp"
#include "Game/Util/FileUtil.hpp"
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <revolution/os.h>
#include <cmath>
#include <cstring>
#include <strings.h>
#include "Game/Map/Sky.hpp"
#include "Game/LiveActor/MaterialCtrl.hpp"
#include "Game/LiveActor/MirrorReflectionModel.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/Map/SpaceInner.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/StringUtil.hpp"

namespace {
void requireCompositionSky(bool condition, const char* reason) {
    if (!condition) OSPanic(__FILE__, __LINE__, "composition original Sky: %s", reason);
}
void verifyArchive(JKRArchive& archive) {
    JKRArcFinder* finder=archive.getFirstFile("/");
    requireCompositionSky(finder,"archive member iterator unavailable");
    unsigned count=0;
    while (finder->mHasMoreFiles) {
        requireCompositionSky(finder->mName,"archive member missing name");
        if (finder->mFileIsFolder) {
            requireCompositionSky(std::strcmp(finder->mName,".")==0 || std::strcmp(finder->mName,"..")==0,
                    "unadopted directory in exact two-member asset");
        } else {
            requireCompositionSky(strcasecmp(finder->mName,"halfgalaxysky.bdl")==0
                    || strcasecmp(finder->mName,"halfgalaxysky.btk")==0,
                    "unadopted file/CSV in exact two-member asset");
            ++count;
        }
        finder->findNextFile();
    }
    delete finder;
    void* bdl=archive.getResource("halfgalaxysky.bdl");
    void* btk=archive.getResource("halfgalaxysky.btk");
    requireCompositionSky(count==2 && bdl && btk && archive.getResSize(bdl)==252672 && archive.getResSize(btk)==352,
            "source BDL/BTK membership or sizes changed");
}
void validateCompositionSkyArchive(const char* modelName) {
    if (std::getenv("PETARI_V1") && modelName && std::strcmp(modelName, "BeyondTitleSky") == 0) return;
    requireCompositionSky(modelName && std::strcmp(modelName, "HalfGalaxySky") == 0,
        "unqualified ProjectionMapSky model in composition");
    NativeOriginalStageComposition::requirePlacement();
    // This waits for the original queue's request only; it never starts a second mount/request.
    JKRArchive* archive = MR::receiveArchive("/ObjectData/HalfGalaxySky.arc");
    requireCompositionSky(archive, "native queue Sky archive request unavailable");
    verifyArchive(*archive);
    OSReport("[native-stage-composition-sky-model] actorResourceArchive=%p model=%s BDLbytes=252672 BTKbytes=352 members=2 nativeRequestReceived=1 beforeModelInit=1 manualMount=0\n", archive, modelName);
}
}

namespace {
    const char* cChangeAnimName = "Change";
};  // namespace

namespace NrvSky {
    NEW_NERVE(HostTypeWait, Sky, Wait);
    NEW_NERVE(HostTypeChange, Sky, Change);
};  // namespace NrvSky

Sky::Sky(const char* pName) : LiveActor(pName), mSpaceInner(), mReflectionModel() {
}

void Sky::init(const JMapInfoIter& rIter) {
    MR::initDefaultPos(this, rIter);

    const char* objName = nullptr;
    MR::getObjectName(&objName, rIter);

    initModel(objName);
    MR::connectToSceneSky(this);
    MR::useStageSwitchReadA(this, rIter);
    MR::useStageSwitchReadB(this, rIter);
    MR::useStageSwitchReadAppear(this, rIter);

    if (MR::isEqualString(objName, "SummerSky")) {
        mSpaceInner = new SpaceInner("\223\340\221\244\211\106\222\210");
        mSpaceInner->initWithoutIter();

        if (MR::isValidSwitchB(this)) {
            MR::listenStageSwitchOnOffB(this, MR::Functor(this, &Sky::appearSpaceInner), MR::Functor(this, &Sky::disappearSpaceInner));
        }
    }

    s32 arg0 = -1;
    MR::getJMapInfoArg0NoInit(rIter, &arg0);

    if (arg0 == 0) {
        mReflectionModel = new MirrorReflectionModel(this, "\213\276\223\340\203\202\203\146\203\213", objName, getBaseMtx());
        mReflectionModel->initWithoutIter();
    }

    MR::tryStartAllAnim(this, objName);

    if (mReflectionModel) {
        MR::tryStartAllAnim(mReflectionModel, objName);
    }

    MR::invalidateClipping(this);
    MR::registerDemoSimpleCastAll(this);
    initNerve(GET_NERVE(Sky, HostTypeWait));

    if (MR::isValidSwitchAppear(this)) {
        MR::syncStageSwitchAppear(this);
        makeActorDead();
    } else {
        makeActorAppeared();
    }
}

void Sky::calcAnim() {
    mPosition.set(MR::getCamPos());
    LiveActor::calcAnim();
}

void Sky::initModel(const char* pModelName) {
    initModelManagerWithAnm(pModelName, nullptr, false);
}

void Sky::control() {
    if (mSpaceInner != nullptr && MR::isValidSwitchB(this)) {
        if (MR::isDead(mSpaceInner)) {
            MR::showModelIfHidden(this);
        } else if (mSpaceInner->isAppeared()) {
            MR::hideModelIfShown(this);
        } else {
            MR::showModelIfHidden(this);
        }
    }
}

void Sky::appearSpaceInner() {
    if (mSpaceInner != nullptr && MR::isValidSwitchB(this)) {
        mSpaceInner->appear();
    }
}

void Sky::disappearSpaceInner() {
    if (mSpaceInner != nullptr && MR::isValidSwitchB(this)) {
        mSpaceInner->disappear();
    }
}

void Sky::exeWait() {
    if (MR::isValidSwitchA(this) && MR::isOnSwitchA(this)) {
        setNerve(GET_NERVE(Sky, HostTypeChange));
    }
}

void Sky::exeChange() {
    if (MR::isFirstStep(this)) {
        MR::startAllAnim(this, ::cChangeAnimName);
    }
}

ProjectionMapSky::ProjectionMapSky(const char* pSkyName) : Sky(pSkyName), mProjmapEffectMtxSetter() {
}

void ProjectionMapSky::calcAndSetBaseMtx() {
    LiveActor::calcAndSetBaseMtx();

    if (mProjmapEffectMtxSetter != nullptr) {
        mProjmapEffectMtxSetter->updateMtxUseBaseMtx();
    }
}

void ProjectionMapSky::initModel(const char* pName) {
    if (NativeOriginalStageComposition::requested()) validateCompositionSkyArchive(pName);
    initModelManagerWithAnm(pName, 0, true);

    mProjmapEffectMtxSetter = MR::initDLMakerProjmapEffectMtxSetter(this);
    MR::newDifferedDLBuffer(this);
    mProjmapEffectMtxSetter->updateMtxUseBaseMtx();
}

namespace NativeOriginalStageComposition {
SkyBindingStatus inspectCommonSky(const JMapInfoIter& iter, SkyBindingFields& out) {
    out = {};
    const char* name = nullptr;
    MR::getObjectName(&name, iter);
    if (!requested() || !name || std::strcmp(name, "HalfGalaxySky")) return SkyBindingStatus::WrongName;
    if (!iter.getValue<s32>("l_id", &out.placementId) || out.placementId != 5 || iter.mIndex != 0) {
        out.failedField = "source row/l_id"; return SkyBindingStatus::UnsupportedFields;
    }
    const char* keys[] = {"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7",
        "SW_APPEAR","SW_DEAD","SW_A","SW_B","SW_AWAKE","SW_PARAM","ViewGroupId","CommonPath_ID","ClippingGroupId","DemoGroupId","Obj_ID"};
    for (const char* key : keys) {
        s32 value = 0;
        if (!iter.getValue<s32>(key, &value) || value != -1) {
            out.failedField = key; return SkyBindingStatus::UnsupportedFields;
        }
    }
    const char* p[] = {"pos_x","pos_y","pos_z"};
    const char* r[] = {"dir_x","dir_y","dir_z"};
    const char* s[] = {"scale_x","scale_y","scale_z"};
    for (unsigned i = 0; i < 3; ++i) {
        if (!iter.getValue<float>(p[i], &out.position[i]) || !std::isfinite(out.position[i])) {
            out.failedField = p[i]; return SkyBindingStatus::UnsupportedFields;
        }
        if (!iter.getValue<float>(r[i], &out.rotation[i]) || out.rotation[i] != 0.0f) {
            out.failedField = r[i]; return SkyBindingStatus::UnsupportedFields;
        }
        if (!iter.getValue<float>(s[i], &out.scale[i]) || out.scale[i] != 1.0f) {
            out.failedField = s[i]; return SkyBindingStatus::UnsupportedFields;
        }
    }
    if (!MR::isFileExist("/ObjectData/HalfGalaxySky.arc", false)) {
        out.failedField = "ObjectData/HalfGalaxySky.arc"; return SkyBindingStatus::MissingResource;
    }
    return SkyBindingStatus::Qualified;
}
}
