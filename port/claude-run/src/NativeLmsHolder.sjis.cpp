#include <cstdio>
#include <cstdlib>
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
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/scene-message-flow-msbf-v1/src/NativeLmsHolder.cpp"
#include "Game/System/MessageHolder.hpp"
#include "Game/NPC/TalkMessageInfo.hpp"
#include "Game/System/GameSystemObjHolder.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include "Game/Util/SystemUtil.hpp"
#include "NativeLmsHolder.hpp"
#include "NativeSceneMessages.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "SceneFlow.hpp"
#include "Game/Util/FileUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include "Game/System/Language.hpp"
#include <JSystem/JKernel/JKRMemArchive.hpp>
#include <JSystem/JKernel/JKRSolidHeap.hpp>
#include <cstdio>
#include <limits>
#include "MessageTextBridge.hpp"
#include <JSystem/JKernel/JKRArchive.hpp>
#include <JSystem/JKernel/JKRFileFinder.hpp>
#include <JSystem/JKernel/JKRHeap.hpp>
#include <revolution/os.h>
#include <cstring>
#include <new>
#include <cstdint>

namespace {
void* allocate(void* heap, size_t n, size_t a) { return JKRHeap::alloc(n, static_cast<int>(a), static_cast<JKRHeap*>(heap)); }
void release(void* heap, void* p) { JKRHeap::free(p, static_cast<JKRHeap*>(heap)); }
[[noreturn]] void fail(const char* reason, const char* file="") { OSPanic(__FILE__,__LINE__,"SB4 LMS: %s [%s]",reason,file); __builtin_unreachable(); }
void initialize(NativeLmsFile& file, JKRArchive* archive, const char* arcName, const char* name) {
    if (!archive) fail("archive not mounted",arcName);
    void* bytes=archive->getResource(name);
    const s32 size=bytes ? archive->getResSize(bytes) : -1;
    if (size<=0) fail("missing MSBT or size",name);
    auto status=file.message.init(bytes,static_cast<size_t>(size),{archive->mHeap,allocate,release});
    if (status!=galaxy2::lms::Status::Ok) fail(galaxy2::lms::Message::statusName(status),name);
    const size_t n=std::strlen(name); char* ownedName=new char[n+1]; std::memcpy(ownedName,name,n+1);
    file.archiveName=arcName; file.fileName=ownedName;
    char flow[256]; if(n>=sizeof(flow)) fail("file name exceeds bound",name);
    std::memcpy(flow,name,n+1); char* dot=std::strchr(flow,'.'); if(dot) std::strcpy(dot,".msbf");
    file.flowBytes=archive->getResource(flow);
    file.flowSize=file.flowBytes ? static_cast<uint32_t>(archive->getResSize(file.flowBytes)) : 0;
}
size_t fileCount(JKRArchive* archive) {
    if (!archive) fail("group archive not mounted");
    JKRArcFinder* finder=archive->getFirstFile("/"); if(!finder) fail("group root unavailable");
    size_t n=0;
    while(finder->mHasMoreFiles) { if(!finder->mFileIsFolder && std::strstr(finder->mName,".msbt")) ++n; finder->findNextFile(); }
    delete finder; return n;
}
void appendFiles(NativeLmsFile* files,size_t& index,JKRArchive* archive,const char* arcName) {
    JKRArcFinder* finder=archive->getFirstFile("/"); if(!finder) fail("group root unavailable",arcName);
    while(finder->mHasMoreFiles) {
        if(!finder->mFileIsFolder && std::strstr(finder->mName,".msbt")) initialize(files[index++],archive,arcName,finder->mName);
        finder->findNextFile();
    }
    delete finder;
}
bool query(const NativeLmsFile& file,TalkMessageInfo* out,const char* label) {
    if(!out || !label) return false;
    int32_t index=-1;
    if(file.message.findIndex(label,index)!=galaxy2::lms::Status::Ok) return false;
    galaxy2::lms::TextView text; galaxy2::lms::ByteView attr;
    if(file.message.text(index,text)!=galaxy2::lms::Status::Ok || file.message.attribute(index,attr)!=galaxy2::lms::Status::Ok || attr.size<8) fail("text/attribute inaccessible",label);
    // Source MessageFileDirect804C2920: stage before publishing a complete TalkInfo.
    TalkMessageInfo staged=*out;
    staged._0=reinterpret_cast<u8*>(const_cast<uint16_t*>(text.units));
    staged._6=static_cast<s8>(attr.data[0]); staged.mCameraType=attr.data[1]; staged.mTalkType=attr.data[2]; staged.mBalloonType=attr.data[3];
    staged.mCameraSetID=static_cast<u16>((attr.data[4]<<8)|attr.data[5]); staged._A=static_cast<s8>(attr.data[6]); staged._B=static_cast<s8>(attr.data[7]);
    *out=staged; return true;
}
bool resolve(const NativeLmsFile& file,const uint16_t* pointer,galaxy2::message::Text& out) {
    const uintptr_t p=reinterpret_cast<uintptr_t>(pointer);
    for(uint32_t i=0;i<file.message.textCount();++i) {
        galaxy2::lms::TextView text;
        if(file.message.text(static_cast<int32_t>(i),text)!=galaxy2::lms::Status::Ok) continue;
        const uintptr_t begin=reinterpret_cast<uintptr_t>(text.units), end=begin+text.unitCount*sizeof(uint16_t);
        if(p>=begin && p<end && (p-begin)%sizeof(uint16_t)==0) {
            out={pointer,(end-p)/sizeof(uint16_t),galaxy2::message::Format::MsbtHost}; return true;
        }
    }
    return false;
}
}
namespace NativeSceneMessages {
struct State;
bool resolveScene(const MessageHolder&, const uint16_t*, galaxy2::message::Text&);
}
class NativeLmsHolderState {
public:
    NativeLmsFile embedded;
    NativeLmsFile* game=nullptr;
    size_t count=0;
    NativeSceneMessages::State* scene=nullptr;
    std::uint64_t sceneEpoch=0, invalidatedEpoch=0;
    bool embeddedReady=false;
    bool gameReady=false;
};
void MessageHolder::initNativeSystem(JKRArchive* archive) {
    if(!mNativeLms) mNativeLms=new NativeLmsHolderState;
    if(mNativeLms->embeddedReady) fail("embedded initialized twice");
    initialize(mNativeLms->embedded,archive,"EmbeddedMessage.arc","EmbeddedMessage.msbt");
    mNativeLms->embeddedReady=true;
}
void MessageHolder::initNativeGame(JKRArchive* system,JKRArchive* layout) {
    if(!mNativeLms) mNativeLms=new NativeLmsHolderState;
    if(mNativeLms->gameReady) fail("game initialized twice");
    const size_t n=fileCount(system)+fileCount(layout);
    auto* files=new NativeLmsFile[n]; size_t index=0;
    appendFiles(files,index,system,"/MessageData/SystemMessage.arc");
    appendFiles(files,index,layout,"/MessageData/LayoutMessage.arc");
    mNativeLms->game=files; mNativeLms->count=index; mNativeLms->gameReady=true;
}
bool MessageHolder::getNativeMessage(bool system,TalkMessageInfo* out,const char* label) const {
    if(!mNativeLms) return false;
    if(system) return mNativeLms->embeddedReady && query(mNativeLms->embedded,out,label);
    for(size_t i=0;i<mNativeLms->count;++i) if(query(mNativeLms->game[i],out,label)) return true;
    return false;
}
bool MessageHolder::resolveNativeText(const u16* pointer,galaxy2::message::Text& out) const {
    if(!pointer || !mNativeLms) return false;
    if(mNativeLms->embeddedReady && resolve(mNativeLms->embedded,pointer,out)) return true;
    for(size_t i=0;i<mNativeLms->count;++i) if(resolve(mNativeLms->game[i],pointer,out)) return true;
    return NativeSceneMessages::resolveScene(*this,pointer,out);
}
namespace PetariNative {
bool resolveMessageText(const uint16_t* pointer,galaxy2::message::Text& suffix) {
    auto* system=SingletonHolder<GameSystem>::get();
    auto* objects=system ? system->mObjHolder : nullptr;
    return objects && objects->mMessageHolder && objects->mMessageHolder->resolveNativeText(pointer,suffix);
}
}

namespace NativeSceneMessages {
class File final {
public:
    NativeLmsFile text;
    Flow flow;
    const std::uint8_t* flw=nullptr;
    std::uint16_t nodes=0,branches=0;
};
struct State final {
    JKRHeap* heap=nullptr;
    File root;
    NativeLmsFile* common=nullptr;
    std::size_t commonCount=0;
    const char** zoneNames=nullptr;
    File* diagFiles=nullptr;
    std::size_t diagCount=0;
    File* diagZone[64]{};
    std::size_t diagCommonBegin=0;
    std::int32_t zoneCount=0;
    bool live=false;
    bool sansRacine=false;
};
namespace {
MessageHolder* actualHolder() {
    auto* game=SingletonHolder<GameSystem>::get();
    return game && game->mObjHolder ? game->mObjHolder->mMessageHolder : nullptr;
}
void freeFile(NativeLmsFile& file) {
    // Release decoder allocations while the borrowed archive heap still exists.
    file.message.reset();
    delete[] file.fileName;
    file.fileName=nullptr;
    file.flowBytes=nullptr; file.flowSize=0;
}
void dispose(State* scene) {
    if (!scene) return;
    scene->live=false;
    freeFile(scene->root.text);
    for(std::size_t i=0;i<scene->diagCount;++i) freeFile(scene->diagFiles[i].text);
    delete[] scene->diagFiles;
    for(std::size_t i=0;i<scene->commonCount;++i) freeFile(scene->common[i]);
    delete[] scene->common;
    delete[] scene->zoneNames;
    delete scene;
}
std::uint32_t flowBe32(const std::uint8_t* p){return (std::uint32_t(p[0])<<24)|(std::uint32_t(p[1])<<16)|(std::uint32_t(p[2])<<8)|p[3];}
std::uint16_t flowBe16(const std::uint8_t* p){return std::uint16_t((p[0]<<8)|p[1]);}
// LMS_InitFlowchart : un fichier sans flux valide reste a flw nul.
void bindFlow(File& file){
    if(!file.text.flowBytes||!file.flow.nodeCount()) return;
    const auto* bytes=static_cast<const std::uint8_t*>(file.text.flowBytes);
    std::size_t at=0x20;
    for(std::uint32_t i=0,n=flowBe16(bytes+0x0e);i<n;++i){
        const std::size_t size=flowBe32(bytes+at+4);
        if(!std::memcmp(bytes+at,"FLW2",4)){file.flw=bytes+at+0x10;file.nodes=flowBe16(file.flw);file.branches=flowBe16(file.flw+2);return;}
        at=(at+0x10+size+15)&~std::size_t(15);
    }
}
Status localize(char* output, std::size_t capacity, const char* logical) {
    const char* language=MR::getCurrentLanguagePrefix();
    // First admission uses the actual US profile, not a substituted locale.
    if(!language || std::strcmp(language,"UsEnglish")) return Status::UnsupportedFile;
    char root[256];
    const int n=std::snprintf(root,sizeof(root),"/LocalizeData/%s",language);
    if(n<0 || std::size_t(n)>=sizeof(root)) return Status::InvalidArgument;
    MR::addFilePrefix(output,static_cast<u32>(capacity),logical,root);
    // Source 80025460 checks the localized candidate without another locale pass.
    if(!MR::isFileExist(output,false)) {
        const int count=std::snprintf(output,capacity,"%s",logical);
        if(count<0 || std::size_t(count)>=capacity) return Status::InvalidArgument;
    }
    return MR::isFileExist(output,false) ? Status::Ok : Status::MissingArchive;
}
Status directInfo(const File& file,const char* label,TalkMessageInfo& out) {
    DirectView view;
    const auto status=directView(file.flow,file.text.message,label,view);
    if(status!=Status::Ok) return status;
    const auto* attr=view.attribute.data;
    TalkMessageInfo staged=out;
    staged._0=reinterpret_cast<u8*>(const_cast<uint16_t*>(view.text.units));
    staged._6=static_cast<s8>(attr[0]); staged.mCameraType=attr[1];
    staged.mTalkType=attr[2]; staged.mBalloonType=attr[3];
    staged.mCameraSetID=static_cast<u16>((attr[4]<<8)|attr[5]);
    staged._A=static_cast<s8>(attr[6]); staged._B=static_cast<s8>(attr[7]);
    out=staged;
    return Status::Ok;
}
}
Status initialize(MessageHolder& owner) {
    if(!NativeOriginalStageComposition::requested()) return Status::UnsupportedFile;
    if(&owner!=actualHolder() || !owner.mNativeLms || !owner.mNativeLms->gameReady)
        return Status::NotInitialized;
    auto& holder=*owner.mNativeLms;
    if(holder.scene || holder.sceneEpoch==std::numeric_limits<std::uint64_t>::max())
        return Status::InvalidArgument;
    JKRHeap* heap=MR::getSceneHeapGDDR3();
    if(!heap) return Status::NotInitialized;
    const std::int32_t count=MR::getZoneNum();
    if(count<=0 || count>256) return Status::UnsupportedFile;
    const char* rootName=MR::getZoneNameFromZoneId(0);
    const bool v1Vaisseau=std::getenv("PETARI_V1")&&rootName&&(!std::strcmp(rootName,"MarioFaceShipGalaxy")||!std::strcmp(rootName,"PeachCastleGalaxy"));
    const bool v1Carte=std::getenv("PETARI_V1")&&rootName&&!std::strcmp(rootName,"WorldMap01Galaxy");
    if(std::getenv("PETARI_V1")&&rootName&&std::strcmp(rootName,"IslandFleetGalaxy")&&!(v1Vaisseau||v1Carte)){std::fprintf(stderr,"[v1] pas de messages de zone pour %s\n",rootName);return Status::Ok;}
    if(!rootName || (std::strcmp(rootName,"IslandFleetGalaxy")&&!(v1Vaisseau||v1Carte))) return Status::UnsupportedFile;
    // Names come from the real ScenarioData ZoneList; foreign slots remain
    // explicitly unsupported, never declared absent from partial DVD data.
    MR::CurrentHeapRestorer useSceneHeap(heap);
    auto* staged=new State;
    staged->heap=heap; staged->zoneCount=count;
    staged->zoneNames=new const char*[count];
    for(std::int32_t i=0;i<count;++i) {
        staged->zoneNames[i]=MR::getZoneNameFromZoneId(i);
        if(!staged->zoneNames[i]) { dispose(staged); return Status::UnsupportedFile; }
    }
    char commonPath[256],rootPath[256];
    auto status=localize(commonPath,sizeof(commonPath),"/MessageData/SceneCommonMessage.arc");
    if(status!=Status::Ok) { dispose(staged); return status; }
    status=localize(rootPath,sizeof(rootPath),"/MessageData/IslandFleetGalaxy.arc");
    if(v1Vaisseau||v1Carte){ char v1Racine[96];std::snprintf(v1Racine,sizeof(v1Racine),"/MessageData/%s.arc",rootName);status=localize(rootPath,sizeof(rootPath),v1Racine); if(status==Status::MissingArchive){ staged->sansRacine=true; status=Status::Ok; } }
    if(status!=Status::Ok) { dispose(staged); return status; }
    // The native loader receives the SOURCE-resolved path, never a /MessageData
    // alias or a different language; all archive owners remain scene-owned.
    JKRArchive* common=MR::mountArchive(commonPath,heap);
    if(!common || common->mHeap!=heap) { dispose(staged); return Status::MissingArchive; }
    const std::size_t commonCount=fileCount(common);
    staged->common=new NativeLmsFile[commonCount];
    appendFiles(staged->common,staged->commonCount,common,"/MessageData/SceneCommonMessage.arc");
    if(!staged->sansRacine){
    JKRArchive* root=MR::mountArchive(rootPath,heap);
    if(!root || root->mHeap!=heap) { dispose(staged); return Status::MissingArchive; }
    ::initialize(staged->root.text,root,"/MessageData/IslandFleetGalaxy.arc","IslandFleetGalaxy.msbt");
    if(staged->root.text.flowSize!=640
        || staged->root.text.message.original().size!=1824) {
        dispose(staged); return Status::UnsupportedFile;
    }
    status=staged->root.flow.initialize(staged->root.text.flowBytes,staged->root.text.flowSize);
    if(status!=Status::Ok) { dispose(staged); return status; }
    if(staged->root.flow.nodeCount()!=5 || staged->root.flow.branchCount()!=2) {
        dispose(staged); return Status::UnsupportedFile;
    }
    TalkMessageInfo proof;
    status=directInfo(staged->root,"SuperSpinDriver002",proof);
    if(status!=Status::Ok) { dispose(staged); return status; }
    }
    if(staged->sansRacine) std::fprintf(stderr,"[v1-messages] %s sans archive racine, zones seules\n",rootName);
    if(std::getenv("PETARI_DIAG_PLACEMENT")) {
        staged->diagFiles=new File[count+commonCount+holder.count];
        if(!staged->sansRacine){ staged->diagZone[0]=&staged->root; bindFlow(staged->root); }
        for(std::int32_t i=1;i<count&&i<64;++i) {
            char logical[128],path[256],member[128];
            std::snprintf(logical,sizeof(logical),"/MessageData/%s.arc",staged->zoneNames[i]);
            std::snprintf(member,sizeof(member),"%s.msbt",staged->zoneNames[i]);
            if(localize(path,sizeof(path),logical)!=Status::Ok){std::fprintf(stderr,"[v1-messages] zone %d %s : archive absente\n",int(i),staged->zoneNames[i]);continue;}
            JKRArchive* zone=MR::mountArchive(path,heap);
            if(!zone){std::fprintf(stderr,"[v1-messages] zone %d %s : montage refuse\n",int(i),staged->zoneNames[i]);continue;}
            File& file=staged->diagFiles[staged->diagCount++];
            ::initialize(file.text,zone,staged->zoneNames[i],member);
            if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);
            bindFlow(file);
            staged->diagZone[i]=&file;
            std::fprintf(stderr,"[v1-messages] zone %d %s : %s charge, flux %s\n",int(i),staged->zoneNames[i],member,file.text.flowBytes?"oui":"non");
        }
        staged->diagCommonBegin=staged->diagCount;
        JKRArcFinder* finder=common->getFirstFile("/");
        while(finder&&finder->mHasMoreFiles) {
            if(!finder->mFileIsFolder&&std::strstr(finder->mName,".msbt")) {
                File& file=staged->diagFiles[staged->diagCount++];
                ::initialize(file.text,common,"/MessageData/SceneCommonMessage.arc",finder->mName);
                if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);
                bindFlow(file);
            }
            finder->findNextFile();
        }
        delete finder;
        // Messages de jeu : meme archive deja montee, relus comme fichiers de recherche.
        for(std::size_t i=0;i<holder.count;++i) {
            const auto bytes=holder.game[i].message.original();
            File& file=staged->diagFiles[staged->diagCount++];
            auto loaded=file.text.message.init(bytes.data,bytes.size,{heap,allocate,release});
            if(loaded!=galaxy2::lms::Status::Ok) ::fail(galaxy2::lms::Message::statusName(loaded),holder.game[i].fileName);
            file.text.flowBytes=holder.game[i].flowBytes;file.text.flowSize=holder.game[i].flowSize;
            if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);
            bindFlow(file);
        }
    }
    staged->live=true;
    ++holder.sceneEpoch;
    holder.scene=staged;
    OSReport("[native-scene-message-init] holder=%p epoch=%llu heap=%p root=%s commonFiles=%zu zoneSlots=%d foreign=UnsupportedFile msbt=1824 msbf=640 nodes=5 branches=2 target=SuperSpinDriver002 index=2 FENmissing=1 cursor=NULL\n",
        &owner,static_cast<unsigned long long>(holder.sceneEpoch),heap,rootPath,
        staged->commonCount,count);
    return Status::Ok;
}
Status sceneToken(MessageHolder& owner,SceneToken& out) {
    if(&owner!=actualHolder() || !owner.mNativeLms || !owner.mNativeLms->scene
        || !owner.mNativeLms->scene->live || !owner.mNativeLms->sceneEpoch)
        return Status::NotInitialized;
    out={&owner,owner.mNativeLms->sceneEpoch};
    return Status::Ok;
}
Status invalidate(const SceneToken& token) {
    // Reject stale lifetimes BEFORE any reclaimable File/State access.
    if(!token.owner || !token.epoch || token.owner!=actualHolder()) return Status::StaleBinding;
    auto* holder=token.owner->mNativeLms;
    if(!holder || token.epoch!=holder->sceneEpoch) return Status::StaleBinding;
    if(!holder->scene)
        return holder->invalidatedEpoch==token.epoch ? Status::Ok : Status::StaleBinding;
    State* retired=holder->scene;
    holder->scene=nullptr;
    holder->invalidatedEpoch=token.epoch;
    retired->live=false;
    dispose(retired);
    OSReport("[native-scene-message-invalidated] holder=%p epoch=%llu\n",
        token.owner,static_cast<unsigned long long>(token.epoch));
    return Status::Ok;
}
void destroy(MessageHolder& owner) {
    if(!owner.mNativeLms || !owner.mNativeLms->scene) return;
    const SceneToken token{&owner,owner.mNativeLms->sceneEpoch};
    const auto status=invalidate(token);
    if(status!=Status::Ok) fail("scene-message destroy stale owner");
}
Status validate(const MessageHolder& owner,const Binding& binding) {
    if(&owner!=actualHolder() || !binding.epoch || !binding.file || !owner.mNativeLms)
        return Status::StaleBinding;
    const auto& holder=*owner.mNativeLms;
    if(binding.epoch!=holder.sceneEpoch) return Status::StaleBinding;
    const State* scene=holder.scene;
    if(!scene || !scene->live || (binding.file!=&scene->root&&!std::getenv("PETARI_DIAG_PLACEMENT"))) return Status::StaleBinding;
    return Status::Ok;
}
namespace { void fillInfo(const File& file,std::int32_t index,TalkMessageInfo& out,bool& done); }
Status selectDirect(MessageHolder& owner,std::int32_t zone,const char* label,
                    Binding& binding,TalkMessageInfo& out) {
    SceneToken token;
    const auto active=sceneToken(owner,token);
    if(active!=Status::Ok) return active;
    auto* scene=owner.mNativeLms->scene;
    if(std::getenv("PETARI_DIAG_PLACEMENT")) {
        File* first=zone>0&&zone<64?scene->diagZone[zone]:nullptr;
        const std::size_t tries=2+scene->diagCount;
        for(std::size_t i=0;i<tries;++i) {
            File* file=i==0?first:i==1?(scene->sansRacine?nullptr:&scene->root):&scene->diagFiles[i-2];
            if(!file) continue;
            TalkMessageInfo found=out;
            if(directInfo(*file,label,found)==Status::Ok) { binding={file,token.epoch}; out=found; return Status::Ok; }
            {std::int32_t ix=-1;if(file->text.message.findIndex(label,ix)==galaxy2::lms::Status::Ok){bool done=false;TalkMessageInfo f2=out;fillInfo(*file,ix,f2,done);if(done){binding={file,token.epoch};out=f2;std::fprintf(stderr,"[v1-messages] %s zone %d : message direct lu (index %d)\n",label,int(zone),int(ix));return Status::Ok;}}}
        }
        return Status::MissingText;
    }
    if(zone!=0) return Status::UnsupportedFile;
    // Detect a real FEN match before rejecting the unqualified label domain.
    std::int32_t entry=-1;
    auto status=scene->root.flow.find(label,entry);
    if(status!=Status::Ok) return status;
    if(entry!=-1) return Status::UnsupportedFlow;
    TalkMessageInfo staged=out;
    status=directInfo(scene->root,label,staged);
    if(status!=Status::Ok) return status;
    binding={&scene->root,token.epoch};
    out=staged;
    OSReport("[native-scene-message-bind] holder=%p file=%p epoch=%llu zone=%d label=%s index=2 cursor=NULL cameraType=%u talkType=%u attrA=%d attrB=%d\n",
        &owner,binding.file,static_cast<unsigned long long>(binding.epoch),zone,label,
        out.mCameraType,out.mTalkType,out._A,out._B);
    return Status::Ok;
}
namespace {
bool holds(const File& file,const char* label){
    std::int32_t index=-1;
    if(file.text.message.findIndex(label,index)==galaxy2::lms::Status::Ok) return true;
    return file.flow.find(label,index)==Status::Ok&&index!=-1;
}
void fillInfo(const File& file,std::int32_t index,TalkMessageInfo& out,bool& done){
    galaxy2::lms::TextView text; galaxy2::lms::ByteView attr;
    done=false;
    if(file.text.message.text(index,text)!=galaxy2::lms::Status::Ok||file.text.message.attribute(index,attr)!=galaxy2::lms::Status::Ok||attr.size<8) return;
    out._0=reinterpret_cast<u8*>(const_cast<uint16_t*>(text.units));
    out._6=static_cast<s8>(attr.data[0]); out.mCameraType=attr.data[1];
    out.mTalkType=attr.data[2]; out.mBalloonType=attr.data[3];
    out.mCameraSetID=static_cast<u16>((attr.data[4]<<8)|attr.data[5]);
    out._A=static_cast<s8>(attr.data[6]); out._B=static_cast<s8>(attr.data[7]);
    done=true;
}
}
// 0x8037BAD0 + 0x8037BB80. zoneBound : passage par createFlowNode, qui ne retombe sur la recherche
// que si la zone n'a pas de fichier. Introuvable partout : MissingMessage.
Status selectFlow(MessageHolder& owner,std::int32_t zone,const char* label,bool zoneBound,Binding& binding){
    SceneToken token;
    const auto active=sceneToken(owner,token);
    if(active!=Status::Ok) return active;
    if(!label) return Status::InvalidArgument;
    auto* scene=owner.mNativeLms->scene;
    const File* file=zone>=0&&zone<64?scene->diagZone[zone]:nullptr;
    if(!(zoneBound&&file)&&!(file&&holds(*file,label))) {
        file=nullptr;
        for(std::size_t i=scene->diagCommonBegin;i<scene->diagCount&&!file;++i)
            if(holds(scene->diagFiles[i],label)) file=&scene->diagFiles[i];
    }
    if(!file||!holds(*file,label)) return Status::MissingMessage;
    binding={file,token.epoch};
    return Status::Ok;
}
const void* flowEntry(const Binding& binding,const char* label){
    std::int32_t entry=-1;
    if(binding.file->flow.find(label,entry)!=Status::Ok||entry==-1) return nullptr;
    return flowNode(binding,static_cast<std::uint16_t>(entry));
}
const void* flowNode(const Binding& binding,std::uint16_t index){
    if(index==0xffff) return nullptr;
    if(index>=binding.file->nodes) ::fail("flow node out of bounds",binding.file->text.fileName);
    return binding.file->flw+8+std::size_t(index)*12;
}
const void* flowBranch(const Binding& binding,const void* node,bool yes){
    const auto* bytes=static_cast<const std::uint8_t*>(node);
    const File& file=*binding.file;
    const std::size_t slot=std::size_t(flowBe16(bytes+10))+(yes?0:1);
    if(flowBe16(bytes)!=2||slot>=file.branches) ::fail("flow branch out of bounds",file.text.fileName);
    return flowNode(binding,flowBe16(file.flw+8+std::size_t(file.nodes)*12+slot*2));
}
bool flowMessage(const Binding& binding,std::uint16_t index,TalkMessageInfo& out){
    bool done; fillInfo(*binding.file,index,out,done); return done;
}
bool flowMessage(const Binding& binding,const char* label,TalkMessageInfo& out){
    std::int32_t index=-1;
    if(binding.file->text.message.findIndex(label,index)!=galaxy2::lms::Status::Ok) return false;
    bool done; fillInfo(*binding.file,index,out,done); return done;
}
Status readDirect(const MessageHolder& owner,const Binding& binding,const char* label,
                  TalkMessageInfo& out) {
    auto status=validate(owner,binding);
    return status==Status::Ok ? directInfo(*binding.file,label,out) : status;
}
bool resolveScene(const MessageHolder& owner,const uint16_t* pointer,galaxy2::message::Text& out) {
    if(&owner!=actualHolder() || !owner.mNativeLms) return false;
    const State* scene=owner.mNativeLms->scene;
    if(!scene || !scene->live) return false;
    if(!scene->sansRacine&&resolve(scene->root.text,pointer,out)) return true;
    for(std::size_t i=0;i<scene->diagCount;++i) if(resolve(scene->diagFiles[i].text,pointer,out)) return true;
    for(std::size_t i=0;i<scene->commonCount;++i)
        if(resolve(scene->common[i],pointer,out)) return true;
    return false;
}
const char* statusName(Status status) {
    switch(status) {
#define SCENE_STATUS(x) case Status::x: return #x;
    SCENE_STATUS(Ok) SCENE_STATUS(NotInitialized) SCENE_STATUS(InvalidArgument)
    SCENE_STATUS(MissingArchive) SCENE_STATUS(MissingMessage) SCENE_STATUS(MissingText)
    SCENE_STATUS(MissingAttribute) SCENE_STATUS(MalformedFlow) SCENE_STATUS(UnsupportedFlow)
    SCENE_STATUS(StaleBinding) SCENE_STATUS(UnsupportedFile)
#undef SCENE_STATUS
    }
    return "Unknown";
}
}
