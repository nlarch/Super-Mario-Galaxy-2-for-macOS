#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/System/UserFile.cpp"
#include "NativeSourceDreamerMissStorage.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSequenceDirector.hpp"
#include "Game/System/SaveDataHandleSequence.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include <revolution/os.h>
#include "Game/System/UserFile.hpp"
#include "Game/System/ConfigDataHolder.hpp"
#include "Game/System/GameDataHolder.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include <RVLFaceLib.h>

#define USER_NAME_SIZE (RFL_NAME_LEN + 1)

namespace {
void requireDreamerFileBoundary(const UserFile& file,bool importing) {
    if (std::getenv("PETARI_V1")) return;
    if (!NativeOriginalStageComposition::requested()) return;
    const auto* system=SingletonHolder<GameSystem>::get();
    if (!system || !system->mSequenceDirector || !system->mSequenceDirector->mSaveDataHandleSequence)
        OSPanic(__FILE__,__LINE__,"Dreamer file boundary: actual save sequence missing");
    const auto& save=*system->mSequenceDirector->mSaveDataHandleSequence;
    if (save.mCurrentUserFile!=&file && save.mBackupUserFile!=&file)
        OSPanic(__FILE__,__LINE__,"Dreamer file boundary: foreign user file");
    if (!file.mGameDataHolder || file.mGameDataHolder->mUserFile!=&file)
        OSPanic(__FILE__,__LINE__,"Dreamer file boundary: actual file/holder identity");
    if (importing)
        NativeOriginalStageComposition::requireSourceDreamerMissImportSupported(*file.mGameDataHolder);
    else
        NativeOriginalStageComposition::requireSourceDreamerMissExportable(*file.mGameDataHolder);
}
}

UserFile::UserFile()
    : mGameDataHolder(nullptr), mConfigDataHolder(nullptr), mIsPlayerMario(true), mIsGameDataCorrupted(false), mIsConfigDataCorrupted(false),
      mUserName(nullptr) {
    mGameDataHolder = new GameDataHolder(this);
    mConfigDataHolder = new ConfigDataHolder();
    mUserName = new PetariChar16[USER_NAME_SIZE];

    MR::zeroMemory(mUserName, USER_NAME_SIZE * sizeof(PetariChar16));
}

bool UserFile::isCreated() const {
    return mConfigDataHolder->isCreated();
}

s32 UserFile::getPowerStarNum() const {
    return mGameDataHolder->calcCurrentPowerStarNum();
}

s32 UserFile::getStarPieceNum() const {
    return mGameDataHolder->getStockedStarPieceNum();
}

s32 UserFile::getPlayerMissNum() const {
    return mGameDataHolder->getPlayerMissNum();
}

bool UserFile::getMiiId(void* pMiiId) const {
    return mConfigDataHolder->getMiiId(pMiiId);
}

bool UserFile::getIconId(u32* pIconId) const {
    return mConfigDataHolder->getIconId(pIconId);
}

bool UserFile::isLastLoadedMario() const {
    return mConfigDataHolder->isLastLoadedMario();
}

bool UserFile::isOnCompleteEndingMarioAndLuigi() const {
    return mConfigDataHolder->isOnCompleteEndingMario() && mConfigDataHolder->isOnCompleteEndingLuigi();
}

OSTime UserFile::getLastModified() const {
    return mConfigDataHolder->getLastModified();
}

void UserFile::setCreated() {
    mConfigDataHolder->setIsCreated(true);
}

void UserFile::setMiiOrIconId(const void* pMiiId, const u32* pIconId) {
    mConfigDataHolder->setMiiOrIconId(pMiiId, pIconId);
}

void UserFile::setLastLoadedMario(bool lastLoadedMario) {
    mConfigDataHolder->setLastLoadedMario(lastLoadedMario);
}

void UserFile::onCompleteEndingCurrentPlayer() {
    if (mIsPlayerMario) {
        mConfigDataHolder->onCompleteEndingMario();
    } else {
        mConfigDataHolder->onCompleteEndingLuigi();
    }
}

void UserFile::updateLastModified() {
    mConfigDataHolder->updateLastModified();
}

void UserFile::setUserName(const PetariChar16* pUserName) {
    MR::copyMemory(mUserName, pUserName, USER_NAME_SIZE * sizeof(PetariChar16));
}

const char* UserFile::getGameDataName() const {
    return mGameDataHolder->mName;
}

void UserFile::makeGameDataBinary(u8* pBuffer, u32 size) const {
    requireDreamerFileBoundary(*this,false);
    mGameDataHolder->makeFileBinary(pBuffer, size);
}

void UserFile::loadFromGameDataBinary(const char* pName, const u8* pBuffer, u32 size) {
    requireDreamerFileBoundary(*this,true);
    mIsGameDataCorrupted = !mGameDataHolder->loadFromFileBinary(pName, pBuffer, size);
}

const char* UserFile::getConfigDataName() const {
    return mConfigDataHolder->mName;
}

void UserFile::makeConfigDataBinary(u8* pBuffer, u32 size) const {
    mConfigDataHolder->makeFileBinary(pBuffer, size);
}

void UserFile::loadFromConfigDataBinary(const char* pName, const u8* pBuffer, u32 size) {
    requireDreamerFileBoundary(*this,false);
    mIsConfigDataCorrupted = !mConfigDataHolder->loadFromFileBinary(pName, pBuffer, size);
}

void UserFile::resetAllData() {
    mGameDataHolder->resetAllData();
    mConfigDataHolder->resetAllData();

    mIsGameDataCorrupted = false;
    mIsConfigDataCorrupted = false;
}

bool UserFile::isViewNormalEnding() const {
    return mGameDataHolder->isOnGameEventFlag("ViewNormalEnding");
}

bool UserFile::isViewCompleteEnding() const {
    return mGameDataHolder->isOnGameEventFlag("ViewCompleteEnding");
}

bool UserFile::isPowerStarGetFinalChallengeGalaxy() const {
    if (std::getenv("PETARI_V1")) return false;
    return mGameDataHolder->isOnGameEventFlag("SpecialStarFinalChallenge");
}
