#pragma once
#include "MessageTextBridge.hpp"
#include <revolution/os.h>
namespace PetariNative {
inline bool msbtSuffix(const void* pointer, galaxy2::message::Text& text) {
    return pointer && resolveMessageText(static_cast<const std::uint16_t*>(pointer),text)
        && text.format == galaxy2::message::Format::MsbtHost;
}
// The captured Replace loop admits literals and lazy NEXT before any handler.
// No G1 dispatch table is used for a G2 group: that is an explicit boundary.
template<class Unit> bool replaceMsbtLiterals(Unit* destination,const void* source,std::size_t& written) {
    using namespace galaxy2::message;
    Text text{};
    if (!msbtSuffix(source,text)) return false;
    std::size_t offset=0;
    while(true) {
        bool next;
        auto status=isNextTag(text,offset,next);
        if(status!=Status::Ok)
            OSPanic(__FILE__,__LINE__,"MSBT Replace NEXT read failed at %zu: %s",offset,statusName(status));
        if(next) { destination[offset]=0;written=offset;return true; }
        Token token;status=readToken(text,offset,token);
        if(status==Status::Terminator) { destination[offset]=0;written=offset;return true; }
        if(status!=Status::Ok)
            OSPanic(__FILE__,__LINE__,"MSBT Replace token read failed at %zu: %s",offset,statusName(status));
        if(token.kind==TokenKind::Tag)
            OSPanic(__FILE__,__LINE__,"MSBT Replace handler not ported: group=%u tag=%u at %zu",unsigned(token.tag.getGroup()),unsigned(token.tag.getTag()),offset);
        if(token.code==0x1a)
            OSPanic(__FILE__,__LINE__,"MSBT literal 0x1A cannot enter legacy BMG output");
        destination[offset]=static_cast<Unit>(token.code);
        ++offset;
    }
}
inline bool rejectMsbtSemanticTags(const void* source,const char* consumer) {
    using namespace galaxy2::message;
    Text text{};if(!msbtSuffix(source,text))return false;
    std::size_t offset=0;
    while(true) {
        Token token;const auto status=readToken(text,offset,token);
        if(status==Status::Terminator)return true;
        if(status!=Status::Ok)
            OSPanic(__FILE__,__LINE__,"MSBT %s token failed at %zu: %s",consumer,offset,statusName(status));
        if(token.kind==TokenKind::Tag)
            OSPanic(__FILE__,__LINE__,"MSBT %s handler not ported: group=%u tag=%u",consumer,unsigned(token.tag.getGroup()),unsigned(token.tag.getTag()));
        if(token.code==0x1a) OSPanic(__FILE__,__LINE__,"MSBT %s literal0x1A cannot enter legacy BMG consumer",consumer);
        ++offset;
    }
}
}
