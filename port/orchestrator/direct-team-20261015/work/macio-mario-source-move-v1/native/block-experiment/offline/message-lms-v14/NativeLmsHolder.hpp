#pragma once
#include <cstdint>
#include "LMSMessage.hpp"
#include "MessageTags.hpp"
class JKRArchive;
class TalkMessageInfo;
// Native holder implementation owns contexts, borrows mounted archive bytes.
struct NativeLmsFile {
    galaxy2::lms::Message message;
    const char* archiveName=nullptr;
    const char* fileName=nullptr;
    const void* flowBytes=nullptr;
    uint32_t flowSize=0; // Presence preserved; never represented as parsed MSBF.
};
