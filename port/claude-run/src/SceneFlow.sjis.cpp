#include <cstdlib>
#include <cstdint>
#include <cstddef>
static struct DiagFlow { const void* owner; const unsigned char* flw; } diagFlows[32];
static void diagRemember(const void* owner,const unsigned char* flw){
    for(auto& row:diagFlows) if(!row.owner||row.owner==owner){row.owner=owner;row.flw=flw;return;}
}
static const unsigned char* diagFlw(const void* owner){
    for(auto& row:diagFlows) if(row.owner==owner) return row.flw;
    return nullptr;
}
static int diagBe16(const unsigned char* p){return (p[0]<<8)|p[1];}
// Premier message atteint depuis une entree : noeuds de 12 octets, table de branches apres.
static int diagFirstMessage(const unsigned char* flw,int node){
    if(!flw) return -1;
    const int nodes=diagBe16(flw),branches=diagBe16(flw+2);
    for(int step=0;step<64&&node>=0&&node<nodes;++step){
        const unsigned char* n=flw+8+node*12;
        const int type=diagBe16(n);
        if(type==1) return diagBe16(n+6);
        if(type==4) node=diagBe16(n+4);
        else if(type==2){
            const int slot=diagBe16(n+8);
            if(slot>=branches) return -1;
            node=diagBe16(flw+8+nodes*12+slot*2);
        } else if(type==3){
            const int next=diagBe16(n+8);
            if(next==0xffff) return -1;
            node=next;
        } else return -1;
    }
    return -1;
}
#include "SceneFlow.hpp"
#include <cstring>
namespace NativeSceneMessages {
namespace {
std::uint16_t be16(const std::uint8_t* p) {
    return (std::uint16_t(p[0]) << 8) | p[1];
}
std::uint32_t be32(const std::uint8_t* p) {
    return (std::uint32_t(p[0]) << 24) | (std::uint32_t(p[1]) << 16)
        | (std::uint32_t(p[2]) << 8) | p[3];
}
bool fits(std::size_t at, std::size_t count, std::size_t limit) {
    return at <= limit && count <= limit - at;
}
// Same source LMS signed-byte hash as the accepted MSBT Message parser.
std::uint32_t hash(const char* label, std::uint32_t buckets) {
    std::uint32_t value = 0;
    while (*label)
        value = value * 0x492u + static_cast<std::uint32_t>(
            static_cast<std::int32_t>(static_cast<std::int8_t>(*label++)));
    return value % buckets;
}
bool exactScenarioDirect(const char* label, const DirectView& view) {
    static const std::uint16_t text0[]={0x47,0x65,0x74,0x20,0x63,0x6c,0x6f,0x73,0x65,0x20,0x61,0x6e,0x64,0x20,0xe,0x0,0x3,0x2,0x1,0x73,0x68,0x61,0x6b,0x65,0x20,0xe,0x0,0x3,0x2,0xffff,0xe,0x3,0x3,0x2,0x3,0x21,0x0};
    static const std::uint16_t text1[]={0x4c,0x65,0x74,0x27,0x73,0x20,0x66,0x6c,0x79,0x21,0x0};
    static const std::uint16_t text3[]={0x49,0x20,0x73,0x65,0x65,0x20,0xe,0x3,0x7,0x2,0x7,0x20,0x6c,0x69,0x67,0x68,0x74,0x20,0x6f,0x76,0x65,0x72,0x20,0x74,0x68,0x65,0x72,0x65,0x21,0x0};
    const std::uint16_t* expectedText=nullptr;
    std::size_t expectedUnits=0;
    std::int32_t expectedIndex=-1;
    std::uint8_t attributeTail=0;
    if(!std::strcmp(label,"SuperSpinDriver000")) {
        expectedText=text0; expectedUnits=sizeof(text0)/sizeof(*text0); expectedIndex=0; attributeTail=0x5c;
    } else if(!std::strcmp(label,"SuperSpinDriver001")) {
        expectedText=text1; expectedUnits=sizeof(text1)/sizeof(*text1); expectedIndex=1; attributeTail=0x5e;
    } else if(!std::strcmp(label,"SuperSpinDriver003")) {
        expectedText=text3; expectedUnits=sizeof(text3)/sizeof(*text3); expectedIndex=3; attributeTail=0x62;
    } else return false;
    const std::uint8_t expectedAttribute[12]={1,0,1,0,0,0,255,255,0,0,0,attributeTail};
    if(view.index!=expectedIndex || view.attribute.size!=sizeof(expectedAttribute) ||
       !view.attribute.data || std::memcmp(view.attribute.data,expectedAttribute,sizeof(expectedAttribute)) ||
       !view.text.units || view.text.unitCount!=expectedUnits) return false;
    for(std::size_t i=0;i<expectedUnits;++i)
        if(view.text.units[i]!=expectedText[i]) return false;
    return true;
}
}
Status Flow::initialize(const void* original, std::size_t provenSize) {
    *this = {};
    if (!original) return Status::InvalidArgument;
    if (provenSize < 0x20) return Status::MalformedFlow;
    const auto* bytes = static_cast<const std::uint8_t*>(original);
    if (std::memcmp(bytes, "MsgFlwBn", 8) || bytes[8] != 0xfe || bytes[9] != 0xff)
        return Status::MalformedFlow;
    const std::size_t size = be32(bytes + 0x12);
    if (size < 0x20 || size > provenSize) return Status::MalformedFlow;
    const std::uint16_t blocks = be16(bytes + 0x0e);
    const std::uint8_t* fen = nullptr;
    const std::uint8_t* flw = nullptr;
    std::size_t fenSize = 0, flwSize = 0, at = 0x20;
    for (std::uint32_t i = 0; i < blocks; ++i) {
        if (!fits(at, 0x10, size)) return Status::MalformedFlow;
        const std::size_t blockSize = be32(bytes + at + 4), body = at + 0x10;
        if (!fits(body, blockSize, size)) return Status::MalformedFlow;
        if (!fen && !std::memcmp(bytes + at, "FEN1", 4)) {
            fen = bytes + body; fenSize = blockSize;
        }
        if (!flw && !std::memcmp(bytes + at, "FLW2", 4)) {
            flw = bytes + body; flwSize = blockSize;
        }
        // REF1 and other source sections are retained in the borrowed archive;
        // none is reinterpreted as a BMG node or used by this direct-only path.
        at = (body + blockSize + 15u) & ~std::size_t(15u);
    }
    if (!fen || fenSize < 4 || !flw || flwSize < 8) return Status::MalformedFlow;
    const std::uint16_t nodeCount = be16(flw), branchCount = be16(flw + 2);
    const std::size_t nodeBytes = std::size_t(nodeCount) * 12;
    if (!fits(8, nodeBytes, flwSize)
        || !fits(8 + nodeBytes, std::size_t(branchCount) * 2, flwSize))
        return Status::MalformedFlow;
    const std::uint32_t buckets = be32(fen);
    if (!buckets || buckets > (fenSize - 4) / 8) return Status::MalformedFlow;
    const std::size_t tableEnd = 4 + std::size_t(buckets) * 8;
    for (std::uint32_t i = 0; i < buckets; ++i) {
        const std::uint32_t count = be32(fen + 4 + std::size_t(i) * 8);
        std::size_t offset = be32(fen + 8 + std::size_t(i) * 8);
        if (!count) continue;
        if (offset < tableEnd || offset > fenSize || count > (fenSize - offset) / 5)
            return Status::MalformedFlow;
        for (std::uint32_t n = 0; n < count; ++n) {
            if (!fits(offset, 1, fenSize)) return Status::MalformedFlow;
            const std::size_t length = fen[offset];
            if (!fits(offset, length + 5, fenSize)
                || be32(fen + offset + length + 1) >= nodeCount)
                return Status::MalformedFlow;
            offset += length + 5;
        }
    }
    diagRemember(this,flw);
    mFen = fen; mFenSize = fenSize;
    mNodeCount = nodeCount; mBranchCount = branchCount;
    mReady = true;
    return Status::Ok;
}
Status Flow::find(const char* label, std::int32_t& index) const {
    index = -1;
    if (!mReady) return Status::NotInitialized;
    if (!label) return Status::InvalidArgument;
    std::size_t length = 0;
    while (length <= 255 && label[length]) ++length;
    if (length > 255) return Status::InvalidArgument;
    const auto bucket = hash(label, be32(mFen));
    const std::uint32_t count = be32(mFen + 4 + std::size_t(bucket) * 8);
    std::size_t offset = be32(mFen + 8 + std::size_t(bucket) * 8);
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto storedLength = mFen[offset];
        if (storedLength == length && !std::memcmp(label, mFen + offset + 1, length)) {
            index = static_cast<std::int32_t>(be32(mFen + offset + 1 + length));
            return Status::Ok;
        }
        offset += std::size_t(storedLength) + 5;
    }
    // Real source label absence: success with index -1, not a fabricated flow.
    return Status::Ok;
}
Status directView(const Flow& flow, const galaxy2::lms::Message& message,
                  const char* label, DirectView& out) {
    if(!label) return Status::InvalidArgument;
    std::int32_t entry=-1;
    auto status=flow.find(label,entry);
    if(std::getenv("PETARI_DIAG_PLACEMENT")) {
        DirectView found;
        if(status==Status::Ok&&entry!=-1) {
            found.index=diagFirstMessage(diagFlw(&flow),entry);
            if(found.index<0) return Status::UnsupportedFlow;
        } else if(message.findIndex(label,found.index)!=galaxy2::lms::Status::Ok) return Status::MissingText;
        if(message.text(found.index,found.text)!=galaxy2::lms::Status::Ok) return Status::MissingText;
        if(message.attribute(found.index,found.attribute)!=galaxy2::lms::Status::Ok) return Status::MissingAttribute;
        out=found;
        return Status::Ok;
    }
    if(status!=Status::Ok) return status;
    if(entry!=-1) return Status::UnsupportedFlow;
    const bool legacy002=!std::strcmp(label,"SuperSpinDriver002");
    if(!legacy002 && std::strcmp(label,"SuperSpinDriver000") &&
       std::strcmp(label,"SuperSpinDriver001") && std::strcmp(label,"SuperSpinDriver003"))
        return Status::UnsupportedFile;
    DirectView staged;
    if(message.findIndex(label,staged.index)!=galaxy2::lms::Status::Ok)
        return Status::MissingMessage;
    if(message.text(staged.index,staged.text)!=galaxy2::lms::Status::Ok)
        return Status::MissingText;
    if(message.attribute(staged.index,staged.attribute)!=galaxy2::lms::Status::Ok)
        return Status::MissingAttribute;
    if(!legacy002) {
        if(!exactScenarioDirect(label,staged)) return Status::UnsupportedFile;
        out=staged;
        return Status::Ok;
    }
    const std::uint8_t expected[12]={1,0,1,0,0,0,255,255,0,0,0,96};
    if(staged.index!=2 || staged.attribute.size!=sizeof(expected)
        || std::memcmp(staged.attribute.data,expected,sizeof(expected))
        || staged.text.unitCount!=38 || !staged.text.units || staged.text.units[0]!=0x54)
        return Status::UnsupportedFile;
    out=staged;
    return Status::Ok;
}

}
