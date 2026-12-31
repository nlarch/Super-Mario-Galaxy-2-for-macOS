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
#include <cstdlib>
#include <cstring>
namespace MR { bool isEqualStageName(const char*); }
static bool v1MessagesG2(){return std::getenv("PETARI_V1")&&std::getenv("PETARI_DIAG_PLACEMENT")&&(MR::isEqualStageName("MarioFaceShipGalaxy")||MR::isEqualStageName("PeachCastleGalaxy")||MR::isEqualStageName("WorldMap01Galaxy"));}
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/scene-message-flow-msbf-v1/v2/TalkNodeCtrl.cpp"
#include "Game/NPC/TalkNodeCtrl.hpp"
#include "Game/LiveActor/ActorCameraInfo.hpp"
#include "Game/LiveActor/Nerve.hpp"
#include "Game/NPC/TalkMessageInfo.hpp"
#include "Game/Screen/MessageTagSkipTagProcessor.hpp"
#include "Game/System/MessageHolder.hpp"
#include "Game/Util/ActorCameraUtil.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/EventUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include <cstdio>
#include "NativeSceneMessages.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/Util/SystemUtil.hpp"
#include <revolution/os.h>


namespace {
using NativeSceneMessages::flowHalf;
u16 nodeKind(const TalkNodeCtrl& control,const TalkNode* node) {
    return control.mNativeSceneBinding.file ? flowHalf(node,0) : (*node).mNodeType;
}
MessageHolder& sceneMessageHolder() {
    auto* objects=MR::getGameSystemObjHolder();
    if(!objects || !objects->mMessageHolder)
        OSPanic(__FILE__,__LINE__,"scene-message requires actual MessageHolder");
    return *objects->mMessageHolder;
}
void requireDirectBinding(const TalkNodeCtrl& control) {
    if(!control.mNativeSceneBinding.file) return;
    const auto status=NativeSceneMessages::validate(sceneMessageHolder(),control.mNativeSceneBinding);
    if(status!=NativeSceneMessages::Status::Ok)
        OSPanic(__FILE__,__LINE__,"scene-message stale TalkNodeCtrl: %s",NativeSceneMessages::statusName(status));
}
}

namespace {
void walkFlow(TalkNodeCtrl& control,TalkMessageCtrl* pMsgCtrl,const JMapInfoIter& rIter,ActorCameraInfo* pCamera,RecursiveHelper* pHelper,s32* pSwitchA,s32* pSwitchB);
void createFlow(TalkNodeCtrl& control,TalkMessageCtrl* pMsgCtrl,const JMapInfoIter& rIter,const char* pName,ActorCameraInfo** pCameraInf,bool zoneBound) {
    if(!pMsgCtrl || !pMsgCtrl->mHostActor || !pCameraInf)
        OSPanic(__FILE__,__LINE__,"scene-message requires actual host");
    NativeSceneMessages::Binding binding;
    const auto status=NativeSceneMessages::selectFlow(sceneMessageHolder(),pMsgCtrl->mZoneID,pName,zoneBound,binding);
    fprintf(stderr,"[diag-msg] zone=%d label=%s status=%s\n",pMsgCtrl->mZoneID,pName?pName:"(null)",NativeSceneMessages::statusName(status));
    if(status!=NativeSceneMessages::Status::Ok)
        OSPanic(__FILE__,__LINE__,"message manquant : label=%s zone=%d: %s",pName?pName:"(null)",pMsgCtrl->mZoneID,NativeSceneMessages::statusName(status));
    char* owned=new char[strlen(pName)+1];
    MR::copyString(owned,pName,strlen(pName)+1);
    control.mNativeSceneBinding=binding;
    control._0=owned;
    auto* entry=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowEntry(binding,pName)));
    control._38=control.mCurrentNode=control.mFlowNode=entry;
    if(entry) control.updateMessage();
    else NativeSceneMessages::flowMessage(binding,pName,control.mMessageInfo);
    *pCameraInf=MR::isValidInfo(rIter) ? new ActorCameraInfo(rIter) : new ActorCameraInfo(0,pMsgCtrl->mZoneID);
    RecursiveHelper helper;
    helper.mIndex=0;
    s32 switchA=-1,switchB=-1;
    walkFlow(control,pMsgCtrl,rIter,*pCameraInf,&helper,&switchA,&switchB);
    // 0x8037B9C0 : 0 lecture, 1 ecriture.
    if(switchA==0) MR::useStageSwitchReadA(pMsgCtrl->mHostActor,rIter);
    else if(switchA==1) MR::useStageSwitchWriteA(pMsgCtrl->mHostActor,rIter);
    if(switchB==0) MR::useStageSwitchReadB(pMsgCtrl->mHostActor,rIter);
    else if(switchB==1) MR::useStageSwitchWriteB(pMsgCtrl->mHostActor,rIter);
    control.resetFlowNode();
    fprintf(stderr,"[msg-create] label=%s entry=%d type=%u talk=%u balloon=%u camera=%u\n",pName,entry!=nullptr,control.mCurrentNode?flowHalf(control.mCurrentNode,0):0u,control.mMessageInfo.mTalkType,control.mMessageInfo.mBalloonType,control.mMessageInfo.mCameraType);
}
}

void TalkMessageHistory::entry(u16 msgID) {
    mHistory[mCount++] = msgID;
}

bool TalkMessageHistory::search(u16 msgID) const {
    for (s32 i = 0; i < mCount; i++) {
        if (mHistory[i] == msgID) {
            return true;
        }
    }

    return false;
}

TalkNodeCtrl::TalkNodeCtrl() : _0(), mCurrentNodeIdx(-1), mMessageInfo() {
    mHistory.mCount = 0;
    _38 = nullptr;
    mCurrentNode = nullptr;
    mNodeData = -1;
}

// Inexplicable 0x130 bytes large stack
void TalkNodeCtrl::createFlowNodeDirect(TalkMessageCtrl* pMsgCtrl, const JMapInfoIter& rIter, const char* pName, ActorCameraInfo** pCameraInf) {
    requireDirectBinding(*this);
    if((NativeOriginalStageComposition::requested()||v1MessagesG2())&&std::getenv("PETARI_DIAG_PLACEMENT")) {
        createFlow(*this,pMsgCtrl,rIter,pName,pCameraInf,false);
        return;
    }
    if((NativeOriginalStageComposition::requested()||v1MessagesG2())) {
        auto& holder=sceneMessageHolder();
        NativeSceneMessages::SceneToken token;
        auto status=NativeSceneMessages::sceneToken(holder,token);
        if(status!=NativeSceneMessages::Status::Ok)
            OSPanic(__FILE__,__LINE__,"scene-message no live owner: %s",NativeSceneMessages::statusName(status));
        // Only now may we borrow the published placement owner/zone.
        if(!pMsgCtrl || !pMsgCtrl->mHostActor || !pCameraInf || !MR::isValidInfo(rIter)
            || pMsgCtrl->mZoneID!=MR::getPlacedZoneId(rIter))
            OSPanic(__FILE__,__LINE__,"scene-message requires actual host/placement zone");
        NativeSceneMessages::Binding binding;
        TalkMessageInfo staged=mMessageInfo;
        status=NativeSceneMessages::selectDirect(holder,pMsgCtrl->mZoneID,pName,binding,staged);
        if(status!=NativeSceneMessages::Status::Ok)
            OSPanic(__FILE__,__LINE__,"scene-message select label=%s zone=%d: %s",
                pName?pName:"(null)",pMsgCtrl->mZoneID,NativeSceneMessages::statusName(status));
        char* owned=new char[strlen(pName)+1];
        MR::copyString(owned,pName,strlen(pName)+1);
        mNativeSceneBinding=binding; _0=owned; mMessageInfo=staged;
        _38=mCurrentNode=mFlowNode=nullptr;
        *pCameraInf=new ActorCameraInfo(rIter);
        RecursiveHelper helper;
        helper.mIndex=0;
        initNodeRecursive(pMsgCtrl,rIter,*pCameraInf,&helper);
        resetFlowNode();
        OSReport("[native-scene-talk-direct] control=%p host=%p epoch=%llu zone=%d label=%s current=%p initial=%p temporary=%p placementCamera=%d shortTalk=%u\n",
            this,pMsgCtrl->mHostActor,static_cast<unsigned long long>(binding.epoch),
            pMsgCtrl->mZoneID,_0,mCurrentNode,_38,mFlowNode,(*pCameraInf)->mCameraSetID,mMessageInfo.mTalkType);
        return;
    }

    TalkNode* node = MessageSystem::getSceneMessageData()->findNode(pName);
    _38 = node;
    mCurrentNode = node;
    mFlowNode = node;
    _0 = new char[strlen(pName) + 1];
    MR::copyString(_0, pName, strlen(pName) + 1);

    if (mCurrentNode == nullptr) {
        char* name = _0;
        MessageData* msgData = MessageSystem::getSceneMessageData();
        msgData->getMessageDirect(&mMessageInfo, name);
    } else {
        updateMessage();
    }

    if (mMessageInfo.isFlowTalk()) {
        forwardFlowNode();
        _38 = mCurrentNode;
        mFlowNode = mCurrentNode;
    }

    RecursiveHelper helper;
    helper.mIndex = 0;

    if (!MR::isValidInfo(rIter)) {
        *pCameraInf = new ActorCameraInfo(0, 0);
    } else {
        *pCameraInf = new ActorCameraInfo(rIter);
        initNodeRecursive(pMsgCtrl, rIter, *pCameraInf, &helper);
    }

    resetFlowNode();
}

void TalkNodeCtrl::resetFlowNode() {
    requireDirectBinding(*this);
    if (mCurrentNode != _38) {
        mCurrentNode = _38;
        mFlowNode = _38;
        updateMessage();
    }
}

void TalkNodeCtrl::resetTempFlowNode() {
    requireDirectBinding(*this);
    if (mCurrentNode != mFlowNode) {
        mCurrentNode = mFlowNode;
        updateMessage();
    }
}

void TalkNodeCtrl::recordTempFlowNode() {
    requireDirectBinding(*this);
    mFlowNode = mCurrentNode;
}

void TalkNodeCtrl::forwardFlowNode() {
    requireDirectBinding(*this);
    if(mNativeSceneBinding.file) {
        if(!mCurrentNode) return;
        const u16 type=flowHalf(mCurrentNode,0);
        if(type==1) mCurrentNode=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowNode(mNativeSceneBinding,flowHalf(mCurrentNode,8))));
        else if(type==3) mCurrentNode=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowNode(mNativeSceneBinding,flowHalf(mCurrentNode,6))));
        updateMessage();
        return;
    }
    TalkNode* node = mCurrentNode;

    if (node == nullptr) {
        return;
    }

    if (nodeKind(*this,node) == 1) {
        u16 idx = node->mNextIdx;
        MessageData* msg = MessageSystem::getSceneMessageData();
        mCurrentNode = msg->getNode(idx);
    } else if (nodeKind(*this,node) == 3) {
        u16 idx = node->mIndex;
        MessageData* msg = MessageSystem::getSceneMessageData();
        mCurrentNode = msg->getBranchNode(idx);
    }

    updateMessage();
}

bool TalkNodeCtrl::isExistNextNode() const {
    requireDirectBinding(*this);
    return getNextNode() != nullptr;
}

bool TalkNodeCtrl::isNextNodeMessage() const {
    requireDirectBinding(*this);
    TalkNode* next = getNextNode();

    if (next == nullptr || nodeKind(*this,next) != 1) {
        return false;
    }

    return true;
}

bool TalkNodeCtrl::isCurrentNodeEvent() const {
    requireDirectBinding(*this);
    return getCurrentNodeEvent() != nullptr;
}

TalkNode* TalkNodeCtrl::getNextNode() const {
    requireDirectBinding(*this);
    if(mNativeSceneBinding.file) {
        if(!mCurrentNode) return nullptr;
        const u16 type=flowHalf(mCurrentNode,0);
        const int at=type==1?8:type==3?6:type==4?4:-1;
        if(at<0) return nullptr;
        return static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowNode(mNativeSceneBinding,flowHalf(mCurrentNode,at))));
    }
    TalkNode* node = mCurrentNode;
    u16 idx;

    if (node == nullptr) {
        return nullptr;
    }

    if (nodeKind(*this,node) == 1) {
        idx = node->mNextIdx;
        if (idx != 0xFFFF) {
            return MessageSystem::getSceneMessageData()->getNode(idx);
        }
    } else if (nodeKind(*this,node) == 3) {
        idx = node->mIndex;
        MessageData* msg = MessageSystem::getSceneMessageData();

        if (msg->isValidBranchNode(idx)) {
            idx = node->mIndex;
            MessageData* msg = MessageSystem::getSceneMessageData();
            return msg->getBranchNode(idx);
        }
    }

    return nullptr;
}

TalkNode* TalkNodeCtrl::getNextNodeBranch() const {
    requireDirectBinding(*this);
    TalkNode* node = getNextNode();

    if (node == nullptr) {
        return nullptr;
    }

    return nodeKind(*this,node) != 2 ? nullptr : node;
}

TalkNode* TalkNodeCtrl::getCurrentNodeBranch() const {
    requireDirectBinding(*this);
    if (mCurrentNode != nullptr && nodeKind(*this,mCurrentNode) == 2) {
        return mCurrentNode;
    }

    return nullptr;
}

TalkNode* TalkNodeCtrl::getCurrentNodeMessage() const {
    requireDirectBinding(*this);
    if (mCurrentNode != nullptr && nodeKind(*this,mCurrentNode) == 1) {
        return mCurrentNode;
    }

    return nullptr;
}

TalkNode* TalkNodeCtrl::getCurrentNodeEvent() const {
    requireDirectBinding(*this);
    if (mCurrentNode != nullptr && nodeKind(*this,mCurrentNode) == 3) {
        return mCurrentNode;
    }

    return nullptr;
}

TalkNode* TalkNodeCtrl::getNextNodeEvent() const {
    requireDirectBinding(*this);
    TalkNode* node = getNextNode();

    if (node == nullptr) {
        return nullptr;
    }

    return nodeKind(*this,node) != 3 ? nullptr : node;
}

void TalkNodeCtrl::updateMessage() {
    requireDirectBinding(*this);
    if(mNativeSceneBinding.file) {
        if(mCurrentNode&&flowHalf(mCurrentNode,0)==4) {
            mCurrentNode=getNextNode();
            updateMessage();
            return;
        }
        if(!mCurrentNode) NativeSceneMessages::flowMessage(mNativeSceneBinding,_0,mMessageInfo);
        else if(flowHalf(mCurrentNode,0)==1) {
            const u16 index=flowHalf(mCurrentNode,6);
            NativeSceneMessages::flowMessage(mNativeSceneBinding,index,mMessageInfo);
            mCurrentNodeIdx=index;
            fprintf(stderr,"[msg-node] label=%s index=%u talk=%u balloon=%u camera=%u\n",_0,index,mMessageInfo.mTalkType,mMessageInfo.mBalloonType,mMessageInfo.mCameraType);
            const TalkNode* branch=getNextNodeBranch();
            mNodeData=branch?static_cast<s16>(flowHalf(branch,6)):s16(-1);
        } else mMessageInfo._0=nullptr;
        if(mMessageInfo.mTalkType==2&&(mHistory.search(static_cast<u16>(mCurrentNodeIdx))||(mMessageInfo._B!=-1&&MR::isOnMessageAlreadyRead(mMessageInfo._B))))
            mMessageInfo.mTalkType=0;
        return;
    }
    u16 idx;
    u8 groupID;
    TalkNode* cur = mCurrentNode;

    if (cur != nullptr) {
        if (nodeKind(*this,cur) != 1) {
            mMessageInfo._0 = 0;
        } else {
            idx = cur->mIndex;
            groupID = cur->mGroupID;
            MessageData* msg = MessageSystem::getSceneMessageData();
            msg->getMessage(&mMessageInfo, groupID, idx);
            mCurrentNodeIdx = cur->mIndex;

            TalkNode* nextBranchNode = getNextNodeBranch();

            if (nextBranchNode != nullptr) {
                mNodeData = nextBranchNode->mIndex;
            } else {
                mNodeData = -1;
            }
        }
    }

    if (mMessageInfo.isEventTalk()) {
        if (mHistory.search(mCurrentNodeIdx)) {
            mMessageInfo.mTalkType = 0;
        }

        s8 msgId = mMessageInfo._B;

        if (msgId != -1) {
            if (MR::isOnMessageAlreadyRead(msgId)) {
                mMessageInfo.mTalkType = 0;
            }
        }
    }
}

void TalkNodeCtrl::readMessage() {
    requireDirectBinding(*this);
    if (mNativeSceneBinding.file ? mMessageInfo.mTalkType==2 : mMessageInfo.isEventTalk()) {
        if (!mHistory.search(mCurrentNodeIdx)) {
            mHistory.entry(mCurrentNodeIdx);
        }

        mMessageInfo.mTalkType = 0;
    }

    if (mMessageInfo._B != -1) {
        MR::onMessageAlreadyRead(mMessageInfo._B);
    }
}

const PetariChar16* TalkNodeCtrl::getSubMessage() const {
    requireDirectBinding(*this);
    if(mNativeSceneBinding.file) {
        return nullptr;
    }
    const TalkMessageInfo info = mMessageInfo;

    if (*((PetariChar16*)info._0) != 0x1A) {
        return nullptr;
    }

    MessageEditorMessageTag messageTag = MessageEditorMessageTag((const PetariChar16*)&info._0[2]);

    if (((char*)messageTag.mMessage)[1] != 8 || messageTag.mMessage[1] != 0) {
        return nullptr;
    }

    TalkMessageInfo info2 = TalkMessageInfo();
    u16 param = messageTag.getParam32(0);

    if (MessageSystem::getSceneMessageData()->getMessage(&info2, 0, param)) {
        return (const PetariChar16*)info2._0;
    }

    return nullptr;
}

void TalkNodeCtrl::forwardCurrentBranchNode(bool storeCurrent) {
    requireDirectBinding(*this);
    if(mNativeSceneBinding.file) {
        mCurrentNode=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowBranch(mNativeSceneBinding,mCurrentNode,storeCurrent)));
        updateMessage();
        return;
    }
    TalkNode* cur = mCurrentNode;

    if (storeCurrent) {
        u16 group = cur->mNextGroup;
        MessageData* msg = MessageSystem::getSceneMessageData();
        mCurrentNode = msg->getBranchNode(group);
    } else {
        u16 group = cur->mNextGroup;
        MessageData* msg = MessageSystem::getSceneMessageData();
        mCurrentNode = msg->getBranchNode(group + 1);
    }

    updateMessage();
}

bool RecursiveHelper::hasNode(const TalkNode* pNode) const {
    for (int i = 0; i < mIndex; i++) {
        if (mStack[i] == pNode) {
            return true;
        }
    }

    return false;
}

void TalkNodeCtrl::createFlowNode(TalkMessageCtrl* pMsgCtrl, const JMapInfoIter& rIter, const char* pName, ActorCameraInfo** pCameraInf) {
    requireDirectBinding(*this);
    if((NativeOriginalStageComposition::requested()||v1MessagesG2())) {
        if(!pName)
            OSPanic(__FILE__,__LINE__,"scene-message needs real formatter input");
        const s32 messageId=MR::isValidInfo(rIter)?MR::getMessageID(rIter):-1;
        if(messageId==-2) return;
        char label[0x100];
        const int n=snprintf(label,sizeof(label),"%s%03d",pName,messageId);
        if(n<0 || static_cast<size_t>(n)>=sizeof(label))
            OSPanic(__FILE__,__LINE__,"scene-message label exceeds source buffer");
        if(std::getenv("PETARI_DIAG_PLACEMENT")) { createFlow(*this,pMsgCtrl,rIter,label,pCameraInf,true); return; }
        createFlowNodeDirect(pMsgCtrl,rIter,label,pCameraInf);
        return;
    }

    char buf[0x100];
    s32 msgID = MR::getMessageID(rIter);
    const char* zoneName = MR::getCurrentPlacementZoneName();
    snprintf(buf, sizeof(buf), "%s_%s%03d", zoneName, pName, msgID);
    createFlowNodeDirect(pMsgCtrl, rIter, buf, pCameraInf);
}

namespace {
void walkFlow(TalkNodeCtrl& control,TalkMessageCtrl* pMsgCtrl,const JMapInfoIter& rIter,ActorCameraInfo* pCamera,RecursiveHelper* pHelper,s32* pSwitchA,s32* pSwitchB) {
    if(pHelper->hasNode(control.mCurrentNode)) return;
    if(pHelper->mIndex>=64) OSPanic(__FILE__,__LINE__,"flow walk exceeds source stack");
    pHelper->mStack[pHelper->mIndex++]=control.mCurrentNode;
    if(control.mMessageInfo.isCameraEvent()) {
        pCamera->mCameraSetID=control.mMessageInfo.mCameraSetID;
        MR::initMultiActorCamera(pMsgCtrl->mHostActor,rIter,&pCamera,"\211\357\230\142");
    }
    if(control.getNextNodeBranch()==nullptr&&control.getCurrentNodeBranch()==nullptr) {
        if(control.getNextNodeEvent()==nullptr&&!control.isNextNodeMessage()) return;
        control.forwardFlowNode();
        if(const TalkNode* event=control.getCurrentNodeEvent()) {
            const u16 type=flowHalf(event,4);
            if(type==5||type==8) *pSwitchA=1;
            else if(type==6||type==9) *pSwitchB=1;
        }
        walkFlow(control,pMsgCtrl,rIter,pCamera,pHelper,pSwitchA,pSwitchB);
        return;
    }
    if(control.getNextNodeBranch()!=nullptr) control.forwardFlowNode();
    TalkNode* branch=control.getCurrentNodeBranch();
    if(branch) {
        const u16 condition=flowHalf(branch,6);
        if(condition==3&&*pSwitchA<0) *pSwitchA=0;
        else if(condition==4&&*pSwitchB<0) *pSwitchB=0;
    }
    control.forwardCurrentBranchNode(true);
    walkFlow(control,pMsgCtrl,rIter,pCamera,pHelper,pSwitchA,pSwitchB);
    control.mCurrentNode=branch;
    control.forwardCurrentBranchNode(false);
    walkFlow(control,pMsgCtrl,rIter,pCamera,pHelper,pSwitchA,pSwitchB);
}
}

void TalkNodeCtrl::initNodeRecursive(TalkMessageCtrl* pMsgCtrl, const JMapInfoIter& rIter, ActorCameraInfo* pCameraInf, RecursiveHelper* pHelper) {
    requireDirectBinding(*this);
    TalkNode* currentNode = mCurrentNode;

    if (pHelper->hasNode(currentNode)) {
        return;
    }

    pHelper->mStack[pHelper->mIndex++] = currentNode;

    if (mMessageInfo.isCameraEvent()) {
        pCameraInf->mCameraSetID = mMessageInfo.mCameraSetID;
        MR::initMultiActorCamera(pMsgCtrl->mHostActor, rIter, &pCameraInf, "\211\357\230\142");
    }

    TalkNode* nodeEvent = getCurrentNodeEvent();
    if (nodeEvent != nullptr) {
        if (nodeEvent->mGroupID == 5) {
            MR::needStageSwitchWriteA(pMsgCtrl->mHostActor, rIter);
        } else if (nodeEvent->mGroupID == 6) {
            MR::needStageSwitchWriteB(pMsgCtrl->mHostActor, rIter);
        }
    }

    TalkNode* nodeBranch = getCurrentNodeBranch();
    if (nodeBranch != nullptr) {
        if (nodeBranch->mIndex == 3) {
            MR::needStageSwitchReadA(pMsgCtrl->mHostActor, rIter);
        } else if (nodeBranch->mIndex == 4) {
            MR::needStageSwitchReadB(pMsgCtrl->mHostActor, rIter);
        }
    }

    TalkNode* nextNodeBranch = getNextNodeBranch();
    if (nextNodeBranch != nullptr || getCurrentNodeBranch() != nullptr) {
        if (getNextNodeBranch() != nullptr) {
            forwardFlowNode();
        }
        TalkNode* rememberNode = mCurrentNode;
        forwardCurrentBranchNode(true);
        initNodeRecursive(pMsgCtrl, rIter, pCameraInf, pHelper);
        mCurrentNode = rememberNode;
        forwardCurrentBranchNode(false);
        initNodeRecursive(pMsgCtrl, rIter, pCameraInf, pHelper);
        return;
    }

    TalkNode* nextNodeEvent = getNextNodeEvent();
    if (nextNodeEvent == nullptr && !isNextNodeMessage()) {
        return;
    }

    forwardFlowNode();
    initNodeRecursive(pMsgCtrl, rIter, pCameraInf, pHelper);
}
