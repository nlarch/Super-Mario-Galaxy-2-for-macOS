#include "/Users/nico/Library/Application Support/galaxy2-lab/claude-sauve/sauve/SauvegardeG2.hpp"
#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/System/GameDataHolder.cpp"
#include "NativeSourceDreamerMissStorage.hpp"
#include "Game/System/GameDataHolder.hpp"
#include "Game/System/GameDataGalaxyStorage.hpp"
#include "Game/System/GameDataPlayerStatus.hpp"
#include "Game/System/GameEventFlagChecker.hpp"
#include "Game/System/GameEventFlagStorage.hpp"
#include "Game/System/GameEventFlagTable.hpp"
#include "Game/System/GameEventValueChecker.hpp"
#include "Game/System/ScenarioProgressTestRun.hpp"
#include "Game/System/SpinDriverPathStorage.hpp"
#include "Game/System/StarPieceAlmsStorage.hpp"
#include "Game/System/UserFile.hpp"
#include "Game/Util/JMapInfo.hpp"
#include "Game/Util/MathUtil.hpp"
#include <cstdio>

extern const u8 StoryEventBCSV[];

namespace {
    const char cPictureBookChapterSuffix[] = "ABCDEFGHI";
}  // namespace

GameDataHolder::GameDataHolder(const UserFile* pUserFile)
    : mUserFile(pUserFile), mEventFlagChecker(), mEventValueChecker(), mPlayerStatus(), mAllGalaxyStorage(), mSpinDriverPathStorage(),
      mStarPieceAlmsStorage(), mMapInfo(), mScenarioProgressTestRun(), mChunkHolder() {
    mScenarioProgressTestRun = new ScenarioProgressTestRun(this);
    mAllGalaxyStorage = NativeOriginalStageComposition::createSourceDreamerGalaxyStorage(*this);
    mEventFlagChecker = new GameEventFlagChecker(this);
    mEventValueChecker = new GameEventValueChecker();
    mPlayerStatus = new GameDataPlayerStatus();
    mSpinDriverPathStorage = new SpinDriverPathStorage();
    mStarPieceAlmsStorage = new StarPieceAlmsStorage();

    mMapInfo = new JMapInfo();
    mMapInfo->attach(StoryEventBCSV);

    mChunkHolder = new BinaryDataChunkHolder(4096, 6);
    SauvegardeG2::brancher(this, mChunkHolder);

    resetAllData();

    snprintf(mName, sizeof(mName), "user1");
}

bool GameDataHolder::isDataMario() const {
    return true;
}

s32 GameDataHolder::getGalaxyNumCanOpen() const {
    s32 canOpen = 0;

    for (s32 idx = 0; idx < mAllGalaxyStorage->getGalaxyNum(); idx++) {
        GameDataSomeGalaxyStorage* pSomeGalaxyStorage = mAllGalaxyStorage->getGalaxyStorage(idx);

        if (canOnGameEventFlag(pSomeGalaxyStorage->mGalaxyName) && !isOnGameEventFlag(pSomeGalaxyStorage->mGalaxyName)) {
            canOpen++;
        }
    }

    return canOpen;
}

bool GameDataHolder::canOnGameEventFlag(const char* pFlagName) const {
    if (SauvegardeG2::indiceDrapeau(pFlagName) >= 0) return true;
    return mEventFlagChecker->canOn(pFlagName);
}

bool GameDataHolder::isOnGameEventFlag(const char* pFlagName) const {
    const int g2 = SauvegardeG2::indiceDrapeau(pFlagName);
    if (g2 >= 0) return SauvegardeG2::drapeau(this, g2);
    return mEventFlagChecker->isOn(pFlagName);
}

void GameDataHolder::tryOnGameEventFlag(const char* pFlagName) {
    const int g2 = SauvegardeG2::indiceDrapeau(pFlagName);
    if (g2 >= 0) { SauvegardeG2::poserDrapeau(this, g2, true); return; }
    mEventFlagChecker->tryOn(pFlagName);
}

s32 GameDataHolder::getGameEventValue(const char* pName) const {
    const int g2 = SauvegardeG2::indiceValeur(pName);
    if (g2 >= 0) return SauvegardeG2::valeur(this, g2);
    u16 value = mEventValueChecker->getValue(pName);

    return value;
}

void GameDataHolder::setGameEventValue(const char* pName, u16 value) {
    const int g2 = SauvegardeG2::indiceValeur(pName);
    if (g2 >= 0) { SauvegardeG2::poserValeur(this, g2, value); return; }
    mEventValueChecker->setValue(pName, value);
}

bool GameDataHolder::isOnGameEventValueForBit(const char* pName, int bit) const {
    u16 value = mEventValueChecker->getValue(pName);

    return value & 1 << bit;
}

void GameDataHolder::setGameEventValueForBit(const char* pName, int bit, bool reset) {
    u32 mask;
    u16 value = mEventValueChecker->getValue(pName);
    mask = 1 << bit;
    u16 result = value & ~mask;

    if (reset) {
        result = value | mask;
    }

    setGameEventValue(pName, result);
}

s32 GameDataHolder::getPictureBookChapterCanRead() const {
    s32 canRead = 0;

    for (u32 idx = 0; idx < sizeof(::cPictureBookChapterSuffix) - 1; idx++) {
        char name[32];
        snprintf(name, sizeof(name), "PictureBook%c", ::cPictureBookChapterSuffix[idx]);

        if (!isOnGameEventFlag(name)) {
            break;
        }

        canRead++;
    }

    return canRead;
}

s32 GameDataHolder::getPictureBookChapterAlreadyRead() const {
    return mEventValueChecker->getValue("\212\107\226\173\212\371\223\307\217\315");
}

void GameDataHolder::setPictureBookChapterAlreadyRead(int value) {
    setGameEventValue("\212\107\226\173\212\371\223\307\217\315", value);
}

void GameDataHolder::setRaceBestTime(const char* pName, u32 value) {
    char hiName[48];
    snprintf(hiName, sizeof(hiName), "%s/hi", pName);
    setGameEventValue(hiName, value >> 16);

    char loName[48];
    snprintf(loName, sizeof(loName), "%s/lo", pName);
    setGameEventValue(loName, value);
}

u32 GameDataHolder::getRaceBestTime(const char* pName) const {
    char hiName[48];
    snprintf(hiName, sizeof(hiName), "%s/hi", pName);
    u32 hiValue = mEventValueChecker->getValue(hiName);

    char loName[48];
    snprintf(loName, sizeof(loName), "%s/lo", pName);
    u32 loValue = mEventValueChecker->getValue(loName);

    return hiValue << 16 | loValue;
}

void GameDataHolder::addMissPoint(int points) {
    u32 value = mEventValueChecker->getValue("MissPointForLetter");
    u32 newValue = MR::clamp(value + points, 0l, 20l);

    setGameEventValue("MissPointForLetter", newValue);
}

void GameDataHolder::resetMissPoint() {
    setGameEventValue("MissPointForLetter", 0);
}

bool GameDataHolder::isPointCollectForLetter() const {
    return !(mEventValueChecker->getValue("MissPointForLetter") < 20);
}

void GameDataHolder::incPlayerMissNum() {
    s32 newValue = MR::clamp(getGameEventValue(SauvegardeG2::nomMorts()) + 1, 0, 9999);

    setGameEventValue(SauvegardeG2::nomMorts(), newValue);
}

s32 GameDataHolder::getPlayerMissNum() const {
    return MR::clamp(getGameEventValue(SauvegardeG2::nomMorts()), 0, 9999);
}

bool GameDataHolder::hasPowerStar(const char* pGalaxyName, s32 scenarioNum) const {
    return makeGalaxyScenarioAccessor(pGalaxyName, scenarioNum).hasPowerStar();
}

bool GameDataHolder::hasGrandStar(int index) const {
    char name[32];
    snprintf(name, sizeof(name), "SpecialStarGrand%1d", index);

    return isOnGameEventFlag(name);
}

void GameDataHolder::setPowerStar(const char* pGalaxyName, s32 scenarioNum, bool set) {
    makeGalaxyScenarioAccessor(pGalaxyName, scenarioNum).setPowerStarFlag(set);
}

s32 GameDataHolder::getPowerStarNumOwned(const char* pGalaxyName) const {
    return mAllGalaxyStorage->getPowerStarNumOwned(pGalaxyName);
}

s32 GameDataHolder::calcCurrentPowerStarNum() const {
    return mAllGalaxyStorage->calcCurrentPowerStarNum();
}

GameDataSomeScenarioAccessor GameDataHolder::makeGalaxyScenarioAccessor(const char* pGalaxyName, s32 scenarioNum) {
    return mAllGalaxyStorage->makeAccessor(pGalaxyName, scenarioNum);
}

GameDataSomeScenarioAccessor GameDataHolder::makeGalaxyScenarioAccessor(const char* pGalaxyName, s32 scenarioNum) const {
    return mAllGalaxyStorage->makeAccessor(pGalaxyName, scenarioNum);
}

bool GameDataHolder::isOnGalaxyScenarioFlagAlreadyVisited(const char* pGalaxyName, s32 scenarioNum) const {
    if (!mAllGalaxyStorage->isExistAccessor(pGalaxyName, scenarioNum)) {
        return true;
    }

    GameDataSomeScenarioAccessor accessor = makeGalaxyScenarioAccessor(pGalaxyName, scenarioNum);
    return accessor.isAlreadyVisited();
}

void GameDataHolder::onGalaxyScenarioFlagAlreadyVisited(const char* pGalaxyName, s32 scenarioNum) {
    if (mAllGalaxyStorage->isExistAccessor(pGalaxyName, scenarioNum)) {
        GameDataSomeScenarioAccessor accessor = makeGalaxyScenarioAccessor(pGalaxyName, scenarioNum);
        accessor.setFlagAlreadyVisited(true);
    }
}

bool GameDataHolder::isAppearGalaxy(const char* pGalaxyName) const {
    char name[64];
    snprintf(name, sizeof(name), "Appear%s", pGalaxyName);

    if (!GameEventFlagTable::isExist(name)) {
        return true;
    }

    return isOnGameEventFlag(name);
}

s32 GameDataHolder::getPlayerLeft() const {
    return mPlayerStatus->getPlayerLeft();
}

void GameDataHolder::addPlayerLeft(int num) {
    mPlayerStatus->addPlayerLeft(num);
}

bool GameDataHolder::isPlayerLeftSupply() const {
    return mPlayerStatus->isPlayerLeftSupply();
}

void GameDataHolder::offPlayerLeftSupply() {
    mPlayerStatus->offPlayerLeftSupply();
}

s32 GameDataHolder::getStockedStarPieceNum() const {
    return mPlayerStatus->mStockedStarPiece;
}

void GameDataHolder::addStockedStarPiece(int num) {
    mPlayerStatus->addStockedStarPiece(num);
}

s32 GameDataHolder::setupSpinDriverPathStorage(const char* pGalaxyName, int scenarioNo, int zoneId, int spinDriverId, f32* pDrawRange) {
    return mSpinDriverPathStorage->setup(pGalaxyName, scenarioNo, zoneId, spinDriverId, pDrawRange);
}

void GameDataHolder::updateSpinDriverPathStorage(const char* pGalaxyName, int scenarioNo, int spinDriverIndex, f32 drawRange) {
    mSpinDriverPathStorage->updateValue(pGalaxyName, scenarioNo, spinDriverIndex, drawRange);
}

s32 GameDataHolder::getStarPieceNumGivingToTicoSeed(int index) const {
    return mStarPieceAlmsStorage->getValue(index);
}

s32 GameDataHolder::getStarPieceNumMaxGivingToTicoSeed(int index) const {
    return mStarPieceAlmsStorage->getMaxValue(index);
}

void GameDataHolder::addStarPieceGivingToTicoSeed(int index, int value) {
    mStarPieceAlmsStorage->addValue(index, value);
}

bool GameDataHolder::isCompleteMarioAndLuigi() const {
    return mUserFile->isOnCompleteEndingMarioAndLuigi();
}

bool GameDataHolder::isPassedStoryEvent(const char* pEventName) const {
    JMapInfoIter iter = mMapInfo->findElement("name", pEventName, 0);

    u32 progress = 0;
    iter.getValue("progress", &progress);
    return progress <= mPlayerStatus->mStoryProgress;
}

void GameDataHolder::followStoryEventByName(const char* pEventName) {
    JMapInfoIter iter = mMapInfo->findElement("name", pEventName, 0);

    u32 progress = 0;
    iter.getValue("progress", &progress);
    mPlayerStatus->mStoryProgress = progress;
}

void GameDataHolder::resetAllData() {
    mAllGalaxyStorage->initializeData();
    mEventFlagChecker->reset();
    mEventValueChecker->initializeData();
    mPlayerStatus->initializeData();
    mSpinDriverPathStorage->initializeData();
    mStarPieceAlmsStorage->initializeData();
    SauvegardeG2::reinitialiser(this);
}

u32 GameDataHolder::makeFileBinary(u8* pData, u32 a2) {
    NativeOriginalStageComposition::requireSourceDreamerMissExportable(*this);
    return mChunkHolder->makeFileBinary(pData, a2);
}

bool GameDataHolder::loadFromFileBinary(const char* pName, const u8* pData, u32 dataSize) {
    NativeOriginalStageComposition::requireSourceDreamerMissImportSupported(*this);
    snprintf(mName, sizeof(mName), "%s", pName);
    return mChunkHolder->loadFromFileBinary(pData, dataSize);
}
