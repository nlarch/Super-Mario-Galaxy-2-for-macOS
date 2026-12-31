#include <cstdio>
#include <cstring>
void v1LivreTexteDemo(bool);
void v1LivreTexteDemoDuree(long);
void v1LivreAttentePause();
class LiveActor; class NameObj; namespace MR { void requestMovementOff(NameObj*); void requestMovementOn(LiveActor*); }
namespace DemoFunction { int getDemoPartTotalStepFunction(const char*); const char* v1PartieCourante(); }
#include <cstdlib>
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/Demo/DemoActionKeeper.cpp"
#include "Game/Demo/DemoActionKeeper.hpp"
#include "Game/Demo/DemoExecutor.hpp"
#include "Game/Demo/DemoFunction.hpp"
#include "Game/Demo/DemoTalkAnimCtrl.hpp"
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/NPC/TalkMessageCtrl.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/StringUtil.hpp"
#include "Game/Util/TalkUtil.hpp"

// done due to inlining
template const bool JMapInfo::getValue< s32 >(int, const char*, s32*) const;
template const bool JMapInfo::getValue< const char* >(int, const char*, const char**) const;

namespace {
    TalkMessageCtrl* findTalkMessageCtrl(LiveActor* pActor) {
        DemoExecutor* executor = DemoFunction::findDemoExecutorActive(pActor);
        if (executor != nullptr) {
            return executor->findTalkMessageCtrl(pActor);
        }

        return nullptr;
    }

    void setTalkAnimCtrlInterpole(LiveActor* pActor, s32 interpole) {
        DemoExecutor* executor = DemoFunction::findDemoExecutorActive(pActor);
        if (executor == nullptr) { std::fprintf(stderr, "[v1-demo] interpolation : aucun groupe actif pour %s\n", pActor ? pActor->mName : "?"); return; }
        for (s32 i = 0; i < executor->mTalkAnimCtrl.size(); i++) {
            executor->mTalkAnimCtrl[i]->_38 = interpole;
        }
    }
};  // namespace

DemoActionInfo::DemoActionInfo() {
    mPartName = nullptr;
    mCastName = nullptr;
    mCastID = -1;
    mActionType = 0;
    mPosName = nullptr;
    mAnimName = nullptr;
    _18 = 128;
    mCastCount = 0;
    mCastList = nullptr;
    mFunctors = nullptr;
    mNerves = nullptr;
    _2C = 0;
    mCastList = new LiveActor*[128];
    mFunctors = new MR::FunctorBase*[_18];
    mNerves = new const Nerve*[_18];
    for (s32 i = 0; i < _18; i++) {
        mCastList[i] = nullptr;
        mFunctors[i] = nullptr;
        mNerves[i] = nullptr;
    }
}

void DemoActionInfo::registerCast(LiveActor* pActor) {
    mCastList[mCastCount] = pActor;
    mCastCount++;
}

void DemoActionInfo::registerFunctor(const LiveActor* pActor, const MR::FunctorBase& rFunctor) {
    for (s32 i = 0; i < mCastCount; i++) {
        if (mCastList[i] == pActor) {
            mFunctors[i] = rFunctor.clone(nullptr);
            return;
        }
    }
}

void DemoActionInfo::registerNerve(const LiveActor* pActor, const Nerve* pNerve) {
    for (s32 i = 0; i < mCastCount; i++) {
        if (mCastList[i] == pActor) {
            mNerves[i] = pNerve;
            return;
        }
    }
}

void DemoActionInfo::executeActionFirst() const {
    if (mCastCount > 0) {
        ::setTalkAnimCtrlInterpole(mCastList[0], 0);
    }

    // Livre (nom SJIS ci-dessous) : aucun enregistrement trouve dans le DOL ; actions 16 a 19 sans acteur.
    if (mCastCount == 0 && mActionType >= 16 && mActionType <= 19 && mCastName && !std::strcmp(mCastName, "\227\126\202\327\202\351\212\107\226\173")) {
        std::fprintf(stderr, "[v1-demo] action %d sur le livre (partie %s)\n", int(mActionType), mPartName ? mPartName : "?");
        if (mActionType == 16) v1LivreTexteDemo(true);
        else if (mActionType == 17) v1LivreTexteDemo(false);
        else if (mActionType == 18) { const char* partie = DemoFunction::v1PartieCourante();
            v1LivreTexteDemoDuree(MR::isNullOrEmptyString(partie) ? -1 : DemoFunction::getDemoPartTotalStepFunction(partie)); }
        else v1LivreAttentePause();
    }
    LiveActor* actor;
    for (s32 i = 0; i < mCastCount; i++) {
        actor = mCastList[i];
        std::fprintf(stderr, "[v1-demo] action %d sur %s (partie %s)\n", int(mActionType), actor->mName, mPartName ? mPartName : "?");
        switch (mActionType) {
        case 1: actor->appear(); break;
        case 2: actor->kill(); break;
        case 3: if (mFunctors[i]) mFunctors[i]->operator()(); else std::fprintf(stderr, "[v1-demo] foncteur absent pour %s\n", actor->mName); break;
        case 4: if (mNerves[i]) actor->setNerve(mNerves[i]); else std::fprintf(stderr, "[v1-demo] nerf absent pour %s\n", actor->mName); break;
        case 5: MR::onSwitchA(actor); break;
        case 6: MR::onSwitchB(actor); break;
        case 7: MR::showModel(actor); break;
        case 8: MR::hideModel(actor); break;
        case 9: MR::tryTalkTimeKeepDemoMarioPuppetable(::findTalkMessageCtrl(actor)); break;
        case 10: case 11: MR::tryTalkTimeKeepDemoWithoutPauseMarioPuppetable(::findTalkMessageCtrl(actor)); break;
        case 12: MR::offSwitchA(actor); break;
        case 13: MR::offSwitchB(actor); break;
        case 14: MR::requestMovementOff(actor); break;
        case 15: MR::requestMovementOn(actor); break;
        case 16: v1LivreTexteDemo(true); break;
        case 17: v1LivreTexteDemo(false); break;
        case 18: { const char* partie = DemoFunction::v1PartieCourante();
                   v1LivreTexteDemoDuree(MR::isNullOrEmptyString(partie) ? -1 : DemoFunction::getDemoPartTotalStepFunction(partie)); } break;
        case 19: v1LivreAttentePause(); break;
        default: break;
        }
        if (true) {} else if (mActionType == 2) {
            mFunctors[i]->operator()();
        } else if (mActionType == 3) {
            actor->setNerve(mNerves[i]);
        } else if (mActionType == 0) {
            actor->appear();
        } else if (mActionType == 1) {
            actor->kill();
        } else if (mActionType == 4) {
            MR::onSwitchA(actor);
        } else if (mActionType == 5) {
            MR::onSwitchB(actor);
        } else if (mActionType == 6) {
            MR::showModel(actor);
        } else if (mActionType == 7) {
            MR::hideModel(actor);
        } else if (mActionType == 8) {
            MR::tryTalkTimeKeepDemoMarioPuppetable(::findTalkMessageCtrl(actor));
        } else if (mActionType == 9) {
            MR::tryTalkTimeKeepDemoWithoutPauseMarioPuppetable(::findTalkMessageCtrl(actor));
        } else if (mActionType == 10) {
            MR::tryTalkTimeKeepDemoWithoutPauseMarioPuppetable(::findTalkMessageCtrl(actor));
        } else if (mActionType == 11) {
            // noop
        } else if (mActionType == 12) {
            MR::offSwitchA(actor);
        } else if (mActionType == 13) {
            MR::offSwitchB(actor);
        }

        if (!MR::isNullOrEmptyString(mAnimName)) {
            MR::startAction(actor, mAnimName);
        }

        if (!MR::isNullOrEmptyString(mPosName)) {
            MR::findNamePos(mPosName, &actor->mPosition, &actor->mRotation);
        }
    }
}

void DemoActionInfo::executeActionLast() const {
    if (mCastCount > 0) {
        ::setTalkAnimCtrlInterpole(mCastList[0], 0);
    }

    for (s32 i = 0; i < mCastCount; i++) {
        LiveActor* const actor = mCastList[i];
        if (mActionType == 10 || mActionType == 18 || mActionType == 20) {
            ::setTalkAnimCtrlInterpole(actor, -1);
        }
    }
}

void DemoActionKeeper::initCast(LiveActor* pActor, const JMapInfoIter& rIter) {
    if (mNumInfos <= 0) {
        return;
    }

    for (s32 i = 0; i < mNumInfos; i++) {
        DemoActionInfo* info = mInfoArray[i];
        if (DemoFunction::isTargetDemoCast(pActor, rIter, info->mCastName, info->mCastID)) {
            mInfoArray[i]->registerCast(pActor);
        }
    }
}

void DemoActionKeeper::registerFunctor(const LiveActor* pActor, const MR::FunctorBase& rFunctor, const char* pPartName) {
    for (s32 i = 0; i < mNumInfos; i++) {
        DemoActionInfo* info = mInfoArray[i];

        if (info && (pPartName == nullptr || MR::isEqualString(info->mPartName, pPartName))) {
            for (s32 j = 0; j < info->mCastCount; j++) {
                if (MR::isSame(info->mCastList[j], pActor)) {
                    info->registerFunctor(pActor, rFunctor);
                }
            }
        }
    }
}

void DemoActionKeeper::registerNerve(const LiveActor* pActor, const Nerve* pNerve, const char* pPartName) {
    for (s32 i = 0; i < mNumInfos; i++) {
        DemoActionInfo* info = mInfoArray[i];

        if (info && (pPartName == nullptr || MR::isEqualString(info->mPartName, pPartName))) {
            for (s32 j = 0; j < info->mCastCount; j++) {
                if (MR::isSame(info->mCastList[j], pActor)) {
                    info->registerNerve(pActor, pNerve);
                }
            }
        }
    }
}

void DemoActionKeeper::update() {
    DemoActionInfo* info;
    if (mNumInfos > 0) {
        for (s32 i = 0; i < mNumInfos; i++) {
            info = mInfoArray[i];
            if (MR::isDemoPartFirstStep(info->mPartName)) {
                mInfoArray[i]->executeActionFirst();
            } else if (MR::isDemoPartLastStep(info->mPartName)) {
                mInfoArray[i]->executeActionLast();
            }
        }
    }
}

bool DemoActionKeeper::isRegisteredDemoActionAppear(const LiveActor* pActor) const {
    return isRegisteredDemoAction(pActor, std::getenv("PETARI_V1") ? 1 : 0);   // G2 0x80134AC0
}

bool DemoActionKeeper::isRegisteredDemoActionFunctor(const LiveActor* pActor) const {
    return isRegisteredDemoAction(pActor, std::getenv("PETARI_V1") ? 3 : 2);   // G2 0x80134AD0
}

bool DemoActionKeeper::isRegisteredDemoActionNerve(const LiveActor* pActor) const {
    return isRegisteredDemoAction(pActor, std::getenv("PETARI_V1") ? 4 : 3);   // G2 0x80134AE0
}

bool DemoActionKeeper::isRegisteredDemoAction(const LiveActor* pActor, s32 actionType) const {
    DemoActionInfo* info;
    const s32 count = mNumInfos;
    for (s32 i = 0; i < count; i++) {
        info = mInfoArray[i];
        for (s32 j = 0; j < info->mCastCount; j++) {
            if (pActor == info->mCastList[j] && info->mActionType == actionType) {
                return true;
            }
        }
    }

    return false;
}

DemoActionKeeper::DemoActionKeeper(const DemoExecutor* pExector) {
    mDemoExecutor = pExector;
    mNumInfos = 0;
    mInfoArray = nullptr;
    JMapInfo* jmap = nullptr;
    mNumInfos = DemoFunction::createSheetParser(mDemoExecutor, "Action", &jmap);
    mInfoArray = new DemoActionInfo*[mNumInfos];

    for (s32 i = 0; i < mNumInfos; i++) {
        mInfoArray[i] = new DemoActionInfo();
        DemoActionInfo* info = mInfoArray[i];
        jmap->getValue< const char* >(i, "PartName", &info->mPartName);
        jmap->getValue< const char* >(i, "CastName", &info->mCastName);
        jmap->getValue< s32 >(i, "CastID", &info->mCastID);
        jmap->getValue< s32 >(i, "ActionType", &info->mActionType);
        jmap->getValue< const char* >(i, "PosName", &info->mPosName);
        jmap->getValue< const char* >(i, "AnimName", &info->mAnimName);
    }
}
