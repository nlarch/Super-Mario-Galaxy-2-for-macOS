#include <cstdlib>
#include <cstring>
namespace MR { bool isEqualStageName(const char*); }
#include <cstring>
namespace NativeOriginalStageComposition { bool requested(); }
static bool v1ZoneG2SurForme(const char* n){if(!std::getenv("PETARI_V1"))return false;if(n&&!std::strcmp(n,"CameraArea"))return !NativeOriginalStageComposition::requested();if(!std::strcmp(n,"SwitchArea"))return MR::isEqualStageName("PeachCastleGalaxy");static const char* const noms[]={"StoryBookAreaText","SceneChangeArea","PlaneModeArea","StoryBookAreaWarp",nullptr};for(const char* const* p=noms;*p;++p)if(!std::strcmp(*p,n))return true;return false;}
#include <cstdlib>
#include "NativeScenarioDreamerDeadCountAreaFields.hpp"
#include "NativeScenarioNonSleepAreaFields.hpp"
#include "NativeScenarioDepthOfFieldAreaFields.hpp"
#include "NativeScenarioDeathAreaFields.hpp"
#include "NativeScenarioSpinGuidanceAreaFields.hpp"
#include "NativeScenarioSwitchAreaFields.hpp"
#include "NativeScenarioMessageAreaFields.hpp"
#include "NativeMessageAreaPriorityOrder.hpp"
#include "NativeScenarioCameraAreaFields.hpp"
#include "NativeSpinSwitchAreaFields.hpp"
#include "NativeScenarioViewGroupProfile.hpp"
#include "NativeScenarioViewGroupProfileFields.hpp"
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/common-camera-area-binding-v1/v2/src/AreaObj.cpp"
#include "Game/Util/SceneUtil.hpp"
#include "NativeStageCameraAreaBinding.hpp"
#include "NativeStageGenericAreaVolumes.hpp"
#include "NativeStageMessageAreaBinding.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/Map/StageSwitch.hpp"
#include "Game/AreaObj/AreaObjContainer.hpp"
#include "NativeStageSwitchAreaBinding.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "NativeStageAreaBinding.hpp"
#include "Game/AreaObj/AreaObj.hpp"
#include "Game/AreaObj/AreaForm.hpp"
#include "Game/AreaObj/AreaObjFollower.hpp"
#include "Game/Map/SleepControllerHolder.hpp"
#include "Game/Map/StageSwitch.hpp"
#include "Game/Util/AreaObjUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <algorithm>
#include <revolution/os.h>
#include <cstring>
#ifdef PETARI_NATIVE
#include <petari/game_compat.hpp>
#else
#include <functional.hpp>
#endif

AreaObj::AreaObj(int formType, const char* pName)
    : NameObj(pName), mForm(), mFormType(formType), mIsValid(true), _15(true), mIsAwake(true), mObjArg0(-1), mObjArg1(-1), mObjArg2(-1), mObjArg3(-1),
      mObjArg4(-1), mObjArg5(-1), mObjArg6(-1), mObjArg7(-1), mSwitchCtrl() {
    switch (formType) {
    case AreaForm::Type_Cube1:
        mForm = new AreaFormCube(0);
        break;
    case AreaForm::Type_Cube2:
        mForm = new AreaFormCube(1);
        break;
    case AreaForm::Type_Sphere:
        mForm = new AreaFormSphere();
        break;
    case AreaForm::Type_Bowl:
        mForm = new AreaFormBowl();
        break;
    case AreaForm::Type_Cylinder:
        mForm = new AreaFormCylinder();
        break;
    }
}

void AreaObj::init(const JMapInfoIter& rIter) {
    if (mFormType == -1) {
        const char* name = nullptr;
        int raw = -1, nativeType = -1;
        MR::getObjectName(&name, rIter);
        bool fieldsSupported = false;
        if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "SpinGuidanceArea") == 0) {
            fieldsSupported = NativeOriginalStageComposition::areaInitFieldsSupported(rIter);
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "DepthOfFieldArea") == 0) {
            NativeOriginalStageComposition::ScenarioDepthOfFieldAreaProfile profile;
            fieldsSupported = NativeOriginalStageComposition::scenarioDepthOfFieldAreaTupleIndex(rIter, profile) >= 0;
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "DreamerDeadCountArea") == 0) {
            NativeOriginalStageComposition::ScenarioDreamerDeadCountAreaProfile profile;
            fieldsSupported = NativeOriginalStageComposition::scenarioDreamerDeadCountAreaTupleIndex(rIter, profile) >= 0;
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "NonSleepArea") == 0) {
            NativeOriginalStageComposition::ScenarioNonSleepAreaProfile profile;
            fieldsSupported = NativeOriginalStageComposition::scenarioNonSleepAreaTupleIndex(rIter, profile) >= 0;
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "DeathArea") == 0) {
            NativeOriginalStageComposition::ScenarioDeathAreaProfile profile;
            fieldsSupported = NativeOriginalStageComposition::scenarioDeathAreaTupleIndex(rIter, profile) >= 0;
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "SwitchArea") == 0) {
            NativeOriginalStageComposition::SwitchAreaFields fields;
            fieldsSupported = NativeOriginalStageComposition::inspectSwitchArea(rIter, fields) ==
                NativeOriginalStageComposition::SwitchAreaStatus::Qualified;
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "MessageArea") == 0) {
            NativeOriginalStageComposition::MessageAreaFields fields;
            fieldsSupported = NativeOriginalStageComposition::inspectMessageArea(rIter, fields) ==
                NativeOriginalStageComposition::MessageAreaStatus::Qualified;
        } else if (NativeOriginalStageComposition::requested() && name &&
            (std::strcmp(name, "ViewGroupCtrlArea") == 0 || std::strcmp(name, "ForbidSupportTicoArea") == 0)) {
            NativeOriginalStageComposition::GenericVolumeFields fields;
            fieldsSupported = NativeOriginalStageComposition::inspectGenericVolume(rIter, fields) ==
                NativeOriginalStageComposition::GenericVolumeStatus::Qualified;
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "SpinSwitchArea") == 0) {
            NativeOriginalStageComposition::SpinSwitchAreaFields fields;
            fieldsSupported = NativeCompositionSpinSwitchArea::Detail::inspectFields(rIter, fields) ==
                NativeOriginalStageComposition::SpinSwitchAreaStatus::Qualified;
        } else if (name && v1ZoneG2SurForme(name)) {
            int shapeRaw = -1, shapeNative = -1;
            fieldsSupported = NativeOriginalStageComposition::readAreaShape(rIter, shapeRaw, shapeNative);
        } else if (NativeOriginalStageComposition::requested() && name && std::strcmp(name, "CameraArea") == 0) {
            NativeOriginalStageComposition::CameraAreaFields fields;
            fieldsSupported = NativeOriginalStageComposition::inspectCameraArea(rIter, fields) ==
                NativeOriginalStageComposition::CameraAreaStatus::Qualified;
        }
        const bool v1Livre = name && v1ZoneG2SurForme(name);
        if ((!v1Livre && !NativeOriginalStageComposition::requested()) || !name || (!fieldsSupported&&!std::getenv("PETARI_DIAG_PLACEMENT")) ||
            !NativeOriginalStageComposition::readAreaShape(rIter, raw, nativeType))
            {{s32 shape=-1;rIter.getValue<s32>("AreaShapeNo",&shape);int r2=-1,n2=-1;const bool okShape=NativeOriginalStageComposition::readAreaShape(rIter,r2,n2);std::fprintf(stderr,"[v1-livre] zone refusee %s forme %d champs %d v1 %d composition %d forme_ok %d\n",name?name:"?",int(shape),int(fieldsSupported),int(std::getenv("PETARI_V1")!=nullptr),int(NativeOriginalStageComposition::requested()),int(okShape));std::fflush(stderr);}
            OSPanic(__FILE__, __LINE__, "unqualified G2 AreaObj delayed form initialization");}
        // The existing donor enum is stored for native AreaObjUtil consumers; raw G2 values differ for the cubes.
        mFormType = nativeType;
        switch (nativeType) {
        case AreaForm::Type_Cube1: mForm = new AreaFormCube(0); break;
        case AreaForm::Type_Cube2: mForm = new AreaFormCube(1); break;
        case AreaForm::Type_Sphere: mForm = new AreaFormSphere(); break;
        case AreaForm::Type_Cylinder: mForm = new AreaFormCylinder(); break;
        case AreaForm::Type_Bowl: mForm = new AreaFormBowl(); break;
        }
    }
    mForm->init(rIter);
    MR::addBaseMatrixFollowerAreaObj(this, rIter);
    MR::getJMapInfoArg0WithInit(rIter, &mObjArg0);
    MR::getJMapInfoArg1WithInit(rIter, &mObjArg1);
    MR::getJMapInfoArg2WithInit(rIter, &mObjArg2);
    MR::getJMapInfoArg3WithInit(rIter, &mObjArg3);
    MR::getJMapInfoArg4WithInit(rIter, &mObjArg4);
    MR::getJMapInfoArg5WithInit(rIter, &mObjArg5);
    MR::getJMapInfoArg6WithInit(rIter, &mObjArg6);
    MR::getJMapInfoArg7WithInit(rIter, &mObjArg7);

    if (!std::getenv("PETARI_DIAG_PLACEMENT") && NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, "MessageArea") == 0) {
        int priority = -1;
        if (!rIter.getValue<s32>("Priority", &priority))
            OSPanic(__FILE__, __LINE__, "source MessageArea Priority column absent");
        // Source Priority point: after eight args, before StageSwitch/entry. Context validates actual owner/iter.
        NativeOriginalStageComposition::registerSourceMessageAreaPriority(*this, rIter, priority);
    }
    mSwitchCtrl = MR::createStageSwitchCtrl(this, rIter);

    if (mSwitchCtrl->isValidSwitchAppear()) {
        MR::listenNameObjStageSwitchOnOffAppear(this, mSwitchCtrl, MR::Functor(this, &AreaObj::validate), MR::Functor(this, &AreaObj::invalidate));
        mIsValid = false;
    }

    const char* name;

    if (MR::getObjectName(&name, rIter)) {
        setName(name);
    }

    MR::getAreaObjManager(getManagerName())->entry(this);
    MR::getAreaObjManager(getManagerName());
    SleepControlFunc::addSleepControl(this, rIter);
}

bool AreaObj::isInVolume(const TVec3f& rPos) const {
    return isValid() && mForm->isInVolume(rPos);
}

void AreaObj::onSwitchA() {
    mSwitchCtrl->onSwitchA();
}

void AreaObj::offSwitchA() {
    mSwitchCtrl->offSwitchA();
}

bool AreaObj::isOnSwitchA() const {
    return mSwitchCtrl->isOnSwitchA();
}

bool AreaObj::isOnSwitchB() const {
    return mSwitchCtrl->isOnSwitchB();
}

bool AreaObj::isValidSwitchA() const {
    return mSwitchCtrl->isValidSwitchA();
}

bool AreaObj::isValidSwitchB() const {
    return mSwitchCtrl->isValidSwitchB();
}

void AreaObj::setFollowMtx(const TPos3f* pMtx) {
    mForm->_4 = const_cast< TPos3f* >(pMtx);
}

TPos3f* AreaObj::getFollowMtx() const {
    return mForm->_4;
}

AreaObjMgr::AreaObjMgr(s32 count, const char* pName) : NameObj(pName), mArray(), _18(count) {
}

void AreaObjMgr::entry(AreaObj* pAreaObj) {
    if (!std::getenv("PETARI_DIAG_PLACEMENT") && NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, "MessageArea") == 0) {
        int priorities[16]{};
        int priority = -1;
        if (!pAreaObj || !NativeOriginalStageComposition::sourceMessageAreaPriority(pAreaObj, priority) ||
            _18 != 16 || (mArray.capacity() != 0 && mArray.capacity() != 16) || mArray.size() >= 16)
            OSPanic(__FILE__, __LINE__, "unqualified source MessageArea entry before append");
        // All existing identities/keys are current before allocation or insertion mutation.
        for (unsigned i = 0; i < mArray.size(); ++i) {
            if (!mArray[i] || mArray[i] == pAreaObj ||
                !NativeOriginalStageComposition::sourceMessageAreaPriority(mArray[i], priorities[i]))
                OSPanic(__FILE__, __LINE__, "foreign or duplicate source MessageArea entry");
        }
        priorities[mArray.size()] = priority;
        if (mArray.capacity() == 0) mArray.init(_18);
        mArray.push_back(pAreaObj);
        NativeScenarioMessageAreaDetail::stableInsertLast(mArray.begin(), priorities, mArray.size());
        return;
    }
    if (!std::getenv("PETARI_DIAG_PLACEMENT") && NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, "CubeCamera") == 0) {
        int priority = 0;
        if (!pAreaObj || _18 != 160 || !NativeOriginalStageComposition::cameraAreaEntryPriority(*pAreaObj, priority) ||
            (mArray.capacity() != 0 && mArray.capacity() != static_cast<unsigned>(_18)) ||
            mArray.size() >= static_cast<unsigned>(_18))
            OSPanic(__FILE__, __LINE__, "unqualified G2 CubeCamera entry before append");
        // Validate every existing source actor before any insertion mutation. Zone/category init is later.
        for (unsigned i = 0; i < mArray.size(); ++i) {
            int existingPriority = 0;
            if (!mArray[i] || !NativeOriginalStageComposition::cameraAreaEntryPriority(*mArray[i], existingPriority))
                OSPanic(__FILE__, __LINE__, "foreign actor in G2 CubeCamera manager");
        }
        if (mArray.capacity() == 0) mArray.init(_18);
        mArray.push_back(pAreaObj);
        unsigned index = mArray.size() - 1;
        while (index > 0) {
            int previousPriority = 0;
            NativeOriginalStageComposition::cameraAreaEntryPriority(*mArray[index - 1], previousPriority);
            if (previousPriority <= priority) break;
            mArray[index] = mArray[index - 1];
            mArray[index - 1] = pAreaObj;
            --index;
        }
        return;
    }
    if (mArray.capacity() == 0) {
        mArray.init(_18);
    }

    mArray.push_back(pAreaObj);
}

AreaObj* AreaObjMgr::find_in(const TVec3f& rVec) const {
    AreaObj* const* Begin = mArray.begin();
    AreaObj* const* End = mArray.end();
    AreaObj* const* p = std::rfind_if(
        End - 1, Begin - 1,
        std::binder2nd< std::const_mem_fun1_t< bool, AreaObj, const TVec3f& >, const TVec3f& >(std::mem_func(&AreaObj::isInVolume), rVec));

    p = (p == Begin - 1 ? End : p);

    if (p != mArray.end()) {
        return *p;
    }

    return nullptr;
}

namespace NativeOriginalStageComposition {
int scenarioDreamerDeadCountAreaTupleIndex(const JMapInfoIter& iter, ScenarioDreamerDeadCountAreaProfile& out) {
    return NativeScenarioDreamerDeadCountAreaDetail::match(iter, out);
}
int scenarioNonSleepAreaTupleIndex(const JMapInfoIter& iter, ScenarioNonSleepAreaProfile& out) {
    return NativeScenarioNonSleepAreaDetail::match(iter, out);
}
bool readAreaShape(const JMapInfoIter& iter, int& raw, int& nativeType) {
    raw = -1; iter.getValue<s32>("AreaShapeNo", &raw);
    switch (raw) {
    case 0: nativeType = AreaForm::Type_Cube2; return true;
    case 1: nativeType = AreaForm::Type_Cube1; return true;
    case 2: nativeType = AreaForm::Type_Sphere; return true;
    case 3: nativeType = AreaForm::Type_Cylinder; return true;
    case 4: nativeType = AreaForm::Type_Bowl; return true;
    default: return false;
    }
}
bool areaInitFieldsSupported(const JMapInfoIter& iter) {
    ScenarioSpinGuidanceAreaProfile scenario;
    if (scenarioSpinGuidanceAreaTupleIndex(iter, scenario) >= 0) return true;
    s32 priority = -1, follow = -1, awake = -1, arg0 = -1, switchA = -1, switchB = -1;
    iter.getValue<s32>("Priority", &priority);
    iter.getValue<s32>("FollowId", &follow);
    iter.getValue<s32>("SW_AWAKE", &awake);
    iter.getValue<s32>("Obj_arg0", &arg0);
    iter.getValue<s32>("SW_A", &switchA);
    iter.getValue<s32>("SW_B", &switchB);
    return priority == -1 && follow == -1 && awake == -1 && arg0 == -1 && switchA == -1 && switchB == -1;
}
}

namespace NativeOriginalStageComposition {
SwitchAreaStatus inspectSwitchArea(const JMapInfoIter& iter, SwitchAreaFields& out) {
    out = {};
    const char* name = nullptr;
    MR::getObjectName(&name, iter);
    if (!requested() || !name || std::strcmp(name, "SwitchArea")) return SwitchAreaStatus::WrongName;
    ScenarioSwitchAreaProfile scenarioProfile;
    const bool scenario = scenarioSwitchAreaTupleIndex(iter, scenarioProfile) >= 0;
    if (!readAreaShape(iter, out.rawForm, out.nativeForm) ||
        (out.rawForm != 0 && out.rawForm != 3 && !(scenario && out.rawForm == 2)))
        return SwitchAreaStatus::UnsupportedShape;
    const char* args[] = {"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7"};
    for (unsigned i = 0; i < 8; ++i) iter.getValue<s32>(args[i], &out.args[i]);
    iter.getValue<s32>("Priority", &out.priority);
    iter.getValue<s32>("FollowId", &out.follow);
    iter.getValue<s32>("SW_AWAKE", &out.awake);
    iter.getValue<s32>("SW_APPEAR", &out.appear);
    iter.getValue<s32>("SW_A", &out.switchA);
    iter.getValue<s32>("SW_B", &out.switchB);
    if ((out.args[0] != -1 && out.args[0] != 0) || (out.args[1] != -1 && out.args[1] != 0) ||
        out.priority != -1 || out.follow != -1 || out.awake != -1 || out.appear != -1)
        return SwitchAreaStatus::UnsupportedFields;
    for (unsigned i = 2; i < 8; ++i)
        if (out.args[i] != -1) return SwitchAreaStatus::UnsupportedFields;
    // Source G2 and native owners use actual local/global BitFlag128. Zero is a valid switch ID.
    const s32 bitA = out.switchA >= 1000 ? out.switchA - 1000 : out.switchA;
    if (bitA < 0 || bitA >= 128 || (out.switchB != -1 && out.switchB != 0 && out.switchB != 1))
        return SwitchAreaStatus::UnsupportedSwitch;
    return SwitchAreaStatus::Qualified;
}
bool switchAreaManagerFresh() {
    const bool areaExists = MR::isExistSceneObj(SceneObj_AreaObjContainer);
    const auto* switchOwner = MR::isExistSceneObj(SceneObj_StageSwitchContainer) ?
        MR::getSceneObj<StageSwitchContainer>(SceneObj_StageSwitchContainer) : nullptr;
    // Existing whole container table has the exact SwitchArea key/capacity; no G2 numeric SceneObj slot is used.
    const auto* container = areaExists ? MR::getAreaObjContainer() : nullptr;
    const auto* manager = container ? container->getManager("SwitchArea") : nullptr;
    const bool fresh = switchOwner && manager && manager->mName && std::strcmp(manager->mName, "SwitchArea") == 0 &&
        manager->_18 == 64 && manager->getNumAreaObj() == 0;
    if (!fresh) OSReport("[native-stage-composition-switch-owner] areaContainer=%p stageSwitchOwner=%p manager=%p name=%s capacity=%d entries=%d\n",
        container, switchOwner, manager, manager && manager->mName ? manager->mName : "(none)",
        manager ? manager->_18 : -1, manager ? manager->getNumAreaObj() : -1);
    return fresh;
}
}

namespace NativeOriginalStageComposition {
MessageAreaStatus inspectMessageArea(const JMapInfoIter& iter, MessageAreaFields& out) {
    out = {};
    const char* name = nullptr;
    MR::getObjectName(&name, iter);
    if (!requested() || !name || std::strcmp(name, "MessageArea")) return MessageAreaStatus::WrongName;
    ScenarioMessageAreaProfile scenarioProfile;
    const bool scenario = scenarioMessageAreaTupleIndex(iter, scenarioProfile) >= 0;
    if (!readAreaShape(iter, out.rawForm, out.nativeForm) ||
        (out.rawForm != 0 && !(scenario && out.rawForm == 3)))
        return MessageAreaStatus::UnsupportedShape;
    const char* args[] = {"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7"};
    for (unsigned i = 0; i < 8; ++i) iter.getValue<s32>(args[i], &out.args[i]);
    iter.getValue<s32>("Priority", &out.priority);
    iter.getValue<s32>("FollowId", &out.follow);
    iter.getValue<s32>("SW_AWAKE", &out.awake);
    iter.getValue<s32>("SW_APPEAR", &out.appear);
    iter.getValue<s32>("SW_A", &out.switchA);
    iter.getValue<s32>("SW_B", &out.switchB);
    // Exact two original ScenarioHigh tuples; SDI separately proves phase/owner/buffer.
    if (scenario) return MessageAreaStatus::Qualified;
    // These are the actual signed selectors in the seven Common rows, not message IDs resolved at init.
    const bool selectorSupported = out.args[0] == 0 || out.args[0] == 1 || out.args[0] == 6 ||
        out.args[0] == 10 || out.args[0] == 20 || out.args[0] == 30;
    if (!selectorSupported || out.priority != -1 || out.follow != -1 || out.awake != -1 ||
        out.appear != -1 || out.switchA != -1 || out.switchB != -1)
        return MessageAreaStatus::UnsupportedFields;
    for (unsigned i = 1; i < 8; ++i)
        if (out.args[i] != -1) return MessageAreaStatus::UnsupportedFields;
    return MessageAreaStatus::Qualified;
}
bool messageAreaManagerFresh() {
    const auto* container = MR::isExistSceneObj(SceneObj_AreaObjContainer) ? MR::getAreaObjContainer() : nullptr;
    const auto* manager = container ? container->getManager("MessageArea") : nullptr;
    const bool fresh = manager && manager->mName && std::strcmp(manager->mName, "MessageArea") == 0 &&
        manager->_18 == 16 && manager->getNumAreaObj() == 0;
    if (!fresh) OSReport("[native-stage-composition-message-owner] areaContainer=%p manager=%p name=%s capacity=%d entries=%d\n",
        container, manager, manager && manager->mName ? manager->mName : "(none)",
        manager ? manager->_18 : -1, manager ? manager->getNumAreaObj() : -1);
    return fresh;
}
}

namespace NativeOriginalStageComposition {
int scenarioViewGroupTupleIndex(const JMapInfoIter& iter) {
    return ScenarioViewProfileDetail::exactTupleIndex(iter);
}
GenericVolumeStatus inspectGenericVolume(const JMapInfoIter& iter, GenericVolumeFields& out) {
    out = {};
    const char* name = nullptr;
    MR::getObjectName(&name, iter);
    if (!requested() || !name) return GenericVolumeStatus::WrongName;
    if (std::strcmp(name, "ViewGroupCtrlArea") == 0) out.kind = GenericVolumeKind::ViewGroup;
    else if (std::strcmp(name, "ForbidSupportTicoArea") == 0) out.kind = GenericVolumeKind::ForbidSupport;
    else return GenericVolumeStatus::WrongName;
    if (!readAreaShape(iter, out.rawForm, out.nativeForm) ||
        (out.kind == GenericVolumeKind::ViewGroup && out.rawForm != 0 && out.rawForm != 1 && out.rawForm != 3) ||
        (out.kind == GenericVolumeKind::ForbidSupport && out.rawForm != 3))
        return GenericVolumeStatus::UnsupportedShape;
    const char* args[] = {"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7"};
    for (unsigned i = 0; i < 8; ++i) iter.getValue<s32>(args[i], &out.args[i]);
    iter.getValue<s32>("Priority", &out.priority);
    iter.getValue<s32>("FollowId", &out.follow);
    iter.getValue<s32>("SW_AWAKE", &out.awake);
    iter.getValue<s32>("SW_APPEAR", &out.appear);
    iter.getValue<s32>("SW_A", &out.switchA);
    iter.getValue<s32>("SW_B", &out.switchB);
    if (out.priority != -1 || out.follow != -1 || out.awake != -1 || out.switchA != -1 || out.switchB != -1)
        return GenericVolumeStatus::UnsupportedFields;
    if (out.kind == GenericVolumeKind::ViewGroup) {
        // Exact nine original root LayerA tuples; SDI separately proves ScenarioHigh/owner/buffer.
        if (scenarioViewGroupTupleIndex(iter) >= 0) return GenericVolumeStatus::Qualified;
        const bool groupSupported = out.args[0] == 25 || out.args[0] == 43 || out.args[0] == 60 ||
            out.args[0] == 80 || out.args[0] == 110;
        if (!groupSupported || (out.args[1] != -1 && out.args[1] != 1 && out.args[1] != 2) || out.appear != -1)
            return GenericVolumeStatus::UnsupportedFields;
        for (unsigned i = 2; i < 8; ++i)
            if (out.args[i] != -1) return GenericVolumeStatus::UnsupportedFields;
    } else {
        if (out.appear != 61) return GenericVolumeStatus::UnsupportedFields;
        for (unsigned i = 0; i < 8; ++i)
            if (out.args[i] != -1) return GenericVolumeStatus::UnsupportedFields;
    }
    return GenericVolumeStatus::Qualified;
}
}

namespace NativeOriginalStageComposition {
static bool commonCameraArgumentsSupported(const int* args) {
    const bool id = args[0] == 0 || args[0] == 1 || args[0] == 2 || args[0] == 3 || args[0] == 4 ||
        args[0] == 5 || args[0] == 9 || args[0] == 10 || args[0] == 13 || args[0] == 15 ||
        args[0] == 20 || args[0] == 71 || args[0] == 80;
    const bool priority = args[2] == 0 || args[2] == 1 || args[2] == 4 || args[2] == 14 || args[2] == 51 ||
        args[2] == 60 || args[2] == 70 || args[2] == 80 || args[2] == 8002 || args[2] == 8003;
    if (!id || !priority || args[1] != -1 || args[3] != -1) return false;
    for (unsigned i = 4; i < 8; ++i) if (args[i] != -1) return false;
    return true;
}
bool cameraArgumentsSupported(const int* args) {
    return args && (commonCameraArgumentsSupported(args) || scenarioCameraArgumentsSupported(args));
}
int scenarioCameraAreaTupleIndex(const JMapInfoIter& iter, ScenarioCameraAreaProfile& out) {
    return NativeScenarioCameraAreaDetail::match(iter, out);
}
bool scenarioCameraArgumentsSupported(const int* args) {
    return NativeScenarioCameraAreaDetail::arguments(args);
}
CameraAreaStatus inspectCameraArea(const JMapInfoIter& iter, CameraAreaFields& out) {
    out = {};
    const char* name = nullptr;
    MR::getObjectName(&name, iter);
    if (!requested() || !name || std::strcmp(name, "CameraArea")) return CameraAreaStatus::WrongName;
    ScenarioCameraAreaProfile scenario;
    if (scenarioCameraAreaTupleIndex(iter, scenario) >= 0) {
        // Only exact original ScenarioHigh candidates; caller still proves owner/member/queue.
        if (!readAreaShape(iter, out.rawForm, out.nativeForm)) return CameraAreaStatus::UnsupportedShape;
        for (unsigned i = 0; i < 4; ++i) {
            const char* keys[] = {"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3"};
            if (!iter.getValue(keys[i], &out.args[i])) return CameraAreaStatus::UnsupportedFields;
        }
        iter.getValue("FollowId", &out.follow);iter.getValue("SW_AWAKE", &out.awake);
        iter.getValue("SW_APPEAR", &out.appear);iter.getValue("SW_A", &out.switchA);iter.getValue("SW_B", &out.switchB);
        iter.getValue("Validity", &out.validity);
        return CameraAreaStatus::Qualified;
    }
    if (!readAreaShape(iter, out.rawForm, out.nativeForm) || (out.rawForm != 0 && out.rawForm != 1 && out.rawForm != 3))
        return CameraAreaStatus::UnsupportedShape;
    const char* args[] = {"Obj_arg0","Obj_arg1","Obj_arg2","Obj_arg3","Obj_arg4","Obj_arg5","Obj_arg6","Obj_arg7"};
    for (unsigned i = 0; i < 4; ++i)
        if (!iter.getValue<s32>(args[i], &out.args[i])) return CameraAreaStatus::UnsupportedFields;
    // Original CameraCubeInfo omits these columns; retain the source/default -1 values.
    for (unsigned i = 4; i < 8; ++i)
        if (iter.getValue<s32>(args[i], &out.args[i])) return CameraAreaStatus::UnsupportedFields;
    if (iter.getValue<s32>("Priority", &out.priority)) return CameraAreaStatus::UnsupportedFields;
    iter.getValue<s32>("FollowId", &out.follow);
    iter.getValue<s32>("SW_AWAKE", &out.awake);
    iter.getValue<s32>("SW_APPEAR", &out.appear);
    iter.getValue<s32>("SW_A", &out.switchA);
    iter.getValue<s32>("SW_B", &out.switchB);
    if (!iter.getValue("Validity", &out.validity) || !out.validity || std::strcmp(out.validity, "Valid") ||
        !commonCameraArgumentsSupported(out.args) || out.follow != -1 || out.awake != -1 ||
        out.switchA != -1 || out.switchB != -1 || (out.appear != -1 && out.appear != 1127))
        return CameraAreaStatus::UnsupportedFields;
    // The sole source global appear belongs to this real owner/table row, never a local rewrite.
    if (out.appear == 1127) {
        s32 id = -1;
        iter.getValue<s32>("l_id", &id);
        // Holder/zone provenance is checked by SDI against its real table owner before publication.
        if (iter.mIndex != 5 || id != 17 || out.args[0] != 13)
            return CameraAreaStatus::UnsupportedFields;
    }
    return CameraAreaStatus::Qualified;
}
bool cameraAreaManagerFresh() {
    const auto* container = MR::isExistSceneObj(SceneObj_AreaObjContainer) ? MR::getAreaObjContainer() : nullptr;
    const auto* manager = container ? container->getManager("CubeCamera") : nullptr;
    const bool switchOwner = MR::isExistSceneObj(SceneObj_StageSwitchContainer);
    const bool fresh = switchOwner && manager && manager->mName && std::strcmp(manager->mName, "CubeCamera") == 0 &&
        manager->_18 == 160 && manager->getNumAreaObj() == 0;
    if (!fresh) OSReport("[native-stage-composition-camera-owner] areaContainer=%p manager=%p name=%s capacity=%d entries=%d switchOwner=%d\n",
        container, manager, manager && manager->mName ? manager->mName : "(none)",
        manager ? manager->_18 : -1, manager ? manager->getNumAreaObj() : -1, switchOwner);
    return fresh;
}
}

namespace NativeOriginalStageComposition {
int scenarioMessageAreaTupleIndex(const JMapInfoIter& row,ScenarioMessageAreaProfile& out) {
    return NativeScenarioMessageAreaDetail::match(row,out);
}
}

namespace NativeOriginalStageComposition {
int scenarioSwitchAreaTupleIndex(const JMapInfoIter& row,ScenarioSwitchAreaProfile& out) {
    return NativeScenarioSwitchAreaDetail::match(row,out);
}
}

namespace NativeOriginalStageComposition {
int scenarioSpinGuidanceAreaTupleIndex(const JMapInfoIter& row, ScenarioSpinGuidanceAreaProfile& out) {
    return NativeScenarioSpinGuidanceAreaDetail::match(row, out);
}
}

namespace NativeOriginalStageComposition {
int scenarioDeathAreaTupleIndex(const JMapInfoIter& row, ScenarioDeathAreaProfile& out) {
    return NativeScenarioDeathAreaDetail::match(row, out);
}
}

namespace NativeOriginalStageComposition {
int scenarioDepthOfFieldAreaTupleIndex(const JMapInfoIter& row, ScenarioDepthOfFieldAreaProfile& out) {
    return NativeScenarioDepthOfFieldAreaDetail::match(row, out);
}
}
