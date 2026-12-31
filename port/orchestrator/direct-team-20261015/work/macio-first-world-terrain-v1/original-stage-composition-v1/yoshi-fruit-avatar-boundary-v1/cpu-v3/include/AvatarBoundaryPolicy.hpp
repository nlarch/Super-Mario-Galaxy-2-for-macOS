#pragma once
#include "NativeCompositionAvatarBoundary.hpp"
#include <CommonCrypto/CommonDigest.h>
#include <cstring>
namespace NativeCompositionAvatarBoundary::Policy {
inline bool payloadSizeSafe(int bytes) {return bytes>=16&&bytes<=8*1024*1024;}
inline bool sameToken(const Token& a,const Token& b) {
    return a.initializer&&a.generation&&a.messages.owner&&a.messages.epoch&&a.actor&&
        a.initializer==b.initializer&&a.generation==b.generation&&a.messages.owner==b.messages.owner&&
        a.messages.epoch==b.messages.epoch&&a.actor==b.actor;
}
inline bool digestMatches(const void* payload,int bytes,const unsigned char expected[32]) {
    if(!payload||!expected||!payloadSizeSafe(bytes))return false;
    CC_SHA256_CTX context;
    unsigned char actual[CC_SHA256_DIGEST_LENGTH];
    return CC_SHA256_Init(&context)==1&&
        CC_SHA256_Update(&context,payload,static_cast<CC_LONG>(bytes))==1&&
        CC_SHA256_Final(actual,&context)==1&&std::memcmp(actual,expected,32)==0;
}
}
