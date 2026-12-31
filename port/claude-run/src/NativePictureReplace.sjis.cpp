#include <cstddef>
#include <cstdint>
const std::uint16_t* v1NomJoueur(unsigned index, bool luigi, std::size_t& longueur);
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-oneup-msbt-v1/v1/NativePictureReplace.cpp"
#include "NativePictureReplace.hpp"
namespace ReplaceTagProcessor {
MsbtResult ReplaceMsbtBounded(std::uint16_t* destination,std::size_t capacity,galaxy2::message::Text text,LuigiQuery query,void* user) {
    using namespace galaxy2::message;
    MsbtResult result{MsbtStatus::Ok,0,0,0};
    if(!destination||!text.units||text.format!=Format::MsbtHost||capacity==0) { result.status=MsbtStatus::InvalidArgument;return result; }
    std::size_t offset=0;
    while(true) {
        bool next=false;auto status=isNextTag(text,offset,next);
        if(status!=Status::Ok){result.status=MsbtStatus::Truncated;return result;}
        Token token;
        if(next) { if(result.written>=capacity){result.status=MsbtStatus::Capacity;return result;}destination[result.written]=0;return result; }
        status=readToken(text,offset,token);
        if(status==Status::Terminator) { if(result.written>=capacity){result.status=MsbtStatus::Capacity;return result;}destination[result.written]=0;return result; }
        if(status!=Status::Ok){result.status=MsbtStatus::Truncated;return result;}
        if(token.kind==TokenKind::Tag) {
            if(token.tag.getGroup()==6) {
                // G2 Replace lookup table is groups5/9/3. Number is copied
                // verbatim at this phase, retaining its NUL-bearing payload.
                if(token.tag.getParamLength()!=8){result.status=MsbtStatus::UnsupportedTag;return result;}
                if(capacity-result.written<=token.consumedUnits){result.status=MsbtStatus::Capacity;return result;}
                for(std::size_t i=0;i<token.consumedUnits;++i)
                    destination[result.written+i]=text.units[offset+i];
                result.written+=token.consumedUnits;offset+=token.consumedUnits;
                continue;
            }
            if(token.tag.getGroup()==5) {
                std::size_t n=0;const std::uint16_t* nom=nullptr;
                if(token.tag.getTag()==0) {
                    std::uint8_t index=0;
                    if(token.tag.getParam8(0,index)!=Status::Ok){result.status=MsbtStatus::UnsupportedTag;return result;}
                    nom=v1NomJoueur(index,query?query(user):false,n);
                    if(!nom){result.status=MsbtStatus::UnsupportedTag;return result;}
                }
                if(capacity-result.written<=n){result.status=MsbtStatus::Capacity;return result;}
                for(std::size_t i=0;i<n;++i)destination[result.written+i]=nom[i];
                result.written+=n;offset+=token.consumedUnits;
                continue;
            }
            if(token.tag.getGroup()==9){result.status=MsbtStatus::UnsupportedTag;return result;}
            if(token.tag.getGroup()!=3) {
                if(capacity-result.written<=token.consumedUnits){result.status=MsbtStatus::Capacity;return result;}
                for(std::size_t i=0;i<token.consumedUnits;++i)
                    destination[result.written+i]=text.units[offset+i];
                result.written+=token.consumedUnits;offset+=token.consumedUnits;
                continue;
            }
            if(token.tag.getParamLength()!=2){result.status=MsbtStatus::InvalidPicture;return result;}
            std::uint16_t parameter=0;
            if(token.tag.getParam16(0,parameter)!=Status::Ok){result.status=MsbtStatus::InvalidPicture;return result;}
            if(capacity-result.written<6){result.status=MsbtStatus::Capacity;return result;}
            // Source outer Replace calls a recognized group handler twice at the
            // SAME destination before advancing by its second returned length.
            for(unsigned call=0;call<2;++call) {
                auto picture=parameter;
                if(static_cast<std::uint16_t>(parameter+0x30u)==0x5b) {
                    if(!query){result.status=MsbtStatus::MissingPlayerContext;return result;}
                    ++result.playerQueries;picture=query(user)?0x1c:0x12;
                }
                auto* dst=destination+result.written;
                dst[0]=0x0e;dst[1]=token.tag.getGroup();dst[2]=token.tag.getTag();dst[3]=2;dst[4]=picture;
                ++result.pictureCalls;
            }
            result.written+=5;offset+=token.consumedUnits;
        } else {
            if(token.code==0x1a){result.status=MsbtStatus::UnsupportedTag;return result;}
            if(capacity-result.written<2){result.status=MsbtStatus::Capacity;return result;}
            destination[result.written++]=token.code;++offset;
        }
    }
}
}
