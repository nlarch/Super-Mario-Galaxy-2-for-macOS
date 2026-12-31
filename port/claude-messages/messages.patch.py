# Chantier 7 : interpreteur de flux MSBF G2 et message manquant = erreur.
# A executer dans patches.py avant `def main()`, apres les autres patchs :
#   exec(open(str(BASE/"claude-messages/messages.patch.py"),encoding="utf-8").read())
# Utilise PATCHES, DIAG, COMP, WORK, BASE de patches.py. Adresses : main.dol SB4E01.
#
# Noeud MSBF G2 (12 octets, gros-boutiste), lu au DOL :
#   type +0 ; 1 message : index +6, suite +8 ; 2 branche : condition +6, argument +8, case +10 ;
#   3 evenement : type +4, suite +6, argument +8 (32 bits) ; 4 entree : suite +4.
# Les TalkNode* du port pointent directement sur ces octets : ne jamais lire leurs champs G1.

_LEGACY = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/NPC"
_MSG = COMP / "scene-message-flow-msbf-v1"

_API = b"""#include <cstdint>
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
"""

# La recherche de messages suit 0x8037BAD0 / 0x8037BB80 / 0x804C2E10 : fichier de la zone, puis
# messages communs de scene, puis messages de jeu. Jamais les autres zones.
PATCHES["NativeLmsHolder"]["edits"] += [
    (b"    Flow flow;\n};\nstruct State final {\n",
     b"    Flow flow;\n    const std::uint8_t* flw=nullptr;\n    std::uint16_t nodes=0,branches=0;\n};\nstruct State final {\n"),
    (b"    File* diagZone[64]{};\n", b"    File* diagZone[64]{};\n    std::size_t diagCommonBegin=0;\n"),
    (b"Status localize(char* output, std::size_t capacity, const char* logical) {\n",
     b"std::uint32_t flowBe32(const std::uint8_t* p){return (std::uint32_t(p[0])<<24)|(std::uint32_t(p[1])<<16)|(std::uint32_t(p[2])<<8)|p[3];}\n"
     b"std::uint16_t flowBe16(const std::uint8_t* p){return std::uint16_t((p[0]<<8)|p[1]);}\n"
     b"// LMS_InitFlowchart : un fichier sans flux valide reste a flw nul.\n"
     b"void bindFlow(File& file){\n"
     b"    if(!file.text.flowBytes||!file.flow.nodeCount()) return;\n"
     b"    const auto* bytes=static_cast<const std::uint8_t*>(file.text.flowBytes);\n"
     b"    std::size_t at=0x20;\n"
     b"    for(std::uint32_t i=0,n=flowBe16(bytes+0x0e);i<n;++i){\n"
     b"        const std::size_t size=flowBe32(bytes+at+4);\n"
     b"        if(!std::memcmp(bytes+at,\"FLW2\",4)){file.flw=bytes+at+0x10;file.nodes=flowBe16(file.flw);file.branches=flowBe16(file.flw+2);return;}\n"
     b"        at=(at+0x10+size+15)&~std::size_t(15);\n"
     b"    }\n"
     b"}\n"
     b"Status localize(char* output, std::size_t capacity, const char* logical) {\n"),
    (b"        staged->diagFiles=new File[count+commonCount];\n",
     b"        staged->diagFiles=new File[count+commonCount+holder.count];\n"
     b"        staged->diagZone[0]=&staged->root;\n"
     b"        bindFlow(staged->root);\n"),
    (b"            staged->diagZone[i]=&file;\n", b"            bindFlow(file);\n            staged->diagZone[i]=&file;\n"),
    (b"        JKRArcFinder* finder=common->getFirstFile(\"/\");\n        while(finder&&finder->mHasMoreFiles) {\n",
     b"        staged->diagCommonBegin=staged->diagCount;\n"
     b"        JKRArcFinder* finder=common->getFirstFile(\"/\");\n        while(finder&&finder->mHasMoreFiles) {\n"),
    (b"                if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);\n            }\n",
     b"                if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);\n                bindFlow(file);\n            }\n"),
    (b"        delete finder;\n    }\n    staged->live=true;\n",
     b"        delete finder;\n"
     b"        // Messages de jeu : meme archive deja montee, relus comme fichiers de recherche.\n"
     b"        for(std::size_t i=0;i<holder.count;++i) {\n"
     b"            const auto bytes=holder.game[i].message.original();\n"
     b"            File& file=staged->diagFiles[staged->diagCount++];\n"
     b"            auto loaded=file.text.message.init(bytes.data,bytes.size,{heap,allocate,release});\n"
     b"            if(loaded!=galaxy2::lms::Status::Ok) ::fail(galaxy2::lms::Message::statusName(loaded),holder.game[i].fileName);\n"
     b"            file.text.flowBytes=holder.game[i].flowBytes;file.text.flowSize=holder.game[i].flowSize;\n"
     b"            if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);\n"
     b"            bindFlow(file);\n"
     b"        }\n"
     b"    }\n    staged->live=true;\n"),
    (b"Status readDirect(const MessageHolder& owner,const Binding& binding,const char* label,\n",
     b"namespace {\n"
     b"bool holds(const File& file,const char* label){\n"
     b"    std::int32_t index=-1;\n"
     b"    if(file.text.message.findIndex(label,index)==galaxy2::lms::Status::Ok) return true;\n"
     b"    return file.flow.find(label,index)==Status::Ok&&index!=-1;\n"
     b"}\n"
     b"void fillInfo(const File& file,std::int32_t index,TalkMessageInfo& out,bool& done){\n"
     b"    galaxy2::lms::TextView text; galaxy2::lms::ByteView attr;\n"
     b"    done=false;\n"
     b"    if(file.text.message.text(index,text)!=galaxy2::lms::Status::Ok||file.text.message.attribute(index,attr)!=galaxy2::lms::Status::Ok||attr.size<8) return;\n"
     b"    out._0=reinterpret_cast<u8*>(const_cast<uint16_t*>(text.units));\n"
     b"    out._6=static_cast<s8>(attr.data[0]); out.mCameraType=attr.data[1];\n"
     b"    out.mTalkType=attr.data[2]; out.mBalloonType=attr.data[3];\n"
     b"    out.mCameraSetID=static_cast<u16>((attr.data[4]<<8)|attr.data[5]);\n"
     b"    out._A=static_cast<s8>(attr.data[6]); out._B=static_cast<s8>(attr.data[7]);\n"
     b"    done=true;\n"
     b"}\n"
     b"}\n"
     b"// 0x8037BAD0 + 0x8037BB80. zoneBound : passage par createFlowNode, qui ne retombe sur la recherche\n"
     b"// que si la zone n'a pas de fichier. Introuvable partout : MissingMessage.\n"
     b"Status selectFlow(MessageHolder& owner,std::int32_t zone,const char* label,bool zoneBound,Binding& binding){\n"
     b"    SceneToken token;\n"
     b"    const auto active=sceneToken(owner,token);\n"
     b"    if(active!=Status::Ok) return active;\n"
     b"    if(!label) return Status::InvalidArgument;\n"
     b"    auto* scene=owner.mNativeLms->scene;\n"
     b"    const File* file=zone>=0&&zone<64?scene->diagZone[zone]:nullptr;\n"
     b"    if(!(zoneBound&&file)&&!(file&&holds(*file,label))) {\n"
     b"        file=nullptr;\n"
     b"        for(std::size_t i=scene->diagCommonBegin;i<scene->diagCount&&!file;++i)\n"
     b"            if(holds(scene->diagFiles[i],label)) file=&scene->diagFiles[i];\n"
     b"    }\n"
     b"    if(!file||!holds(*file,label)) return Status::MissingMessage;\n"
     b"    binding={file,token.epoch};\n"
     b"    return Status::Ok;\n"
     b"}\n"
     b"const void* flowEntry(const Binding& binding,const char* label){\n"
     b"    std::int32_t entry=-1;\n"
     b"    if(binding.file->flow.find(label,entry)!=Status::Ok||entry==-1) return nullptr;\n"
     b"    return flowNode(binding,static_cast<std::uint16_t>(entry));\n"
     b"}\n"
     b"const void* flowNode(const Binding& binding,std::uint16_t index){\n"
     b"    if(index==0xffff) return nullptr;\n"
     b"    if(index>=binding.file->nodes) ::fail(\"flow node out of bounds\",binding.file->text.fileName);\n"
     b"    return binding.file->flw+8+std::size_t(index)*12;\n"
     b"}\n"
     b"const void* flowBranch(const Binding& binding,const void* node,bool yes){\n"
     b"    const auto* bytes=static_cast<const std::uint8_t*>(node);\n"
     b"    const File& file=*binding.file;\n"
     b"    const std::size_t slot=std::size_t(flowBe16(bytes+10))+(yes?0:1);\n"
     b"    if(flowBe16(bytes)!=2||slot>=file.branches) ::fail(\"flow branch out of bounds\",file.text.fileName);\n"
     b"    return flowNode(binding,flowBe16(file.flw+8+std::size_t(file.nodes)*12+slot*2));\n"
     b"}\n"
     b"bool flowMessage(const Binding& binding,std::uint16_t index,TalkMessageInfo& out){\n"
     b"    bool done; fillInfo(*binding.file,index,out,done); return done;\n"
     b"}\n"
     b"bool flowMessage(const Binding& binding,const char* label,TalkMessageInfo& out){\n"
     b"    std::int32_t index=-1;\n"
     b"    if(binding.file->text.message.findIndex(label,index)!=galaxy2::lms::Status::Ok) return false;\n"
     b"    bool done; fillInfo(*binding.file,index,out,done); return done;\n"
     b"}\n"
     b"Status readDirect(const MessageHolder& owner,const Binding& binding,const char* label,\n"),
]
PATCHES["NativeLmsHolder"]["prefix"] = _API

# Le raccourci "premier message" disparait : TalkNodeCtrl ne passe plus par directView.
PATCHES.pop("SceneFlow")

_S = b'std::getenv("PETARI_DIAG_PLACEMENT")'
PATCHES["TalkNodeCtrl"]["prefix"] = PATCHES["TalkNodeCtrl"]["prefix"] + _API
PATCHES["TalkNodeCtrl"]["edits"] = [
    # Le curseur est maintenant reel.
    (b'    if(control._38 || control.mCurrentNode || control.mFlowNode)\n        OSPanic(__FILE__,__LINE__,"unqualified scene-message flow cursor");\n', b''),
    (b'namespace {\nMessageHolder& sceneMessageHolder() {\n',
     b'namespace {\n'
     b'using NativeSceneMessages::flowHalf;\n'
     b'u16 nodeKind(const TalkNodeCtrl& control,const TalkNode* node) {\n'
     b'    return control.mNativeSceneBinding.file ? flowHalf(node,0) : (*node).mNodeType;\n'
     b'}\n'
     b'MessageHolder& sceneMessageHolder() {\n'),
    # 0x8037BB80, partie commune aux deux entrees.
    (b'void TalkMessageHistory::entry(u16 msgID) {\n',
     b'namespace {\n'
     b'void walkFlow(TalkNodeCtrl& control,TalkMessageCtrl* pMsgCtrl,const JMapInfoIter& rIter,ActorCameraInfo* pCamera,RecursiveHelper* pHelper,s32* pSwitchA,s32* pSwitchB);\n'
     b'void createFlow(TalkNodeCtrl& control,TalkMessageCtrl* pMsgCtrl,const JMapInfoIter& rIter,const char* pName,ActorCameraInfo** pCameraInf,bool zoneBound) {\n'
     b'    if(!pMsgCtrl || !pMsgCtrl->mHostActor || !pCameraInf)\n'
     b'        OSPanic(__FILE__,__LINE__,"scene-message requires actual host");\n'
     b'    NativeSceneMessages::Binding binding;\n'
     b'    const auto status=NativeSceneMessages::selectFlow(sceneMessageHolder(),pMsgCtrl->mZoneID,pName,zoneBound,binding);\n'
     b'    fprintf(stderr,"[diag-msg] zone=%d label=%s status=%s\\n",pMsgCtrl->mZoneID,pName?pName:"(null)",NativeSceneMessages::statusName(status));\n'
     b'    if(status!=NativeSceneMessages::Status::Ok)\n'
     b'        OSPanic(__FILE__,__LINE__,"message manquant : label=%s zone=%d: %s",pName?pName:"(null)",pMsgCtrl->mZoneID,NativeSceneMessages::statusName(status));\n'
     b'    char* owned=new char[strlen(pName)+1];\n'
     b'    MR::copyString(owned,pName,strlen(pName)+1);\n'
     b'    control.mNativeSceneBinding=binding;\n'
     b'    control._0=owned;\n'
     b'    auto* entry=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowEntry(binding,pName)));\n'
     b'    control._38=control.mCurrentNode=control.mFlowNode=entry;\n'
     b'    if(entry) control.updateMessage();\n'
     b'    else NativeSceneMessages::flowMessage(binding,pName,control.mMessageInfo);\n'
     b'    *pCameraInf=MR::isValidInfo(rIter) ? new ActorCameraInfo(rIter) : new ActorCameraInfo(0,pMsgCtrl->mZoneID);\n'
     b'    RecursiveHelper helper;\n'
     b'    helper.mIndex=0;\n'
     b'    s32 switchA=-1,switchB=-1;\n'
     b'    walkFlow(control,pMsgCtrl,rIter,*pCameraInf,&helper,&switchA,&switchB);\n'
     b'    // 0x8037B9C0 : 0 lecture, 1 ecriture.\n'
     b'    if(switchA==0) MR::useStageSwitchReadA(pMsgCtrl->mHostActor,rIter);\n'
     b'    else if(switchA==1) MR::useStageSwitchWriteA(pMsgCtrl->mHostActor,rIter);\n'
     b'    if(switchB==0) MR::useStageSwitchReadB(pMsgCtrl->mHostActor,rIter);\n'
     b'    else if(switchB==1) MR::useStageSwitchWriteB(pMsgCtrl->mHostActor,rIter);\n'
     b'    control.resetFlowNode();\n'
     b'    fprintf(stderr,"[msg-create] label=%s entry=%d type=%u talk=%u balloon=%u camera=%u\\n",pName,entry!=nullptr,control.mCurrentNode?flowHalf(control.mCurrentNode,0):0u,control.mMessageInfo.mTalkType,control.mMessageInfo.mBalloonType,control.mMessageInfo.mCameraType);\n'
     b'}\n'
     b'}\n\n'
     b'void TalkMessageHistory::entry(u16 msgID) {\n'),
    (b'    requireDirectBinding(*this);\n    if(NativeOriginalStageComposition::requested()) {\n        auto& holder=sceneMessageHolder();\n',
     b'    requireDirectBinding(*this);\n'
     b'    if(NativeOriginalStageComposition::requested()&&' + _S + b') {\n'
     b'        createFlow(*this,pMsgCtrl,rIter,pName,pCameraInf,false);\n'
     b'        return;\n'
     b'    }\n'
     b'    if(NativeOriginalStageComposition::requested()) {\n        auto& holder=sceneMessageHolder();\n'),
    # 0x8037BD80
    (b'void TalkNodeCtrl::forwardFlowNode() {\n    requireDirectBinding(*this);\n',
     b'void TalkNodeCtrl::forwardFlowNode() {\n    requireDirectBinding(*this);\n'
     b'    if(mNativeSceneBinding.file) {\n'
     b'        if(!mCurrentNode) return;\n'
     b'        const u16 type=flowHalf(mCurrentNode,0);\n'
     b'        if(type==1) mCurrentNode=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowNode(mNativeSceneBinding,flowHalf(mCurrentNode,8))));\n'
     b'        else if(type==3) mCurrentNode=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowNode(mNativeSceneBinding,flowHalf(mCurrentNode,6))));\n'
     b'        updateMessage();\n'
     b'        return;\n'
     b'    }\n'),
    # 0x8037C150 : l'entree a aussi une suite.
    (b'TalkNode* TalkNodeCtrl::getNextNode() const {\n    requireDirectBinding(*this);\n',
     b'TalkNode* TalkNodeCtrl::getNextNode() const {\n    requireDirectBinding(*this);\n'
     b'    if(mNativeSceneBinding.file) {\n'
     b'        if(!mCurrentNode) return nullptr;\n'
     b'        const u16 type=flowHalf(mCurrentNode,0);\n'
     b'        const int at=type==1?8:type==3?6:type==4?4:-1;\n'
     b'        if(at<0) return nullptr;\n'
     b'        return static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowNode(mNativeSceneBinding,flowHalf(mCurrentNode,at))));\n'
     b'    }\n'),
    # 0x8037C2B0 : isAutoEventTalk (type 2 seul), pas isEventTalk.
    (b'void TalkNodeCtrl::updateMessage() {\n    requireDirectBinding(*this);\n',
     b'void TalkNodeCtrl::updateMessage() {\n    requireDirectBinding(*this);\n'
     b'    if(mNativeSceneBinding.file) {\n'
     b'        if(mCurrentNode&&flowHalf(mCurrentNode,0)==4) {\n'
     b'            mCurrentNode=getNextNode();\n'
     b'            updateMessage();\n'
     b'            return;\n'
     b'        }\n'
     b'        if(!mCurrentNode) NativeSceneMessages::flowMessage(mNativeSceneBinding,_0,mMessageInfo);\n'
     b'        else if(flowHalf(mCurrentNode,0)==1) {\n'
     b'            const u16 index=flowHalf(mCurrentNode,6);\n'
     b'            NativeSceneMessages::flowMessage(mNativeSceneBinding,index,mMessageInfo);\n'
     b'            mCurrentNodeIdx=index;\n'
     b'            fprintf(stderr,"[msg-node] label=%s index=%u talk=%u balloon=%u camera=%u\\n",_0,index,mMessageInfo.mTalkType,mMessageInfo.mBalloonType,mMessageInfo.mCameraType);\n'
     b'            const TalkNode* branch=getNextNodeBranch();\n'
     b'            mNodeData=branch?static_cast<s16>(flowHalf(branch,6)):s16(-1);\n'
     b'        } else mMessageInfo._0=nullptr;\n'
     b'        if(mMessageInfo.mTalkType==2&&(mHistory.search(static_cast<u16>(mCurrentNodeIdx))||(mMessageInfo._B!=-1&&MR::isOnMessageAlreadyRead(mMessageInfo._B))))\n'
     b'            mMessageInfo.mTalkType=0;\n'
     b'        return;\n'
     b'    }\n'),
    # 0x8037C3D0
    (b'void TalkNodeCtrl::readMessage() {\n    requireDirectBinding(*this);\n    if (mMessageInfo.isEventTalk()) {\n',
     b'void TalkNodeCtrl::readMessage() {\n    requireDirectBinding(*this);\n    if (mNativeSceneBinding.file ? mMessageInfo.mTalkType==2 : mMessageInfo.isEventTalk()) {\n'),
    # G2 n'a plus de sous-message.
    (b'        // Actual source text2 begins with T. Any other submessage domain remains closed.\n'
     b'        if(!mMessageInfo._0 || *reinterpret_cast<const u16*>(mMessageInfo._0)!=0x54)\n'
     b'            OSPanic(__FILE__,__LINE__,"unqualified scene submessage");\n', b''),
    # 0x8037C450
    (b'    if(mNativeSceneBinding.file)\n        OSPanic(__FILE__,__LINE__,"scene-message branch: %s",\n'
     b'            NativeSceneMessages::statusName(NativeSceneMessages::Status::UnsupportedFlow));\n',
     b'    if(mNativeSceneBinding.file) {\n'
     b'        mCurrentNode=static_cast<TalkNode*>(const_cast<void*>(NativeSceneMessages::flowBranch(mNativeSceneBinding,mCurrentNode,storeCurrent)));\n'
     b'        updateMessage();\n'
     b'        return;\n'
     b'    }\n'),
    # 0x8037BAD0 : -2 est le seul cas sans message.
    (b'        if(!pName || !MR::isValidInfo(rIter))\n            OSPanic(__FILE__,__LINE__,"scene-message needs real formatter input");\n'
     b'        char label[0x100];\n'
     b'        const int n=snprintf(label,sizeof(label),"%s%03d",pName,MR::getMessageID(rIter));\n',
     b'        if(!pName)\n            OSPanic(__FILE__,__LINE__,"scene-message needs real formatter input");\n'
     b'        const s32 messageId=MR::isValidInfo(rIter)?MR::getMessageID(rIter):-1;\n'
     b'        if(messageId==-2) return;\n'
     b'        char label[0x100];\n'
     b'        const int n=snprintf(label,sizeof(label),"%s%03d",pName,messageId);\n'),
    (b'        createFlowNodeDirect(pMsgCtrl,rIter,label,pCameraInf);\n        return;\n',
     b'        if(' + _S + b') { createFlow(*this,pMsgCtrl,rIter,label,pCameraInf,true); return; }\n'
     b'        createFlowNodeDirect(pMsgCtrl,rIter,label,pCameraInf);\n        return;\n'),
    # 0x8037BEE0
    (b'void TalkNodeCtrl::initNodeRecursive(TalkMessageCtrl* pMsgCtrl, const JMapInfoIter& rIter, ActorCameraInfo* pCameraInf, RecursiveHelper* pHelper) {\n',
     b'namespace {\n'
     b'void walkFlow(TalkNodeCtrl& control,TalkMessageCtrl* pMsgCtrl,const JMapInfoIter& rIter,ActorCameraInfo* pCamera,RecursiveHelper* pHelper,s32* pSwitchA,s32* pSwitchB) {\n'
     b'    if(pHelper->hasNode(control.mCurrentNode)) return;\n'
     b'    if(pHelper->mIndex>=64) OSPanic(__FILE__,__LINE__,"flow walk exceeds source stack");\n'
     b'    pHelper->mStack[pHelper->mIndex++]=control.mCurrentNode;\n'
     b'    if(control.mMessageInfo.isCameraEvent()) {\n'
     b'        pCamera->mCameraSetID=control.mMessageInfo.mCameraSetID;\n'
     b'        MR::initMultiActorCamera(pMsgCtrl->mHostActor,rIter,&pCamera,"\\211\\357\\230\\142");\n'
     b'    }\n'
     b'    if(control.getNextNodeBranch()==nullptr&&control.getCurrentNodeBranch()==nullptr) {\n'
     b'        if(control.getNextNodeEvent()==nullptr&&!control.isNextNodeMessage()) return;\n'
     b'        control.forwardFlowNode();\n'
     b'        if(const TalkNode* event=control.getCurrentNodeEvent()) {\n'
     b'            const u16 type=flowHalf(event,4);\n'
     b'            if(type==5||type==8) *pSwitchA=1;\n'
     b'            else if(type==6||type==9) *pSwitchB=1;\n'
     b'        }\n'
     b'        walkFlow(control,pMsgCtrl,rIter,pCamera,pHelper,pSwitchA,pSwitchB);\n'
     b'        return;\n'
     b'    }\n'
     b'    if(control.getNextNodeBranch()!=nullptr) control.forwardFlowNode();\n'
     b'    TalkNode* branch=control.getCurrentNodeBranch();\n'
     b'    if(branch) {\n'
     b'        const u16 condition=flowHalf(branch,6);\n'
     b'        if(condition==3&&*pSwitchA<0) *pSwitchA=0;\n'
     b'        else if(condition==4&&*pSwitchB<0) *pSwitchB=0;\n'
     b'    }\n'
     b'    control.forwardCurrentBranchNode(true);\n'
     b'    walkFlow(control,pMsgCtrl,rIter,pCamera,pHelper,pSwitchA,pSwitchB);\n'
     b'    control.mCurrentNode=branch;\n'
     b'    control.forwardCurrentBranchNode(false);\n'
     b'    walkFlow(control,pMsgCtrl,rIter,pCamera,pHelper,pSwitchA,pSwitchB);\n'
     b'}\n'
     b'}\n\n'
     b'void TalkNodeCtrl::initNodeRecursive(TalkMessageCtrl* pMsgCtrl, const JMapInfoIter& rIter, ActorCameraInfo* pCameraInf, RecursiveHelper* pHelper) {\n'),
]
PATCHES["TalkNodeCtrl"]["all"] = [
    (b"cur->mNodeType", b"nodeKind(*this,cur)"),
    (b"next->mNodeType", b"nodeKind(*this,next)"),
    (b"mCurrentNode->mNodeType", b"nodeKind(*this,mCurrentNode)"),
    (b"node->mNodeType", b"nodeKind(*this,node)"),
]
# hasNode est declare inline : sa definition doit preceder walkFlow.
PATCHES["TalkNodeCtrl"]["edits"].insert(0, (
    b'void TalkNodeCtrl::createFlowNode(TalkMessageCtrl* pMsgCtrl, const JMapInfoIter& rIter, const char* pName, ActorCameraInfo** pCameraInf) {\n',
    b'bool RecursiveHelper::hasNode(const TalkNode* pNode) const {\n'
    b'    for (int i = 0; i < mIndex; i++) {\n'
    b'        if (mStack[i] == pNode) {\n'
    b'            return true;\n'
    b'        }\n'
    b'    }\n'
    b'\n'
    b'    return false;\n'
    b'}\n\n'
    b'void TalkNodeCtrl::createFlowNode(TalkMessageCtrl* pMsgCtrl, const JMapInfoIter& rIter, const char* pName, ActorCameraInfo** pCameraInf) {\n'))
PATCHES["TalkNodeCtrl"]["edits"].insert(1, (
    b'bool RecursiveHelper::hasNode(const TalkNode* pNode) const {\n'
    b'    for (int i = 0; i < mIndex; i++) {\n'
    b'        if (mStack[i] == pNode) {\n'
    b'            return true;\n'
    b'        }\n'
    b'    }\n'
    b'\n'
    b'    return false;\n'
    b'}\n\n'
    b'void TalkNodeCtrl::initNodeRecursive(', b'void TalkNodeCtrl::initNodeRecursive('))

_BRANCH_IDS = (b"PichanRace", b"TicoShopExchange", b"TicoShopWhich", b"Dreamer", b"SuperDreamer", b"MuimuiPlay",
               b"ScoreAttackPlay", b"ScoreAttackContinue", b"GliBirdRide", b"TicoFatCoinGive", b"FireWoodBoxPlay",
               b"GliBirdTutorial", b"LuigiTalkNpc", b"KinopioBank", b"LuckeyRoom", b"MeisterTrade",
               b"TamakoroTutorial", b"MeisterConfirm")

PATCHES["TalkMessageCtrl"] = {
    "source": _MSG / "src/TalkMessageCtrl.sjis.cpp",
    "object": "TalkMessageCtrl.o",
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n" + _API,
    "edits": [
        (b'#include "Game/Util/MathUtil.hpp"\n', b'#include "Game/Util/JMapUtil.hpp"\n#include "Game/Util/MathUtil.hpp"\n'),
        (b'namespace {\nvoid requireSceneCtrl(const TalkMessageCtrl* ctrl) {\n',
         b'namespace {\n'
         b'using NativeSceneMessages::flowHalf;\n'
         b'using NativeSceneMessages::flowWord;\n'
         b'bool bound(const TalkMessageCtrl* ctrl) { return ctrl->mNodeCtrl->mNativeSceneBinding.file!=nullptr; }\n'
         b'// Conditions de 0x8037AFB0.\n'
         b'bool branchCondition(TalkMessageCtrl* ctrl,const TalkNode* branch) {\n'
         b'    const u16 argument=flowHalf(branch,8);\n'
         b'    switch(flowHalf(branch,6)) {\n'
         b'    case 1: return ctrl->mBranchFunc ? ctrl->mBranchFunc->operator()(argument) : true;\n'
         b'    case 2: return MR::isNearPlayerAnyTime(ctrl->mHostActor,ctrl->mTalkDistance);\n'
         b'    case 3: return MR::isOnSwitchA(ctrl->mHostActor);\n'
         b'    case 4: return MR::isOnSwitchB(ctrl->mHostActor);\n'
         b'    case 5: return MR::isPlayerElementModeNormal();\n'
         b'    case 6: return MR::isPlayerElementModeBee();\n'
         b'    case 7: return MR::isPlayerElementModeTeresa();\n'
         b'    case 8: return MR::isStageStatePowerStarAppeared();\n'
         b'    case 9: return MR::isPlayerLuigi();\n'
         b'    case 10: return MR::isTimeKeepDemoActive();\n'
         b'    case 11: return MR::isOnMessageAlreadyRead(static_cast<s8>(argument));\n'
         b'    case 13: return ctrl->_3C!=0;\n'
         b'    // 12 : fin a 120 etoiles, 14/15/16 : Yoshi, nuage, rocher. Aucune n\'est utilisee par les\n'
         b'    // flux de ce niveau et le moteur G1 n\'a pas ces etats.\n'
         b'    case 12: return true;\n'
         b'    default: return false;\n'
         b'    }\n'
         b'}\n'
         b'void requireSceneCtrl(const TalkMessageCtrl* ctrl) {\n'),
        (b'    mNodeCtrl->createFlowNodeDirect(this, rIter, pName, &mCameraInfo);\n    _3C = 1;\n',
         b'    mNodeCtrl->createFlowNodeDirect(this, rIter, pName, &mCameraInfo);\n'
         b'    if (bound(this) && MR::isValidInfo(rIter) && mNodeCtrl->mCurrentNode != nullptr) {\n'
         b'        mAlreadyDoneFlags = MR::setupAlreadyDoneFlag((const char*)mNodeCtrl->_0, rIter, &_3C);\n'
         b'    } else {\n'
         b'        _3C = 1;\n'
         b'    }\n'),
        # 0x8037B240
        (b'    TalkNode* nodeEvent = nodeCtrl->getCurrentNodeEvent();\n    if (nodeEvent == nullptr) {\n        return true;\n    }\n\n    u8 groupID = nodeEvent->mGroupID;\n',
         b'    TalkNode* nodeEvent = nodeCtrl->getCurrentNodeEvent();\n    if (nodeEvent == nullptr) {\n        return true;\n    }\n\n'
         b'    if (bound(this)) {\n'
         b'        const u32 argument = flowWord(nodeEvent, 8);\n'
         b'        const u16 type = flowHalf(nodeEvent, 4);\n'
         b'        fprintf(stderr, "[msg-event] label=%s type=%u arg=%u\\n", nodeCtrl->_0, type, argument);\n'
         b'        switch (type) {\n'
         b'        case 0:\n'
         b'        case 1:\n'
         b'            if (mEventFunc == nullptr) return true;\n'
         b'            if (!mEventFunc->operator()(argument)) return false;\n'
         b'            break;\n'
         b'        case 3:\n'
         b'            rootNodePst();\n'
         b'            return true;\n'
         b'        case 4:\n'
         b'            if (mAnimeFunc == nullptr) return true;\n'
         b'            if (!mAnimeFunc->operator()(argument)) return false;\n'
         b'            break;\n'
         b'        case 5: MR::onSwitchA(mHostActor); break;\n'
         b'        case 6: MR::onSwitchB(mHostActor); break;\n'
         b'        case 7:\n'
         b'            if (mKillFunc == nullptr) OSPanic(__FILE__, __LINE__, "flux : evenement 7 sans killFunc [%s]", nodeCtrl->_0);\n'
         b'            if (!mKillFunc->operator()(argument)) return false;\n'
         b'            break;\n'
         b'        case 8: MR::offSwitchA(mHostActor); break;\n'
         b'        case 9: MR::offSwitchB(mHostActor); break;\n'
         b'        // 10 et 11 : bec de la bulle (0x800614E0, 0x80061500), absent de la bulle G1 et inutilise ici.\n'
         b'        }\n'
         b'        const bool exists = nodeCtrl->isExistNextNode();\n'
         b'        rootNodePst();\n'
         b'        return !exists || nodeCtrl->getCurrentNodeEvent() == nullptr;\n'
         b'    }\n\n'
         b'    u8 groupID = nodeEvent->mGroupID;\n'),
        # 0x8037AFB0 : la condition 0 attend le choix oui/non.
        (b'        bool cond = false;\n\n        switch (branch->mIndex) {\n',
         b'        if (bound(this)) {\n'
         b'            if (flowHalf(branch, 6) == 0) return;\n'
         b'            const bool taken = branchCondition(this, branch);\n'
         b'            fprintf(stderr, "[msg-branch] label=%s cond=%u yes=%d\\n", control->_0, flowHalf(branch, 6), taken);\n'
         b'            control->forwardCurrentBranchNode(taken);\n'
         b'            continue;\n'
         b'        }\n\n'
         b'        bool cond = false;\n\n        switch (branch->mIndex) {\n'),
        # 0x8037B1E0
        (b'    TalkNode* nodeEvent = mNodeCtrl->getCurrentNodeEvent();\n\n    if (nodeEvent == nullptr) {\n        return false;\n    }\n\n    return isNodeEventContinue(',
         b'    TalkNode* nodeEvent = mNodeCtrl->getCurrentNodeEvent();\n\n    if (nodeEvent == nullptr) {\n        return false;\n    }\n\n'
         b'    if (bound(this)) {\n'
         b'        const u16 type = flowHalf(nodeEvent, 4);\n'
         b'        return type < 5 && ((1 << type) & 0x15) != 0;\n'
         b'    }\n\n'
         b'    return isNodeEventContinue('),
        # 0x8037B5A0
        (b'bool TalkMessageCtrl::isSelectYesNo() const {\n    requireSceneCtrl(this);\n    TalkNode* node = mNodeCtrl->getNextNodeBranch();\n',
         b'bool TalkMessageCtrl::isSelectYesNo() const {\n    requireSceneCtrl(this);\n    TalkNode* node = mNodeCtrl->getNextNodeBranch();\n'
         b'    if (bound(this)) {\n'
         b'        if (node == nullptr || flowHalf(node, 6) != 0) return false;\n'
         b'        const u16 argument = flowHalf(node, 8);\n'
         b'        return argument != 2 && argument != 0xb && argument != 0xf && argument != 0x11;\n'
         b'    }\n'),
        # 0x8037A900
        (b'    if (ctrl->getCurrentNodeMessage() != nullptr) {\n        return ctrl->getCurrentNodeMessage()->mIndex;\n',
         b'    if (ctrl->getCurrentNodeMessage() != nullptr) {\n'
         b'        if (bound(this)) return flowHalf(ctrl->getCurrentNodeMessage(), 6);\n'
         b'        return ctrl->getCurrentNodeMessage()->mIndex;\n'),
        # 0x8037B630
        (b'const char* TalkMessageCtrl::getBranchID() const {\n    requireSceneCtrl(this);\n    TalkNode* node = mNodeCtrl->getNextNodeBranch();\n',
         b'const char* TalkMessageCtrl::getBranchID() const {\n    requireSceneCtrl(this);\n    TalkNode* node = mNodeCtrl->getNextNodeBranch();\n'
         b'    if (bound(this)) {\n'
         b'        static const char* const names[] = {' + b",".join(b'"' + n + b'"' for n in _BRANCH_IDS) + b'};\n'
         b'        if (node == nullptr || flowHalf(node, 6) != 0) return nullptr;\n'
         b'        const u16 argument = flowHalf(node, 8);\n'
         b'        return argument < sizeof(names) / sizeof(*names) ? names[argument] : nullptr;\n'
         b'    }\n'),
        # 0x8037AB70 : la portee double pendant EnableStart, pas pour un type de message.
        (b'        if (mNodeCtrl->mMessageInfo.isComposeTalk()) {\n', b'        if (_18 == 2) {\n'),
    ],
}

# 0x8037B8A0-0x8037B9A0 : les valeurs G2 ne sont pas celles de G1 (bulle 3 = panneau).
PATCHES["TalkMessageInfo"] = {
    "source": _LEGACY / "TalkMessageInfo.cpp",
    "object": "TalkMessageInfo.cpp.o",
    "edits": [
        (b"    return mTalkType == 2;\n", b"    return mTalkType == 2 || mTalkType == 3;\n"),
        (b"    return mTalkType == 3;\n", b"    return false;\n"),
        (b"    return mTalkType == 4;\n", b"    return false;\n"),
        (b"    return mTalkType == 5;\n", b"    return false;\n"),
        (b"    return mBalloonType == 3;\n", b"    return false;\n"),
        (b"    return mBalloonType == 4;\n", b"    return mBalloonType == 3;\n"),
        (b"    return mBalloonType == 5;\n", b"    return false;\n"),
        (b"    return mBalloonType == 6;\n", b"    return mBalloonType == 4;\n"),
    ],
}

_NRV = b"GET_NERVE(TalkDirector, TalkDirectorNrv"
PATCHES["TalkDirector"]["prefix"] = b"#include <cstdlib>\n" + _API
PATCHES["TalkDirector"]["edits"] += [
    # Etat Clos (0x80379E90) : la bulle finit de se fermer avant le noeud suivant. Le header G1 n'a
    # pas exeClos, d'ou le nerf ecrit a la main.
    (b"    NEW_NERVE(TalkDirectorNrvSlct, TalkDirector, Slct);\n",
     b"    class TalkDirectorNrvClos : public Nerve {\n"
     b"    public:\n"
     b"        virtual void execute(Spine* pSpine) const { exeClos(reinterpret_cast<TalkDirector*>(pSpine->mExecutor)); }\n"
     b"        static void exeClos(TalkDirector*);\n"
     b"        static TalkDirectorNrvClos sInstance;\n"
     b"    };\n"
     b"    TalkDirectorNrvClos TalkDirectorNrvClos::sInstance;\n"
     b"    NEW_NERVE(TalkDirectorNrvSlct, TalkDirector, Slct);\n"),
    (b"bool TalkDirector::request(TalkMessageCtrl* pCtrl, bool force) {\n    _4D = false;\n    bool var31 = false;\n    _4C = false;\n    if (isInvalidTalk()) {\n        return false;\n    }\n",
     b"bool TalkDirector::request(TalkMessageCtrl* pCtrl, bool force) {\n    _4D = false;\n    bool var31 = false;\n    _4C = false;\n    if (isInvalidTalk()) {\n        return false;\n    }\n\n"
     b"    // MessageId -2 : 0x8037A770 echoue, +0x4F reste a 0.\n"
     b"    if (" + DIAG + b" && !pCtrl->mNodeCtrl->mNativeSceneBinding.file) {\n        return false;\n    }\n"),
    (b"        } else if (!isNerve(" + _NRV + b"Talk)) && !isNerve(" + _NRV + b"Next))) {\n",
     b"        } else if (!isNerve(" + _NRV + b"Talk)) && !isNerve(" + _NRV + b"Clos)) && !isNerve(" + _NRV + b"Next))) {\n"),
    (b"    if (isNerve(" + _NRV + b"Talk)) && !TalkFunction::isShortTalk(mTalkState->_04)) {\n        if (mTalkState->_04 == pCtrl) {\n",
     b"    if ((isNerve(" + _NRV + b"Talk)) || isNerve(" + _NRV + b"Clos))) && !TalkFunction::isShortTalk(mTalkState->_04)) {\n        if (mTalkState->_04 == pCtrl) {\n"),
    (b"    if (isNerve(" + _NRV + b"Talk))) {\n        return true;\n    }\n\n    if (!isNerve(" + _NRV + b"Prep))) {\n",
     b"    if (isNerve(" + _NRV + b"Talk)) || isNerve(" + _NRV + b"Clos))) {\n        return true;\n    }\n\n    if (!isNerve(" + _NRV + b"Prep))) {\n"),
    (b"        if (isNerve(" + _NRV + b"Talk))) {\n            return true;\n        }\n    } else {\n        return false;\n    }\n",
     b"        if (isNerve(" + _NRV + b"Talk)) || isNerve(" + _NRV + b"Clos))) {\n            return true;\n        }\n    } else {\n        return false;\n    }\n"),
    # 0x80379DB0
    (b"    if (TalkFunction::isSelectTalk(control)) {\n        setNerve(" + _NRV + b"Slct));\n        return;\n    }\n\n"
     b"    mTalkState->clos();\n    _50 = false;\n\n"
     b"    if (control->mIsOnRootNodeAuto && !mTalkState->isSelfInterrupt(_44)) {\n        control->rootNodePst();\n    }\n\n"
     b"    setNerve(" + _NRV + b"Next));\n    exeNext();\n}\n",
     b"    if (!cond && TalkFunction::isSelectTalk(control)) {\n        setNerve(" + _NRV + b"Slct));\n        return;\n    }\n\n"
     b"    setNerve(" + _NRV + b"Clos));\n}\n\n"
     b"void NrvTalkDirector::TalkDirectorNrvClos::exeClos(TalkDirector* pDirector) {\n"
     b"    TalkState* state = pDirector->mTalkState;\n"
     b"    if (MR::isFirstStep(pDirector)) {\n"
     b"        state->clos();\n"
     b"    }\n"
     b"    if (MR::isDead(state->mBalloon)) {\n"
     b"        std::fprintf(stderr,\"[msg-clos] label=%s index=%d pages=%u\\n\",(const char*)state->_04->mNodeCtrl->_0,state->_04->mNodeCtrl->mCurrentNodeIdx,state->getPageCount());\n"
     b"        pDirector->_50 = false;\n"
     b"        TalkMessageCtrl* control = state->_04;\n"
     b"        if (control->mIsOnRootNodeAuto && !state->isSelfInterrupt(pDirector->_44)) {\n"
     b"            control->rootNodePst();\n"
     b"        }\n"
     b"        pDirector->setNerve(" + _NRV + b"Next));\n"
     b"        pDirector->exeNext();\n"
     b"    }\n"
     b"}\n"),
    # 0x80379F50
    (b"        mTalkState->clos();\n        _50 = true;\n\n        if (control->mIsOnRootNodeAuto) {\n"
     b"            control->rootNodeSel(MR::isYesNoSelectedYes());\n            control->rootNodePre(true);\n        }\n",
     b"        mTalkState->clos();\n\n"
     b"        if (control->mIsOnRootNodeAuto) {\n"
     b"            control->rootNodeSel(MR::isYesNoSelectedYes());\n"
     b"            if (!talkIsForwardNode(control)) {\n                _50 = true;\n            }\n"
     b"            control->rootNodePre(true);\n"
     b"        } else {\n            _50 = true;\n        }\n"),
    # 0x8037A040 : deuxieme rootNodeEve apres rootNodePre, un evenement ne s'ouvre pas comme un message.
    (b"    bool cond = control->isCurrentNodeContinue();\n\n    if (control->rootNodeEve()) {\n",
     b"    bool cond = control->isCurrentNodeContinue();\n\n    TalkFunction::onTalkStateTalking(control);\n\n    if (control->rootNodeEve()) {\n"),
    (b"            control->rootNodePre(true);\n            mTalkState = initState(control);\n            mTalkState->open();\n            setNerve(" + _NRV + b"Talk));\n\n            return;\n        }\n",
     b"            control->rootNodePre(true);\n"
     b"            if (control->rootNodeEve()) {\n"
     b"                mTalkState = initState(control);\n"
     b"                mTalkState->open();\n"
     b"                setNerve(" + _NRV + b"Talk));\n"
     b"            }\n\n"
     b"            return;\n        }\n"),
    (b"    if (isNerve(" + _NRV + b"Talk)) || isNerve(" + _NRV + b"Slct)) ||\n",
     b"    if (isNerve(" + _NRV + b"Talk)) || isNerve(" + _NRV + b"Clos)) || isNerve(" + _NRV + b"Slct)) ||\n"),
    (b"namespace {\n    TalkDirector* getTalkDirector() {\n",
     b"#include \"Game/NPC/TalkNodeCtrl.hpp\"\n"
     b"namespace {\n"
     b"    // 0x8037BEA0\n"
     b"    bool talkIsForwardNode(const TalkMessageCtrl* pCtrl) {\n"
     b"        const TalkNode* event = pCtrl->mNodeCtrl->getCurrentNodeEvent();\n"
     b"        return event != nullptr && NativeSceneMessages::flowHalf(event, 4) == 3;\n"
     b"    }\n\n"
     b"    TalkDirector* getTalkDirector() {\n"),
]

# Test sans manette : PETARI_DIAG_A=PERIODE[:DERNIERE_IMAGE] appuie sur A 6 images par periode, joueur 1 (meme chemin que PETARI_DIAG_TIR).
PATCHES["WPadButton"]["edits"].append((
    b"    mRepeat = mTrigger;\n",
    b"    if(mPad->mChannel==0){static const char* const diagA=std::getenv(\"PETARI_DIAG_A\");if(diagA){static unsigned frame=0;const unsigned period=unsigned(std::atoi(diagA));const char* stop=std::strchr(diagA,':');const unsigned until=stop?unsigned(std::atoi(stop+1)):~0u;++frame;"
    b"if(frame>until){mHold&=~WPAD_BUTTON_A;mTrigger&=~WPAD_BUTTON_A;}else if(frame%period<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;if(frame%period==0)mTrigger|=WPAD_BUTTON_A;else mTrigger&=~WPAD_BUTTON_A;}}\n"
    b"    mRepeat = mTrigger;\n"))

# Journal de test : chaque ouverture de message et chaque demande d'une scene de dialogue.
PATCHES["TalkDirector"]["edits"] += [
    (b"void TalkDirector::exeSlct() {\n",
     b"void talkLogOpen(const TalkMessageCtrl* pCtrl) {\n"
     b"    std::fprintf(stderr,\"[msg-open] label=%s index=%d talk=%u balloon=%u\\n\",(const char*)pCtrl->mNodeCtrl->_0,pCtrl->mNodeCtrl->mCurrentNodeIdx,pCtrl->mNodeCtrl->mMessageInfo.mTalkType,pCtrl->mNodeCtrl->mMessageInfo.mBalloonType);\n"
     b"}\n\n"
     b"void TalkDirector::exeSlct() {\n"),
    (b"void TalkDirector::exeTalk() {\n    TalkMessageCtrl* control = mTalkState->_04;\n",
     b"void talkLogOpen(const TalkMessageCtrl* pCtrl);\n\n"
     b"void TalkDirector::exeTalk() {\n    TalkMessageCtrl* control = mTalkState->_04;\n"
     b"    if (MR::isFirstStep(this)) {\n        talkLogOpen(control);\n    }\n"),
    (b"bool TalkDirector::start(TalkMessageCtrl* pCtrl, bool arg2, bool arg3, bool arg4) {\n",
     b"bool TalkDirector::start(TalkMessageCtrl* pCtrl, bool arg2, bool arg3, bool arg4) {\n"
     b"    {static TalkMessageCtrl* seen=nullptr;if(seen!=pCtrl){seen=pCtrl;std::fprintf(stderr,\"[msg-start] label=%s force=%d demo=%d near=%d\\n\",(const char*)pCtrl->mNodeCtrl->_0,arg2,arg3,pCtrl->isNearPlayer(0.0f));}}\n"),
]
PATCHES["WPadButton"]["prefix"] = PATCHES["WPadButton"]["prefix"] + b"#include <cstring>\n"
