#include "/Users/nico/Library/Application Support/galaxy2-lab/claude-sauve/sauve/SauvegardeG2.hpp"
#include "Game/Util/HashUtil.hpp"
#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/System/SysConfigFile.cpp"
#include "Game/System/SysConfigFile.hpp"
#include "Game/System/BinaryDataContentAccessor.hpp"
#include "Game/Util/MemoryUtil.hpp"

SysConfigChunk::SysConfigChunk() : mHeaderSerializer(nullptr) {
    initHeaderSerializer();
    initializeData();
}

u32 SysConfigChunk::makeHeaderHashCode() const {
    return 0x3;
}

u32 SysConfigChunk::getSignature() const {
    return 'SYSC';
}

namespace {
    // Champs G2 du bloc SYSC : tout est conserve a l'octet ; le temps annonce G1 n'existe pas dans le fichier.
    struct { u8 pal60; u16 banque, banqueMax; u8 vies; u16 hachage; } gSysG2;
    const struct { const char* nom; u16 o; } cSys[] = {{"mIsEncouragePal60", 0}, {"mTimeSent", 1}, {"mSentBytes", 9}, {"mBankStarPieceNum", 13},
                                                      {"mBankStarPieceMax", 15}, {"mGiftedPlayerLeft", 17}, {"mGiftedFileNameHash", 18}};
    const u8* champSys(const u8* p, const char* nom) {
        for (u32 i = 0, n = SauvegardeG2::lu16(p); i < n; i++)
            if (SauvegardeG2::lu16(p + 4 + i * 4) == u16(MR::getHashCode(nom))) return p + 4 + n * 4 + SauvegardeG2::lu16(p + 6 + i * 4);
        return nullptr;
    }
}
s32 SysConfigChunk::deserialize(const u8* pBuffer, u32 size) {
    const u8* q;
    gSysG2.pal60 = (q = champSys(pBuffer, "mIsEncouragePal60")) ? *q : 0;
    mTimeSent = (q = champSys(pBuffer, "mTimeSent")) ? OSTime(SauvegardeG2::lu64(q)) : 0;
    mSentBytes = (q = champSys(pBuffer, "mSentBytes")) ? SauvegardeG2::lu32(q) : 0;
    gSysG2.banque = (q = champSys(pBuffer, "mBankStarPieceNum")) ? SauvegardeG2::lu16(q) : 0;
    gSysG2.banqueMax = (q = champSys(pBuffer, "mBankStarPieceMax")) ? SauvegardeG2::lu16(q) : 0;
    gSysG2.vies = (q = champSys(pBuffer, "mGiftedPlayerLeft")) ? *q : 0;
    gSysG2.hachage = (q = champSys(pBuffer, "mGiftedFileNameHash")) ? SauvegardeG2::lu16(q) : 1;
    return 4 + SauvegardeG2::lu16(pBuffer) * 4 + SauvegardeG2::lu16(pBuffer + 2) <= size ? 0 : 3;
}

void SysConfigChunk::initializeData() {
    mTimeAnnounced = 0;
    mTimeSent = 0;
    mSentBytes = 0;
}

void SysConfigChunk::initHeaderSerializer() {
}

SysConfigFile::SysConfigFile() : mChunk(nullptr), mChunkHolder(nullptr) {
    mChunkHolder = new BinaryDataChunkHolder(0x3000, 8);
    mChunk = new SysConfigChunk();

    mChunkHolder->addChunk(mChunk);
}

OSTime SysConfigFile::getTimeAnnounced() {
    return mChunk->mTimeAnnounced;
}

void SysConfigFile::updateTimeAnnounced() {
    SysConfigChunk* pChunk = mChunk;

    pChunk->mTimeAnnounced = OSGetTime();
}

OSTime SysConfigFile::getTimeSent() {
    return mChunk->mTimeSent;
}

void SysConfigFile::setTimeSent(OSTime timeSent) {
    mChunk->mTimeSent = timeSent;
}

u32 SysConfigFile::getSentBytes() {
    return mChunk->mSentBytes;
}

void SysConfigFile::setSentBytes(u32 sentBytes) {
    mChunk->mSentBytes = sentBytes;
}

void SysConfigFile::makeDataBinary(u8* pBuffer, u32 size) const {
    mChunkHolder->makeFileBinary(pBuffer, size);
}

void SysConfigFile::loadFromDataBinary(const u8* pBuffer, u32 size) {
    mChunkHolder->loadFromFileBinary(pBuffer, size);
}

s32 SysConfigChunk::serialize(u8* pBuffer, u32 size) const {
    const int n = sizeof(cSys) / sizeof(cSys[0]);
    SauvegardeG2::ecrit16(pBuffer, n);
    SauvegardeG2::ecrit16(pBuffer + 2, 20);
    for (int i = 0; i < n; i++) {
        SauvegardeG2::ecrit16(pBuffer + 4 + i * 4, u16(MR::getHashCode(cSys[i].nom)));
        SauvegardeG2::ecrit16(pBuffer + 6 + i * 4, cSys[i].o);
    }
    u8* d = pBuffer + 4 + n * 4;
    d[0] = gSysG2.pal60;
    SauvegardeG2::ecrit64(d + 1, u64(mTimeSent));
    SauvegardeG2::ecrit32(d + 9, mSentBytes);
    SauvegardeG2::ecrit16(d + 13, gSysG2.banque);
    SauvegardeG2::ecrit16(d + 15, gSysG2.banqueMax);
    d[17] = gSysG2.vies;
    SauvegardeG2::ecrit16(d + 18, gSysG2.hachage);
    return 4 + n * 4 + 20;
}
