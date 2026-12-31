extern bool gV1SceneOrdinaire;
namespace NativeMarioFixture { bool v1HorsPremierNiveau(); }
class NameObj;
void diagExterminationChild(int,int,NameObj*);
#include <cstdlib>
#include <cstdio>
#include <cstring>
namespace MR { bool isEqualStageName(const char*); }
static bool diagSkipped(const char* name){
    if(std::getenv("PETARI_V1")&&name&&!MR::isEqualStageName("IslandFleetGalaxy")){
        static const char* const cVide[]={"DemoGroup"};
        for(const char* n:cVide)if(!std::strcmp(name,n)&&!(!std::strcmp(n,"DemoGroup")&&MR::isEqualStageName("PeachCastleGalaxy")))return true;
    }
    const char* list=std::getenv("PETARI_DIAG_SKIP");
    if(!list||!name)return false;
    const size_t length=std::strlen(name);
    for(const char* at=list;(at=std::strstr(at,name));at+=length)
        if((at==list||at[-1]==',')&&(at[length]==0||at[length]==','))return true;
    return false;
}
#include "NativeScenarioTakoboTransport.hpp"
#include "NativeScenarioTakoboProviderLedger.hpp"
#include "NativeStageCompositionInternal.hpp"
#include "NativeCompositionPlacedCoin.hpp"
#include <revolution/os.h>
#include "Game/Scene/PlacementInfoOrdered.hpp"
#include "Game/LiveActor/AllLiveActorGroup.hpp"
#include "Game/Map/PlanetMapCreator.hpp"
#include "Game/NameObj/ModelChangableObjFactory.hpp"
#include "Game/NameObj/NameObjFactory.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/MemoryUtil.hpp"
#include "Game/Util/SceneUtil.hpp"
#ifdef PETARI_NATIVE
#include <cstdio>
#include <cstdlib>
#include <cstring>
#endif

namespace {
#ifdef PETARI_NATIVE
    // PETARI_PLACEMENT_TRACE=Coin,StarPiece (or "all"): log each placed object of
    // those names with its world position, e.g. to check a level edit took effect
    // (native/MODS.md "Make a level edit"). Off: one cached getenv, nothing else.
    bool isTracedPlacement(const char* pName) {
        static const char* sNames = std::getenv("PETARI_PLACEMENT_TRACE");
        if (sNames == nullptr || sNames[0] == '\0') {
            return false;
        }

        if (std::strcmp(sNames, "all") == 0) {
            return true;
        }

        const size_t length = std::strlen(pName);
        for (const char* pPart = sNames; *pPart != '\0';) {
            const char* pEnd = std::strchr(pPart, ',');
            const size_t partLength = pEnd != nullptr ? static_cast< size_t >(pEnd - pPart) : std::strlen(pPart);
            if (partLength == length && std::strncmp(pPart, pName, length) == 0) {
                return true;
            }

            if (pEnd == nullptr) {
                break;
            }

            pPart = pEnd + 1;
        }

        return false;
    }
#endif

    CreationFuncPtr getCreator(const PlacementInfoOrdered::Identifier& rIdentifier) {
        if (rIdentifier.mShapeId != -1) {
            return MR::getModelChangableObjCreator(rIdentifier.mName);
        }

        return NameObjFactory::getCreator(rIdentifier.mName);
    }
}  // namespace

PlacementInfoOrdered::PlacementInfoOrdered(int count) : mIndexArray(), mIndexCount(), mSetArray(), mOrderedSetArray(), mCount(count) {
    mIndexArray = new Index[count];
    mSetArray = new SameIdSet[count];
    mOrderedSetArray = new SameIdSet*[count];
    MR::zeroMemory(mOrderedSetArray, count * sizeof(SameIdSet*));
}

void PlacementInfoOrdered::sort() {
    if (NativeOriginalStageComposition::requested()) NativeOriginalStageComposition::requireQueueEffect(*this,false);
    s32 count = getUsedArrayNum();
    for (s32 i = 0; i < count; i++) {
        SameIdSet* pSet = mOrderedSetArray[i];
        if (NameObjFactory::isPlayerArchiveLoaderObj(pSet->mName)) {
            pSet->mPriority = 0;
        } else {
            const JMapInfoIter& rIter = static_cast< Index* >(pSet->mList.mHead->mValue)->mInfoIter;
            bool fromDVD;
            if (pSet->mShapeId != -1) {
                fromDVD = MR::isReadResourceFromDVDAtModelChangableObj(pSet->mName, pSet->mShapeId);
            } else {
                fromDVD = NameObjFactory::isReadResourceFromDVD(pSet->mName, rIter);
            }

            pSet->mPriority = (fromDVD != false) + 1;
        }
    }

    s32 gap = 13;
    while (gap < count) {
        gap = gap * 3 + 1;
    }

    for (gap /= 9; gap > 0; gap /= 3) {
        for (s32 i = gap; i < count; i++) {
            SameIdSet* pSet = mOrderedSetArray[i];
            s32 j = i - gap;
            while (j >= 0 && *pSet < *mOrderedSetArray[j]) {
                mOrderedSetArray[j + gap] = mOrderedSetArray[j];
                j -= gap;
            }

            mOrderedSetArray[j + gap] = pSet;
        }
    }
}

void PlacementInfoOrdered::requestFileLoad() {
    if (NativeOriginalStageComposition::requested()) NativeOriginalStageComposition::requireQueueEffect(*this,false);
    s32 count = getUsedArrayNum();
    for (s32 i = 0; i < count; i++) {
        SameIdSet* pSet = getSameIdSet(i);
        if (::getCreator(*pSet) != nullptr) {
            if (pSet->mShapeId != -1) {
                MR::requestMountModelChangableObjArchives(pSet->mName, pSet->mShapeId);
            } else {
                for (MR::BothDirList< Index >::iterator iter = pSet->mList.begin(); !iter.isEnd(); iter++) {
                    NameObjFactory::requestMountObjectArchives(pSet->mName, iter->mInfoIter);
                }
            }
        }
    }
}

void PlacementInfoOrdered::initPlacement() {
    if (NativeOriginalStageComposition::requested()) NativeOriginalStageComposition::requireQueueEffect(*this,true);
    NameObj* pObj;
    SameIdSet* pSet;
    MR::BothDirPtrLink* link;

    MR::startInitLiveActorSystemInfo();
    if (::NativeMarioFixture::v1HorsPremierNiveau()) gV1SceneOrdinaire = true;

    s32 count = getUsedArrayNum();
    for (s32 i = 0; i < count; i++) {
        pSet = mOrderedSetArray[i];
        CreationFuncPtr creator = ::getCreator(*pSet);
        if (std::getenv("PETARI_DIAG_PLACEMENT")) {
            if (diagSkipped(pSet->mName)) { std::fprintf(stderr,"[diag-skip] %s\n",pSet->mName); creator=nullptr; }
            else if (!creator) std::fprintf(stderr,"[diag-nocreator] %s\n",pSet->mName);
        }
        if (std::getenv("PETARI_DIAG_PLACEMENT")) {
            for (MR::BothDirPtrLink* row = pSet->mList.mHead; row != nullptr; row = row->mNextLink) {
                const JMapInfoIter& it = static_cast< Index* >(row->mValue)->getInfoIter();
                s32 id=-1,a=-1,b=-1,ap=-1,aw=-1,dead=-1; TVec3f at(0.0f,0.0f,0.0f); MR::getJMapInfoTrans(it,&at);
                it.getValue<s32>("l_id",&id); it.getValue<s32>("SW_A",&a); it.getValue<s32>("SW_B",&b); it.getValue<s32>("SW_APPEAR",&ap); it.getValue<s32>("SW_AWAKE",&aw); it.getValue<s32>("SW_DEAD",&dead);
                std::fprintf(stderr,"[diag-sw] %s zone=%d id=%d a=%d b=%d appear=%d awake=%d dead=%d at=%.0f,%.0f,%.0f creator=%d\n",pSet->mName,int(MR::getPlacedZoneId(it)),id,a,b,ap,aw,dead,at.x,at.y,at.z,creator?1:0);
            }
        }
        if (creator != nullptr) {
            const char* pName = MR::getJapaneseObjectName(pSet->mName);
            for (link = pSet->mList.mHead; link != nullptr; link = link->mNextLink) {
                const JMapInfoIter& rIter = static_cast< Index* >(link->mValue)->getInfoIter();
                MR::setCurrentPlacementZoneId(MR::getPlacedZoneId(rIter));
                const bool placedCoin=NativeOriginalStageComposition::requested() && std::strcmp(pSet->mName,"Coin")==0;
                if (placedCoin) NativeCompositionPlacedCoin::beginPlacement(*this,rIter,pName);
                const bool scenarioTakobo=!std::getenv("PETARI_DIAG_PLACEMENT")&&NativeOriginalStageComposition::requested()&&
                    std::strcmp(pSet->mName,"Takobo")==0&&(rIter.mIndex==8||rIter.mIndex==27)&&
                    NativeOriginalStageComposition::sourceScenarioTakoboPlacement(rIter);
                if(scenarioTakobo)
                    pObj=NativeOriginalStageComposition::createSourceScenarioTakoboGuarded(pName,rIter,creator);
                else
                    pObj = creator(pName);
                if (!pObj && std::getenv("PETARI_DIAG_PLACEMENT")) { std::fprintf(stderr,"[diag-null] %s\n",pSet->mName); MR::clearCurrentPlacementZoneId(); continue; }
                MR::initLiveActorSystemInfo(rIter);
                if (std::getenv("PETARI_DIAG_PLACEMENT")) { std::fprintf(stderr,"[diag-init] %s\n",pSet->mName); std::fflush(stderr); }
                pObj->init(rIter);
                if (std::getenv("PETARI_DIAG_PLACEMENT")) { s32 diagParent=-1; if (rIter.getValue<s32>("GeneratorID",&diagParent) && diagParent>=0) diagExterminationChild(MR::getPlacedZoneId(rIter),diagParent,pObj); }
                if (std::getenv("PETARI_DIAG_PLACEMENT")) { TVec3f at(0.0f,0.0f,0.0f); MR::getJMapInfoTrans(rIter,&at); std::fprintf(stderr,"[diag-done] %s %.0f %.0f %.0f\n",pSet->mName,at.x,at.y,at.z); std::fflush(stderr); }
                if (placedCoin) NativeCompositionPlacedCoin::finishPlacement(*pObj);
                MR::initLiveActorSystemInfo(rIter);
#ifdef PETARI_NATIVE
                if (isTracedPlacement(pSet->mName)) {
                    TVec3f trans(0.0f, 0.0f, 0.0f);
                    MR::getJMapInfoTrans(rIter, &trans);
                    s32 linkId = -1;
                    rIter.getValue< s32 >("l_id", &linkId);
                    std::fprintf(stderr, "[placement] %s zone %d l_id %d at (%.1f, %.1f, %.1f)\n", pSet->mName,
                                 static_cast< int >(MR::getPlacedZoneId(rIter)), static_cast< int >(linkId), trans.x, trans.y, trans.z);
                }
#endif
                MR::clearCurrentPlacementZoneId();
            }
        }
    }
}

void PlacementInfoOrdered::insert(const Identifier& rIdentifier, const JMapInfoIter& rIter) {
    if (NativeOriginalStageComposition::requested() && (mCount<0 || mIndexCount>=static_cast<u32>(mCount)))
        OSPanic(__FILE__,__LINE__,"original composition native queue capacity exceeded before write: queue=%p count=%d used=%u",this,mCount,mIndexCount);
    SameIdSet* pSet = find(rIdentifier);
    if (pSet == nullptr) {
        pSet = createSameIdSet(rIdentifier);
    }

    pSet->mList.append(createIndex(rIter));
}

s32 PlacementInfoOrdered::getUsedArrayNum() const {
    s32 count = 0;
    s32 i = 0;
    while (i < mCount && mOrderedSetArray[i] != nullptr) {
        i++;
        count++;
    }

    return count;
}

PlacementInfoOrdered::SameIdSet* PlacementInfoOrdered::find(const Identifier& rIdentifier) const {
    s32 count = getUsedArrayNum();
    for (s32 i = 0; i < count; i++) {
        SameIdSet* pSet = mOrderedSetArray[i];
        if (pSet != nullptr && *pSet == rIdentifier) {
            return pSet;
        }
    }

    return nullptr;
}

PlacementInfoOrdered::SameIdSet* PlacementInfoOrdered::createSameIdSet(const Identifier& rIdentifier) {
    s32 index = getUsedArrayNum();
    SameIdSet* pSet = &mSetArray[index];
    mOrderedSetArray[index] = pSet;
    *static_cast< Identifier* >(pSet) = rIdentifier;
    return pSet;
}

PlacementInfoOrdered::Index* PlacementInfoOrdered::createIndex(const JMapInfoIter& rIter) {
    Index* pIndex = &mIndexArray[mIndexCount];
    mIndexCount++;
    pIndex->mInfoIter = rIter;
    return pIndex;
}

PlacementInfoOrdered::Index::Index() : MR::BothDirLink< Index >(this), mInfoIter() {
}

PlacementInfoOrdered::Index::~Index() {
}

PlacementInfoOrdered::SameIdSet::SameIdSet() : Identifier(), mList() {
}

PlacementInfoOrdered::SameIdSet::~SameIdSet() {
}

void PlacementInfoOrdered::attach(const JMapInfo* pInfo, PlacementInfoOrdered* pAfterScenario) {
    s32 count = pInfo->getNumEntries();
    for (s32 i = 0; i < count; i++) {
        JMapInfoIter iter(pInfo, i);
        const char* pName = "";
        MR::getObjectName(&pName, iter);
        s32 shapeId = -1;
        MR::getJMapInfoShapeIdWithInit(iter, &shapeId);
        Identifier identifier(pName, shapeId);
        if (pAfterScenario != nullptr && shapeId == -1 && PlanetMapCreatorFunction::isLoadArchiveAfterScenarioSelected(pName)) {
            pAfterScenario->insert(identifier, iter);
        } else {
            insert(identifier, iter);
        }
    }
}
