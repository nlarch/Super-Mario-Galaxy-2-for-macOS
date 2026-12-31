#include <cstdlib>
#include <cstdio>
#include <cstdint>
#include "NativeSceneMessages.hpp"
namespace NativeSceneMessages {
Status selectFlow(MessageHolder&,std::int32_t zone,const char* label,bool zoneBound,Binding&);
const void* flowEntry(const Binding&,const char* label);
const void* flowNode(const Binding&,std::uint16_t index);
const void* flowBranch(const Binding&,const void* node,bool yes);
bool flowMessage(const Binding&,std::uint16_t index,TalkMessageInfo&);
bool flowMessage(const Binding&,const char* label,TalkMessageInfo&);
inline std::uint16_t flowHalf(const void* node,int at){const auto* p=static_cast<const std::uint8_t*>(node)+at;return std::uint16_t((p[0]<<8)|p[1]);}
inline std::uint32_t flowWord(const void* node,int at){return (std::uint32_t(flowHalf(node,at))<<16)|flowHalf(node,at+2);}
}
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/NPC/TalkMessageCtrl.cpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/AreaObj/MessageArea.hpp"
#include "Game/LiveActor/ActorCameraInfo.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/NPC/TalkDirector.hpp"
#include "Game/NPC/TalkMessageFunc.hpp"
#include "Game/NPC/TalkMessageInfo.hpp"
#include "Game/NPC/TalkNodeCtrl.hpp"
#include "Game/Scene/SceneObjHolder.hpp"
#include "Game/System/MessageHolder.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
#include "Game/Util/ActorMovementUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/AreaObjUtil.hpp"
#include "Game/Util/CameraUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MtxUtil.hpp"
#include "Game/Util/NPCUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/TalkUtil.hpp"
#include <JSystem/JGeometry/TMatrix.hpp>
#include <JSystem/JGeometry/TVec.hpp>
#include <revolution/mtx.h>

#include "NativeSceneMessages.hpp"
#include "Game/System/MessageHolder.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/Util/SystemUtil.hpp"
#include <revolution/os.h>

namespace {
using NativeSceneMessages::flowHalf;
using NativeSceneMessages::flowWord;
bool bound(const TalkMessageCtrl* ctrl) { return ctrl->mNodeCtrl->mNativeSceneBinding.file!=nullptr; }
// Conditions de 0x8037AFB0.
bool branchCondition(TalkMessageCtrl* ctrl,const TalkNode* branch) {
    const u16 argument=flowHalf(branch,8);
    switch(flowHalf(branch,6)) {
    case 1: return ctrl->mBranchFunc ? ctrl->mBranchFunc->operator()(argument) : true;
    case 2: return MR::isNearPlayerAnyTime(ctrl->mHostActor,ctrl->mTalkDistance);
    case 3: return MR::isOnSwitchA(ctrl->mHostActor);
    case 4: return MR::isOnSwitchB(ctrl->mHostActor);
    case 5: return MR::isPlayerElementModeNormal();
    case 6: return MR::isPlayerElementModeBee();
    case 7: return MR::isPlayerElementModeTeresa();
    case 8: return MR::isStageStatePowerStarAppeared();
    case 9: return MR::isPlayerLuigi();
    case 10: return MR::isTimeKeepDemoActive();
    case 11: return MR::isOnMessageAlreadyRead(static_cast<s8>(argument));
    case 13: return ctrl->_3C!=0;
    // 12 : fin a 120 etoiles, 14/15/16 : Yoshi, nuage, rocher. Aucune n'est utilisee par les
    // flux de ce niveau et le moteur G1 n'a pas ces etats.
    case 12: return true;
    default: return false;
    }
}
void requireSceneCtrl(const TalkMessageCtrl* ctrl) {
    if(!ctrl || !ctrl->mNodeCtrl || !ctrl->mNodeCtrl->mNativeSceneBinding.file) return;
    auto* objects=MR::getGameSystemObjHolder();
    if(!objects || !objects->mMessageHolder)
        OSPanic(__FILE__,__LINE__,"Talk requires current MessageHolder");
    const auto status=NativeSceneMessages::validate(*objects->mMessageHolder,ctrl->mNodeCtrl->mNativeSceneBinding);
    if(status!=NativeSceneMessages::Status::Ok)
        OSPanic(__FILE__,__LINE__,"Talk stale scene-message binding: %s",NativeSceneMessages::statusName(status));
}
}
TalkMessageCtrl::TalkMessageCtrl(LiveActor* pHost, const TVec3f& rArg2, MtxPtr pArg3)
    : NameObj("\211\357\230\142\220\247\214\344"), mHostActor(pHost), mNodeCtrl(), mZoneID(-1), _1C(0.0f, 0.0f, 0.0f), mMsgBalloonFollowOffs(rArg2), mTalkDistance(240.0f),
      _3C(), mIsOnReadNodeAuto(true), mAlreadyDoneFlags(), mIsStartOnlyFront(), mCameraInfo(), mBranchFunc(), mEventFunc(), mAnimeFunc(), mKillFunc(),
      mMtx(pArg3), mIsOnRootNodeAuto(), _18(), mTagArg(nullptr, CustomTagArg::Type_Uninitialized) {
    mTagArg.mArgType = CustomTagArg::Type_Uninitialized;
    mTagArg.mIntArg = 0;
    MR::createSceneObj(SceneObj_TalkDirector);
    TalkFunction::registerTalkSystem(this);
    mZoneID = MR::getCurrentPlacementZoneId();
}

bool TalkMessageCtrl::inMessageArea() const {
    requireSceneCtrl(this);
    s8 messageInfoEnumByte = mNodeCtrl->mMessageInfo._A;
    s32 messageInfoEnum = mNodeCtrl->mMessageInfo._A;
    s32 zoneID = mZoneID;

    if (messageInfoEnumByte < 0) {
        return false;
    }

    TVec3f* playerPos = MR::getPlayerCenterPos();
    MessageArea* areaObj = (MessageArea*)MR::getAreaObj("MessageArea", *playerPos);
    if (areaObj != nullptr && messageInfoEnum == areaObj->mObjArg0 && zoneID == areaObj->mZoneID) {
        return true;
    }

    return false;
}

void TalkMessageCtrl::startCamera(s32 a1) {
    requireSceneCtrl(this);
    TalkMessageInfo* inf = &mNodeCtrl->mMessageInfo;
    if (inf->isCameraNormal()) {
        MR::startNPCTalkCamera(this, mHostActor->getBaseMtx(), 1.0f, a1);
    } else if (inf->isCameraEvent()) {
        if (inf->mCameraSetID) {
            mCameraInfo->mCameraSetID = inf->mCameraSetID;
            MR::startMultiActorCameraNoTarget(mHostActor, mCameraInfo, "\211\357\230\142", a1);
        }
    }
}

TalkMessageCtrl::~TalkMessageCtrl() {
}

void TalkMessageCtrl::createMessage(const JMapInfoIter& rIter, const char* pName) {
    requireSceneCtrl(this);
    mNodeCtrl = new TalkNodeCtrl();
    mNodeCtrl->createFlowNode(this, rIter, pName, &mCameraInfo);

    if (mNodeCtrl->mCurrentNode != nullptr) {
        mAlreadyDoneFlags = MR::setupAlreadyDoneFlag((const char*)mNodeCtrl->_0, rIter, &_3C);
    } else {
        _3C = 1;
    }
}

namespace {
    bool isNodeEventContinue(const MessageSystem::FlowNodeEvent* pArg) NO_INLINE {
        return pArg->mEventType <= 4 && (1 << pArg->mEventType & 0x15);
    }
}  // namespace

void TalkMessageCtrl::createMessageDirect(const JMapInfoIter& rIter, const char* pName) {
    requireSceneCtrl(this);
    mNodeCtrl = new TalkNodeCtrl();
    mNodeCtrl->createFlowNodeDirect(this, rIter, pName, &mCameraInfo);
    if (bound(this) && MR::isValidInfo(rIter) && mNodeCtrl->mCurrentNode != nullptr) {
        mAlreadyDoneFlags = MR::setupAlreadyDoneFlag((const char*)mNodeCtrl->_0, rIter, &_3C);
    } else {
        _3C = 1;
    }
}

bool TalkMessageCtrl::rootNodeEve() {
    requireSceneCtrl(this);
    TalkNodeCtrl* nodeCtrl = mNodeCtrl;
    TalkNode* nodeEvent = nodeCtrl->getCurrentNodeEvent();
    if (nodeEvent == nullptr) {
        return true;
    }

    if (bound(this)) {
        const u32 argument = flowWord(nodeEvent, 8);
        const u16 type = flowHalf(nodeEvent, 4);
        fprintf(stderr, "[msg-event] label=%s type=%u arg=%u\n", nodeCtrl->_0, type, argument);
        switch (type) {
        case 0:
        case 1:
            if (mEventFunc == nullptr) return true;
            if (!mEventFunc->operator()(argument)) return false;
            break;
        case 3:
            rootNodePst();
            return true;
        case 4:
            if (mAnimeFunc == nullptr) return true;
            if (!mAnimeFunc->operator()(argument)) return false;
            break;
        case 5: MR::onSwitchA(mHostActor); break;
        case 6: MR::onSwitchB(mHostActor); break;
        case 7:
            if (mKillFunc == nullptr) OSPanic(__FILE__, __LINE__, "flux : evenement 7 sans killFunc [%s]", nodeCtrl->_0);
            if (!mKillFunc->operator()(argument)) return false;
            break;
        case 8: MR::offSwitchA(mHostActor); break;
        case 9: MR::offSwitchB(mHostActor); break;
        // 10 et 11 : bec de la bulle (0x800614E0, 0x80061500), absent de la bulle G1 et inutilise ici.
        }
        const bool exists = nodeCtrl->isExistNextNode();
        rootNodePst();
        return !exists || nodeCtrl->getCurrentNodeEvent() == nullptr;
    }

    u8 groupID = nodeEvent->mGroupID;
    if (groupID <= 1) {
        if (mEventFunc == nullptr) {
            return true;
        }

        if (mEventFunc->operator()(nodeEvent->mUnknown) == false) {
            return false;
        }
    } else if (groupID == 4) {
        if (mAnimeFunc == nullptr) {
            return true;
        }

        if (mAnimeFunc->operator()(nodeEvent->mUnknown) == false) {
            return false;
        }
    } else if (groupID == 3) {
        rootNodePst();
        return true;
    } else if (groupID == 5) {
        MR::onSwitchA(mHostActor);
    } else if (groupID == 6) {
        MR::onSwitchB(mHostActor);
    } else if (groupID == 7) {
        if (mKillFunc->operator()(nodeEvent->mUnknown) == false) {
            return false;
        }
    }

    bool cond = nodeCtrl->isExistNextNode();
    rootNodePst();

    if (cond && nodeCtrl->getCurrentNodeEvent()) {
        return false;
    }

    return true;
}

void TalkMessageCtrl::rootNodePre(bool arg) {
    requireSceneCtrl(this);
    TalkNodeCtrl* control = mNodeCtrl;
    control->resetTempFlowNode();
    while (true) {
        TalkNode* branch = control->getCurrentNodeBranch();

        if (branch == nullptr) {
            if (arg) {
                return;
            }

            if (!isCurrentNodeContinue()) {
                return;
            }

            control->forwardFlowNode();
            continue;
        }

        if (bound(this)) {
            if (flowHalf(branch, 6) == 0) return;
            const bool taken = branchCondition(this, branch);
            fprintf(stderr, "[msg-branch] label=%s cond=%u yes=%d\n", control->_0, flowHalf(branch, 6), taken);
            control->forwardCurrentBranchNode(taken);
            continue;
        }

        bool cond = false;

        switch (branch->mIndex) {
        case 0:
            return;
        case 1:
            if (mBranchFunc == nullptr) {
                cond = true;
            } else {
                cond = mBranchFunc->operator()(branch->mNextIdx);
            }

            break;
        case 2:
            cond = MR::isNearPlayerAnyTime(mHostActor, mTalkDistance);
            break;
        case 3:
            cond = MR::isOnSwitchA(mHostActor);
            break;
        case 4:
            cond = MR::isOnSwitchB(mHostActor);
            break;
        case 5:
            cond = MR::isPlayerElementModeNormal();
            break;
        case 6:
            cond = MR::isPlayerElementModeBee();
            break;
        case 7:
            cond = MR::isPlayerElementModeTeresa();
            break;
        case 8:
            cond = MR::isStageStatePowerStarAppeared();
            break;
        case 9:
            cond = _3C != 0;
            break;
        case 10:
            cond = MR::isPlayerLuigi();
            break;
        case 11:
            cond = MR::isTimeKeepDemoActive();
            break;
        case 12:
            cond = MR::isOnMessageAlreadyRead(branch->mNextIdx);
            break;
        case 13:
            cond = MR::isMsgLedPattern();
            break;
        case 14:
            cond = TalkFunction::getBranchAstroGalaxyResult(branch->mNextIdx);
            break;
        }

        if (cond) {
            control->forwardCurrentBranchNode(true);
            continue;
        }

        control->forwardCurrentBranchNode(false);
    }
}

void TalkMessageCtrl::rootNodePst() {
    requireSceneCtrl(this);
    TalkNodeCtrl* ctrl = mNodeCtrl;
    if (!ctrl->isExistNextNode()) {
        ctrl->resetFlowNode();
    } else {
        ctrl->forwardFlowNode();
    }

    ctrl->recordTempFlowNode();
}

bool TalkMessageCtrl::isCurrentNodeContinue() const {
    requireSceneCtrl(this);
    TalkNode* nodeEvent = mNodeCtrl->getCurrentNodeEvent();

    if (nodeEvent == nullptr) {
        return false;
    }

    if (bound(this)) {
        const u16 type = flowHalf(nodeEvent, 4);
        return type < 5 && ((1 << type) & 0x15) != 0;
    }

    return isNodeEventContinue((MessageSystem::FlowNodeEvent*)nodeEvent);
}

void TalkMessageCtrl::rootNodeSel(bool a1) {
    requireSceneCtrl(this);
    TalkNodeCtrl* ctrl = mNodeCtrl;
    ctrl->forwardFlowNode();

    if (a1) {
        ctrl->forwardCurrentBranchNode(true);
    } else {
        ctrl->forwardCurrentBranchNode(false);
    }

    ctrl->recordTempFlowNode();
}

void TalkMessageCtrl::registerBranchFunc(const TalkMessageFuncBase& rFunc) {
    requireSceneCtrl(this);
    mBranchFunc = rFunc.clone();
}

void TalkMessageCtrl::registerEventFunc(const TalkMessageFuncBase& rFunc) {
    requireSceneCtrl(this);
    mEventFunc = rFunc.clone();
}

void TalkMessageCtrl::registerAnimeFunc(const TalkMessageFuncBase& rFunc) {
    requireSceneCtrl(this);
    mAnimeFunc = rFunc.clone();
}

void TalkMessageCtrl::registerKillFunc(const TalkMessageFuncBase& rFunc) {
    requireSceneCtrl(this);
    mKillFunc = rFunc.clone();
}

void TalkMessageCtrl::readMessage() {
    requireSceneCtrl(this);
    if (mIsOnReadNodeAuto) {
        mNodeCtrl->readMessage();
    }

    if (!_3C) {
        MR::updateAlreadyDoneFlag(mAlreadyDoneFlags, 1);
    }
}

bool TalkMessageCtrl::isSelectYesNo() const {
    requireSceneCtrl(this);
    TalkNode* node = mNodeCtrl->getNextNodeBranch();
    if (bound(this)) {
        if (node == nullptr || flowHalf(node, 6) != 0) return false;
        const u16 argument = flowHalf(node, 8);
        return argument != 2 && argument != 0xb && argument != 0xf && argument != 0x11;
    }

    if (node == nullptr || node->mIndex != 0) {
        return false;
    }

    switch (node->mNextIdx) {
    case 16:
        return false;
    case 14:
        return false;
    }

    return true;
}

u32 TalkMessageCtrl::getMessageID() const {
    requireSceneCtrl(this);
    TalkNodeCtrl* ctrl = mNodeCtrl;
    if (ctrl->getCurrentNodeMessage() != nullptr) {
        if (bound(this)) return flowHalf(ctrl->getCurrentNodeMessage(), 6);
        return ctrl->getCurrentNodeMessage()->mIndex;
    } else {
        return ctrl->mCurrentNodeIdx;
    }
}

bool TalkMessageCtrl::requestTalk() {
    requireSceneCtrl(this);
    return TalkFunction::requestTalkSystem(this, false);
}

bool TalkMessageCtrl::requestTalkForce() {
    requireSceneCtrl(this);
    return TalkFunction::requestTalkSystem(this, true);
}

bool TalkMessageCtrl::startTalk() {
    requireSceneCtrl(this);
    return TalkFunction::startTalkSystem(this, false, true, true);
}

bool TalkMessageCtrl::startTalkForce() {
    requireSceneCtrl(this);
    return TalkFunction::startTalkSystem(this, true, true, true);
}

bool TalkMessageCtrl::startTalkForcePuppetable() {
    requireSceneCtrl(this);
    return TalkFunction::startTalkSystem(this, true, true, false);
}

bool TalkMessageCtrl::startTalkForceWithoutDemo() {
    requireSceneCtrl(this);
    return TalkFunction::startTalkSystem(this, true, false, true);
}

bool TalkMessageCtrl::startTalkForceWithoutDemoPuppetable() {
    requireSceneCtrl(this);
    return TalkFunction::startTalkSystem(this, true, false, false);
}

bool TalkMessageCtrl::endTalk() {
    requireSceneCtrl(this);
    return TalkFunction::endTalkSystem(this);
}

bool TalkMessageCtrl::isNearPlayer(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(this);
    TVec3f* hostPos;
    TVec3f* ctrlHostPos;

    if (pCtrl == nullptr) {
        return true;
    }

    TVec3f* playerPos = MR::getPlayerPos();
    hostPos = &mHostActor->mPosition;
    ctrlHostPos = &pCtrl->mHostActor->mPosition;

    return hostPos->squared(*playerPos) < ctrlHostPos->squared(*playerPos);
}

const char* TalkMessageCtrl::getBranchID() const {
    requireSceneCtrl(this);
    TalkNode* node = mNodeCtrl->getNextNodeBranch();
    if (bound(this)) {
        static const char* const names[] = {"PichanRace","TicoShopExchange","TicoShopWhich","Dreamer","SuperDreamer","MuimuiPlay","ScoreAttackPlay","ScoreAttackContinue","GliBirdRide","TicoFatCoinGive","FireWoodBoxPlay","GliBirdTutorial","LuigiTalkNpc","KinopioBank","LuckeyRoom","MeisterTrade","TamakoroTutorial","MeisterConfirm"};
        if (node == nullptr || flowHalf(node, 6) != 0) return nullptr;
        const u16 argument = flowHalf(node, 8);
        return argument < sizeof(names) / sizeof(*names) ? names[argument] : nullptr;
    }

    if (node == nullptr || node->mIndex != 0) {
        return nullptr;
    }

    const char* result = nullptr;

    switch (node->mNextIdx) {
    case 0:
        result = "PenguinRace";
        break;
    case 1:
        result = "SwimmingSchool";
        break;
    case 2:
        result = "PenguinRace";
        break;
    case 3:
        result = "BombTimeAttackLv1";
        break;
    case 4:
        result = "PhantomTeresaRacer";
        break;
    case 5:
        result = "BombTimeAttackLv2";
        break;
    case 6:
        result = "TrialSurfingCoach";
        break;
    case 7:
        result = "TrialSurfingHowTo";
        break;
    case 8:
        result = "DeathPromenadeTeresaRacer";
        break;
    case 9:
        result = "RosettaFinalBattle";
        break;
    case 10:
        result = "CometTico";
        break;
    case 11:
        result = "TransformTico";
        break;
    case 12:
        result = "ChallengeSurfingCoach";
        break;
    case 13:
        result = "TicoShopExchange";
        break;
    case 14:
        result = "TicoShopWhich";
        break;
    case 15:
        result = "KinopioPurple";
        break;
    case 16:
        result = "CometTicoTell";
        break;
    case 17:
        result = "TrialTamakoroHowTo";
        break;
    case 18:
        result = "KnockOnTheDoor";
        break;
    case 19:
        result = "LedPattern";
        break;
    }

    return result;
}

bool TalkFunction::isShortTalk(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    return pCtrl->mNodeCtrl->mMessageInfo.isShortTalk();
}

bool TalkFunction::isComposeTalk(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    return pCtrl->mNodeCtrl->mMessageInfo.isComposeTalk();
}

bool TalkFunction::isSelectTalk(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    return pCtrl->mNodeCtrl->mNodeData == 0;
}

bool TalkFunction::isEventNode(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    return pCtrl->mNodeCtrl->isCurrentNodeEvent();
}

void TalkFunction::onTalkStateNone(TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    pCtrl->_18 = 0;
}

void TalkFunction::onTalkStateEntry(TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    pCtrl->_18 = 1;
}

void TalkFunction::onTalkStateEnableStart(TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    pCtrl->_18 = 2;
}

void TalkFunction::onTalkStateTalking(TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    pCtrl->_18 = 3;
}

void TalkFunction::onTalkStateEnableEnd(TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    pCtrl->_18 = 4;
}

TalkMessageInfo* TalkFunction::getMessageInfo(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    return &pCtrl->mNodeCtrl->mMessageInfo;
}

const PetariChar16* TalkFunction::getMessage(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    return (const PetariChar16*)pCtrl->mNodeCtrl->mMessageInfo._0;
}

const PetariChar16* TalkFunction::getSubMessage(const TalkMessageCtrl* pCtrl) {
    requireSceneCtrl(pCtrl);
    return (const PetariChar16*)pCtrl->mNodeCtrl->getSubMessage();
}

bool TalkMessageCtrl::isNearPlayer(f32 distance) const {
    requireSceneCtrl(this);
    if (mNodeCtrl->mMessageInfo.isNullTalk()) {
        return false;
    }

    if (mTalkDistance < 0.0f) {
        return true;
    }

    if (distance <= 0.0f) {
        distance = mTalkDistance;
        if (_18 == 2) {
            f32 scale = 2.0f;
            distance = distance * scale;
        }
    }

    TVec3f v2(mHostActor->mPosition);
    if (mMtx != nullptr) {
        v2.set< f32 >(mMtx[0][3], mMtx[1][3], mMtx[2][3]);
    }

    TVec3f v3;
    f32 f2 = MR::vecKillElement(v2 - *MR::getPlayerCenterPos(), mHostActor->mGravity, &v3);

    if (!(MR::abs(f2) > distance) && v3.squared() < distance * distance) {
        TalkMessageInfo* info = &mNodeCtrl->mMessageInfo;
        bool cond = info->mTalkType;
        if (mIsStartOnlyFront || info->isBalloonSign()) {
            TPos3f pos;
            pos.set(mHostActor->getBaseMtx());

            TVec3f v3;  // 0x2C
            pos.getZDir(v3);

            TVec3f v4;  // 0x20
            pos.getTrans(v4);
            v4 = *MR::getPlayerPos() - v4;

            f32 f3 = MR::vecKillElement(v4, v3, &v4);

            if (f3 > 0.0f) {
                return true;
            }
        } else {
            return true;
        }
    }

    return inMessageArea();
}

void TalkMessageCtrl::updateBalloonPos() {
    requireSceneCtrl(this);
    TMtx34f pos;
    pos.set(mHostActor->getBaseMtx());

    if (mMtx != nullptr) {
        pos.set(mMtx);
    }

    TPos3f tPos = MR::getCameraInvViewMtx();
    TVec3f v3;
    TVec3f nullVec(0.0f, 0.0f, 0.0f);
    MR::setMtxTrans(tPos, nullVec.x, nullVec.y, nullVec.z);
    MR::addTransMtxLocal(tPos, mMsgBalloonFollowOffs);

    v3.set< f32 >(pos[0][3], pos[1][3], pos[2][3]);
    v3.add(TVec3f(tPos[0][3], tPos[1][3], tPos[2][3]));
    MR::calcScreenPosition(&_1C, v3);
}
