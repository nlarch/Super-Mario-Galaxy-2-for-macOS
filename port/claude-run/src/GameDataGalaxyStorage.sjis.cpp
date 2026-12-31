#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/hud-data-v29/GameDataGalaxyStorage.cpp"
#include "NativeSourceDreamerMissStorage.hpp"
#include "NativeSourceDreamerMissSuffix.hpp"
#include "NativeSourceDreamerMissSuffixPolicy.hpp"
#include "NativeSourceDreamerMissPolicy.hpp"
#include "NativeOriginalStageComposition.hpp"
#include "Game/System/GameSystem.hpp"
#include "Game/System/GameSystemSceneController.hpp"
#include "Game/System/GameSequenceDirector.hpp"
#include "Game/System/SaveDataHandleSequence.hpp"
#include "Game/System/UserFile.hpp"
#include "Game/Util/SingletonHolder.hpp"
#include <cstring>
#include "Game/System/GameDataGalaxyStorage.hpp"
#ifdef PETARI_NATIVE
#include "NativeHudData.hpp"
#include "NativeMarioFixture.hpp"
#include <revolution/os.h>
#endif
#include "Game/System/BinaryDataContentAccessor.hpp"
#include "Game/System/GalaxyStatusAccessor.hpp"
#include "Game/System/GameDataFunction.hpp"
#include "Game/System/GameDataHolder.hpp"
#include "Game/System/ScenarioDataParser.hpp"
#include "Game/Util/HashUtil.hpp"
#include "Game/Util/MathUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/StringUtil.hpp"

// Private save-owned G2 scenario-miss state. All native SomeGalaxyStorage objects
// and their NativeHudData::g2 fields remain the genuine existing allocations.
namespace {
void dreamerStorageRequire(bool valid, const char* reason) {
    if (!valid) OSPanic(__FILE__, __LINE__, "Dreamer source save boundary: %s", reason);
}
class SourceDreamerAllGalaxyStorage final : public GameDataAllGalaxyStorage {
public:
    struct ScenarioMissRecord {
        GameDataSomeGalaxyStorage* actual=nullptr;
        unsigned count=0;
        unsigned char* misses=nullptr;
    };
    explicit SourceDreamerAllGalaxyStorage(const GameDataHolder& holder)
        : GameDataAllGalaxyStorage(), mActualHolder(&holder), mThread(OSGetCurrentThread()),
          mRevision(0), mRecordCount(getGalaxyNum()), mRecords(nullptr), mSuffixReady(false) {
        dreamerStorageRequire(mThread && mRecordCount>0, "actual allocation thread/count");
        mRecords=new ScenarioMissRecord[mRecordCount];
        dreamerStorageRequire(mRecords,"typed scenario table allocation");
        for (int i=0;i<mRecordCount;++i) {
            auto& r=mRecords[i];
            r.actual=getGalaxyStorage(i);
            dreamerStorageRequire(r.actual && r.actual->mGalaxyName, "actual native stage storage");
            const auto accessor=MR::makeGalaxyStatusAccessor(r.actual->mGalaxyName);
            const int sourceCount=accessor.getPowerStarNum();
            dreamerStorageRequire(NativeSourceDreamerMissPolicy::validCount(sourceCount), "source u8 getPowerStarNum count");
            dreamerStorageRequire(r.actual->mPowerStarNum==sourceCount, "native actual storage count witness");
            r.count=static_cast<unsigned>(sourceCount);
            r.misses=new unsigned char[r.count];
            dreamerStorageRequire(r.misses,"typed per-scenario miss allocation");
            NativeSourceDreamerMissPolicy::reset(r.misses,r.count);
        }
        NativeSourceDreamerMissSuffixPolicy::reset(mSuffix);
        mSuffixReady=true;
    }
    void checkOwner(const GameDataHolder& holder) const {
        dreamerStorageRequire(mThread && mThread==OSGetCurrentThread(), "owner thread");
        dreamerStorageRequire(mActualHolder==&holder && holder.mAllGalaxyStorage==this, "actual Holder/all storage identity");
        dreamerStorageRequire(mRevision!=0 && mRecordCount==getGalaxyNum() && mRecords && mSuffixReady, "initialized file content identity");
        for(int i=0;i<mRecordCount;++i)
            dreamerStorageRequire(mRecords[i].actual==const_cast<SourceDreamerAllGalaxyStorage*>(this)->getGalaxyStorage(i),
                "actual storage member identity");
    }
    void initializeData() override {
        // Base construction never calls this override. The actual Holder reset
        // reaches it only after the derived constructor has finished.
        dreamerStorageRequire(mThread && mThread==OSGetCurrentThread() && mRecords && mRevision!=~0u,
            "reset owner/thread/revision before mutation");
        GameDataAllGalaxyStorage::initializeData();
        for (int i=0;i<mRecordCount;++i)
            NativeSourceDreamerMissPolicy::reset(mRecords[i].misses,mRecords[i].count);
        NativeSourceDreamerMissSuffixPolicy::reset(mSuffix);
        mSuffixReady=true;
        ++mRevision;
    }
    void requireExportable() const {
        checkOwner(*mActualHolder);
        dreamerStorageRequire(NativeSourceDreamerMissSuffixPolicy::exportable(mSuffix),
            "source Luigi save fields are not representable in legacy save/backup");
        for(int i=0;i<mRecordCount;++i) {
            const auto& r=mRecords[i];
            dreamerStorageRequire(NativeSourceDreamerMissPolicy::exportable(r.misses,r.count),
                "scenario miss is not representable in legacy binary save/backup");
            dreamerStorageRequire(static_cast<const NativeHudData::GalaxyStorage*>(r.actual)->g2.flags==0,
                "existing G2 galaxy flags are not representable in legacy binary save/backup");
        }
    }
    s32 serialize(u8* out,u32 size) const override {
        requireExportable();
        return GameDataAllGalaxyStorage::serialize(out,size);
    }
    s32 deserialize(const u8* d,u32 n) override {
        if (std::getenv("PETARI_V1")) return GameDataAllGalaxyStorage::deserialize(d,n);
        dreamerStorageRequire(false, "composition import needs a source-compatible save format");
        return 0;
    }
    void advanceSuffix() {
        checkOwner(*mActualHolder);
        NativeSourceDreamerMissSuffixPolicy::advance(mSuffix);
    }
    ScenarioMissRecord& record(const char* stage,int scenario) {
        dreamerStorageRequire(stage && *stage, "actual current stage key");
        ScenarioMissRecord* result=nullptr;
        for(int i=0;i<mRecordCount;++i) {
            auto& r=mRecords[i];
            if(std::strcmp(r.actual->mGalaxyName,stage)==0) {
                dreamerStorageRequire(result==nullptr,"unique actual stage key");
                result=&r;
            }
        }
        dreamerStorageRequire(result && NativeSourceDreamerMissPolicy::validScenario(result->count,scenario),
            "current scenario within source allocated count");
        return *result;
    }
private:
    const GameDataHolder* mActualHolder;
    OSThread* mThread;
    unsigned mRevision;
    int mRecordCount;
    ScenarioMissRecord* mRecords;
    NativeSourceDreamerMissSuffixPolicy::Fields mSuffix;
    bool mSuffixReady;
};
SaveDataHandleSequence& dreamerActualSaveSequence() {
    auto* system=SingletonHolder<GameSystem>::get();
    dreamerStorageRequire(system && system->mSequenceDirector && system->mSequenceDirector->mSaveDataHandleSequence,
        "actual native GameSystem save sequence");
    return *system->mSequenceDirector->mSaveDataHandleSequence;
}
SourceDreamerAllGalaxyStorage& dreamerActualStorage(const GameDataHolder& holder,bool currentOnly) {
    auto& save=dreamerActualSaveSequence();
    const UserFile* current=save.mCurrentUserFile;
    const UserFile* backup=save.mBackupUserFile;
    const bool actualCurrent=current && current->mGameDataHolder==&holder;
    const bool actualBackup=backup && backup->mGameDataHolder==&holder;
    dreamerStorageRequire(actualCurrent || (!currentOnly && actualBackup), "canonical current/backup holder before storage cast");
    dreamerStorageRequire(holder.mUserFile==(actualCurrent?current:backup) && holder.mAllGalaxyStorage,
        "canonical user file owns holder");
    // Both canonical UserFile holders are constructed at the same replaced
    // GameDataHolder call site. Exact composition allocates this genuine derived
    // native AllGalaxyStorage; no caller-provided pointer selects its type.
    auto& storage=*static_cast<SourceDreamerAllGalaxyStorage*>(holder.mAllGalaxyStorage);
    storage.checkOwner(holder);
    return storage;
}
SourceDreamerAllGalaxyStorage& dreamerCurrentStorage(const char* stage,int scenario) {
    NativeOriginalStageComposition::requireSourceDreamerMissScene();
    auto* system=SingletonHolder<GameSystem>::get();
    dreamerStorageRequire(system && system->mSceneController && stage && *stage, "actual controller stage/scenario");
    const auto& info=system->mSceneController->mCurrSceneControlInfo;
    dreamerStorageRequire(std::strcmp(info.mStage,stage)==0 && info.mScenarioNo==scenario,
        "actual current keys, not selected scenario or retained mutable buffer");
    auto& save=dreamerActualSaveSequence();
    dreamerStorageRequire(!save.isActive(),"counter effects during a native pending save/load are not admitted");
    dreamerStorageRequire(save.mCurrentUserFile && save.mCurrentUserFile->mGameDataHolder,"current native user/holder");
    auto& storage=dreamerActualStorage(*save.mCurrentUserFile->mGameDataHolder,true);
    (void)storage.record(stage,scenario);
    return storage;
}
}
namespace NativeOriginalStageComposition {
GameDataAllGalaxyStorage* createSourceDreamerGalaxyStorage(const GameDataHolder& holder) {
    if (!requested()) return new GameDataAllGalaxyStorage();
    dreamerStorageRequire(NativeMarioFixture::enabled(),"real fixture derived Some allocation before native base construction");
    return new SourceDreamerAllGalaxyStorage(holder);
}
void requireSourceDreamerScenarioMissStorage(const char* stage,int scenario) {
    dreamerStorageRequire(requested(),"source counter used outside exact composition");
    (void)dreamerCurrentStorage(stage,scenario);
}
void incrementSourceDreamerScenarioMiss(const char* stage,int scenario) {
    dreamerStorageRequire(requested(),"source counter used outside exact composition");
    auto& record=dreamerCurrentStorage(stage,scenario).record(stage,scenario);
    auto& miss=record.misses[static_cast<unsigned>(scenario-1)];
    miss=NativeSourceDreamerMissPolicy::increment(miss);
}
void requireSourceDreamerMissSuffixStorage() {
    requireSourceDreamerMissScene(); // Before controller/user/file durable-state borrows.
    auto* system=SingletonHolder<GameSystem>::get();
    dreamerStorageRequire(system && system->mSceneController,"actual suffix controller");
    const auto& key=system->mSceneController->mCurrSceneControlInfo;
    (void)dreamerCurrentStorage(key.mStage,key.mScenarioNo);
}
void advanceSourceDreamerMissSuffix() {
    requireSourceDreamerMissScene();
    auto* system=SingletonHolder<GameSystem>::get();
    dreamerStorageRequire(system && system->mSceneController,"actual suffix controller");
    const auto& key=system->mSceneController->mCurrSceneControlInfo;
    dreamerCurrentStorage(key.mStage,key.mScenarioNo).advanceSuffix();
}
void requireSourceDreamerMissExportable(const GameDataHolder& holder) {
    if (!requested()) return;
    if (std::getenv("PETARI_V1")) return;
    dreamerActualStorage(holder,false).requireExportable();
}
void requireSourceDreamerMissImportSupported(const GameDataHolder& holder) {
    if (!requested()) return;
    if (std::getenv("PETARI_V1")) return;
    (void)dreamerActualStorage(holder,false);
    dreamerStorageRequire(false,"source-compatible save import/restore is not admitted");
}
}

namespace {
    inline s32 writeU16(void* pData, u16 value) {
        *static_cast< u16* >(pData) = value;
        return sizeof(value);
    }
};  // namespace

bool GameDataSomeScenarioAccessor::hasPowerStar() const {
    if (mSomeGalaxyStorage == nullptr) return false;
    return mSomeGalaxyStorage->hasPowerStar(mScenarioNum - 1);
}

bool GameDataSomeScenarioAccessor::isAlreadyVisited() const {
    return mSomeGalaxyStorage->isAlreadyVisited(mScenarioNum - 1);
}

s32 GameDataSomeScenarioAccessor::getMaxCoinNum() const {
    return MR::clamp(mSomeGalaxyStorage->getMaxCoinNum(mScenarioNum - 1), 0, 999L);
}

void GameDataSomeScenarioAccessor::setPowerStarFlag(bool val) {
    setBitFlagAccordingToBool(&mSomeGalaxyStorage->mPowerStarOwnedFlags, val);
}

void GameDataSomeScenarioAccessor::setFlagAlreadyVisited(bool val) {
    setBitFlagAccordingToBool(&mSomeGalaxyStorage->mAlreadyVisitedFlags, val);
}

void GameDataSomeScenarioAccessor::updateMaxCoinNum(int coinNum) {
    if (getMaxCoinNum() < coinNum) {
        s32 scenarioNo = mScenarioNum - 1;
        u16 maxCoins = MR::clamp(coinNum, 0, 999L);
        mSomeGalaxyStorage->setMaxCoinNum(scenarioNo, maxCoins);
    }
}

void GameDataSomeScenarioAccessor::setBitFlagAccordingToBool(u8* pFlags, bool val) {
    if (val) {
        *pFlags |= (1 << (mScenarioNum - 1));
    } else {
        *pFlags &= ~(1 << (mScenarioNum - 1));
    }
}

GameDataSomeGalaxyStorage::GameDataSomeGalaxyStorage(const GalaxyStatusAccessor& rAccessor) {
    mGalaxyName = rAccessor.getName();
    mPowerStarNum = rAccessor.getPowerStarNum();
    resetAllData();
}

void GameDataSomeGalaxyStorage::resetAllData() {
    mPowerStarOwnedFlags = 0b00000000;
    mAlreadyVisitedFlags = 0b00000000;
    _A = 0;
    _B = 0;

    for (s32 idx = 0; idx < 8; idx++) {
        mMaxCoinNum[idx] = 0;
    }
}

s32 GameDataSomeGalaxyStorage::getPowerStarNumOwned() const {
    s32 numOwned = 0;
    for (s32 scenarioNo = 1; scenarioNo <= mPowerStarNum; scenarioNo++) {
        if (hasPowerStar(scenarioNo - 1)) {
            numOwned++;
        }
    }
    return numOwned;
}

s32 GameDataSomeGalaxyStorage::deserialize(const BinaryDataContentAccessor& rAccessor, const u8* pData) {
#ifdef PETARI_NATIVE
    if (NativeMarioFixture::enabled() && !std::getenv("PETARI_V1"))
        OSPanic(__FILE__,__LINE__,"native G2 HUD fresh-save profile refuses legacy galaxy import without G2 flags");
#endif
    u8* powerStarFlags = (u8*)rAccessor.getPointer("mPowerStarFlag", (u8*)pData);
    if (powerStarFlags != nullptr) {
        mPowerStarOwnedFlags = *powerStarFlags;
    } else {
        mPowerStarOwnedFlags = 0b00000000;
    }

    u8* firstPlayFlags = (u8*)rAccessor.getPointer("mFirstPlayFlag", (u8*)pData);
    if (firstPlayFlags != nullptr) {
        mAlreadyVisitedFlags = *firstPlayFlags;
    } else {
        mAlreadyVisitedFlags = 0b00000000;
    }

    u16* maxCoinNums = (u16*)rAccessor.getPointer("mMaxCoinNum", (u8*)pData);
    for (s32 idx = 0; idx < 8; idx++) {
        if (maxCoinNums != nullptr) {
            mMaxCoinNum[idx] = maxCoinNums[idx];
        } else {
            mMaxCoinNum[idx] = 0;
        }
    }

    if (powerStarFlags == nullptr || firstPlayFlags == nullptr || maxCoinNums == nullptr) {
        return 1;
    }

    return 0;
}

GameDataAllGalaxyStorage::GameDataAllGalaxyStorage() : mHeaderSerializer(nullptr) {
    mHeaderSerializer = new BinaryDataContentHeaderSerializer(new u8[32], 32);
    mSomeGalaxyStorages.init(64);

    ScenarioDataIter iter = MR::makeBeginScenarioDataIter();
    while (!iter.isEnd()) {
        GalaxyStatusAccessor accessor = iter.makeAccessor();
        if (accessor.getPowerStarNum() != 0) {
#ifdef PETARI_NATIVE
            if (NativeMarioFixture::enabled())
                mSomeGalaxyStorages.push_back(new NativeHudData::GalaxyStorage(accessor));
            else
#endif
                mSomeGalaxyStorages.push_back(new GameDataSomeGalaxyStorage(accessor));
        }
        iter.goNext();
    }
    initHeaderSerializer();
}

bool GameDataAllGalaxyStorage::isExistAccessor(const char* pGalaxyName, int scenarioNum) const {
    if (findIndex(pGalaxyName) < 0) {
        return false;
    }

    GalaxyStatusAccessor accessor = MR::makeGalaxyStatusAccessor(pGalaxyName);
    if (scenarioNum >= 1 && scenarioNum <= accessor.getScenarioNum()) {
        return true;
    }

    return false;
}

GameDataSomeScenarioAccessor GameDataAllGalaxyStorage::makeAccessor(const char* pGalaxyName, int scenarioNum) const {
    if (std::getenv("PETARI_V1") && findIndex(pGalaxyName) < 0) return GameDataSomeScenarioAccessor(nullptr, scenarioNum);
    return GameDataSomeScenarioAccessor(mSomeGalaxyStorages[findIndex(pGalaxyName)], scenarioNum);
}

s32 GameDataAllGalaxyStorage::calcCurrentPowerStarNum() const {
    s32 powerStarNum = 0;
    for (s32 idx = 0; idx < getGalaxyNum(); idx++) {
        powerStarNum += mSomeGalaxyStorages[idx]->getPowerStarNumOwned();
    }
    return powerStarNum;
}

s32 GameDataAllGalaxyStorage::getPowerStarNumOwned(const char* pGalaxyName) const {
    return mSomeGalaxyStorages[findIndex(pGalaxyName)]->getPowerStarNumOwned();
}

s32 GameDataAllGalaxyStorage::getGalaxyNum() const {
    return mSomeGalaxyStorages.size();
}

GameDataSomeGalaxyStorage* GameDataAllGalaxyStorage::getGalaxyStorage(int index) {
    return mSomeGalaxyStorages[index];
}

u32 GameDataAllGalaxyStorage::makeHeaderHashCode() const {
    return 0xBF0640EE;
}

u32 GameDataAllGalaxyStorage::getSignature() const {
    return 'GALA';
}

s32 GameDataAllGalaxyStorage::deserialize(const u8* pData, u32 dataSize) {
#ifdef PETARI_NATIVE
    if (NativeMarioFixture::enabled() && !std::getenv("PETARI_V1"))
        OSPanic(__FILE__,__LINE__,"native G2 HUD fresh-save profile refuses legacy galaxy import before header read");
#endif
    s32 attributeNum = *(u16*)(pData + 0);
    const char* name;
    BinaryDataContentAccessor accessor((u8*)(pData + 2));
    u32 readOffset = accessor.getHeaderSize() + 2;

    bool readError = false;

    for (s32 idx = 0; idx < attributeNum; idx++) {
        name = "mGalaxyName";
        u8* ptr = (u8*)(pData + readOffset);
        s32 galaxyIndex = findIndex(*(u16*)accessor.getPointer(name, ptr));
        if (galaxyIndex >= 0) {
            switch (mSomeGalaxyStorages[galaxyIndex]->deserialize(accessor, ptr)) {
            case 0:
                break;
            case 1:
                readError = true;
                break;
            default:
                break;
            }
        } else {
            readError = true;
        }
        readOffset += accessor.getDataSize();
    }

    if (readError) {
        return 1;
    }

    return 0;
}

void GameDataAllGalaxyStorage::initializeData() {
    for (s32 idx = 0; idx < getGalaxyNum(); idx++) {
        getGalaxyStorage(idx)->resetAllData();
#ifdef PETARI_NATIVE
        if (NativeMarioFixture::enabled())
            static_cast<NativeHudData::GalaxyStorage*>(getGalaxyStorage(idx))->g2.reset();
#endif
    }
}

void GameDataAllGalaxyStorage::initHeaderSerializer() {
    mHeaderSerializer->addAttribute("mGalaxyName", sizeof(u16));
    mHeaderSerializer->addAttribute("mPowerStarFlag", sizeof(u8));
    mHeaderSerializer->addAttribute("mFirstPlayFlag", sizeof(u8));
    mHeaderSerializer->addAttribute("mMaxCoinNum", sizeof(u16) * 8);
    mHeaderSerializer->flush();
}

s32 GameDataAllGalaxyStorage::findIndex(const char* pGalaxyName) const {
    for (s32 idx = 0; idx < getGalaxyNum(); idx++) {
        if (MR::isEqualString(pGalaxyName, mSomeGalaxyStorages[idx]->mGalaxyName)) {
            return idx;
        }
    }
    return -1;
}

s32 GameDataAllGalaxyStorage::findIndex(u16 galaxyNameHash) const {
    for (s32 idx = 0; idx < getGalaxyNum(); idx++) {
        if ((u16)MR::getHashCode(mSomeGalaxyStorages[idx]->mGalaxyName) == galaxyNameHash) {
            return idx;
        }
    }
    return -1;
}

void GameDataSomeGalaxyStorage::serialize(const BinaryDataContentAccessor& rAccessor, u8* pData) const {
#ifdef PETARI_NATIVE
    if (NativeMarioFixture::enabled() && static_cast<const NativeHudData::GalaxyStorage*>(this)->g2.flags!=0)
        OSPanic(__FILE__,__LINE__,"native G2 galaxy flags cannot be exported through the legacy G1 serializer");
#endif
    u8* powerStarFlags = (u8*)rAccessor.getPointer("mPowerStarFlag", pData);
    *powerStarFlags = mPowerStarOwnedFlags;

    u8* firstPlayFlags = (u8*)rAccessor.getPointer("mFirstPlayFlag", pData);
    *firstPlayFlags = mAlreadyVisitedFlags;

    u16* maxCoinNums = (u16*)rAccessor.getPointer("mMaxCoinNum", pData);
    for (s32 idx = 0; idx < 8; idx++) {
        maxCoinNums[idx] = mMaxCoinNum[idx];
    }
}

s32 GameDataAllGalaxyStorage::serialize(u8* pData, u32 dataSize) const {
#ifdef PETARI_NATIVE
    if (NativeMarioFixture::enabled()) {
        for (s32 i=0;i<getGalaxyNum();++i)
            if (static_cast<const NativeHudData::GalaxyStorage*>(mSomeGalaxyStorages[i])->g2.flags!=0)
                OSPanic(__FILE__,__LINE__,"native G2 galaxy flags cannot be exported through the legacy G1 serializer");
    }
#endif
    // https://decomp.me/scratch/NCESx

    const char* name;
    s32 writeOffset = 0;
    writeOffset += ::writeU16(pData + writeOffset, getGalaxyNum());
    name = reinterpret_cast< const char* >(getSerializer()->getBuffer());
    MR::copyMemory(pData + writeOffset, name, getSerializer()->getHeaderSize());
    writeOffset += getSerializer()->getHeaderSize();

    BinaryDataContentAccessor accessor(static_cast< u8* >(getSerializer()->getBuffer()));
    for (s32 idx = 0; idx < getGalaxyNum(); idx++) {
        GameDataSomeGalaxyStorage* storage = mSomeGalaxyStorages[idx];
        name = "mGalaxyName";
        u8* record = pData + writeOffset;
        void* writePtr = accessor.getPointer(name, record);
        ::writeU16(writePtr, MR::getHashCode(storage->mGalaxyName));
        storage->serialize(accessor, record);
        writeOffset += getSerializer()->getDataSize();
    }

    return writeOffset;
}
