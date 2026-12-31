class DemoExecutor; class JMapInfoIter; void v1NoterZoneDemo(const DemoExecutor*, long);
namespace MR { int getPlacedZoneId(const JMapInfoIter&); }
#include <cstdio>
#include <cstdlib>
#include "Game/Demo/DemoActionKeeper.hpp"
#include "Game/Util/StringUtil.hpp"
bool v1LivreOccupe();
class V1StoryBookText; V1StoryBookText* getV1StoryBookText(); void v1StoryBookTextMouvement(V1StoryBookText*);
namespace { struct V1AttenteLivre { const void* e; int etat; }; V1AttenteLivre gV1Attente[8]; }
#include <map>
#include <string>
#include <utility>
#include <vector>
#include "Game/Util/JMapInfo.hpp"
bool AudG2DemoSound(const char*, const char*);
class LiveActor; bool v1LivreExiste(); bool v1LivreDepartPret(); LiveActor* v1LivreActeur(); void v1LivreTournerPageDemo();
namespace { const void* gV1Differee[8]; }
bool v1LivreTexteVivant(); bool v1LivreFigeDemo();
namespace { struct V1Parties { const void* e; s32 n; bool attente[48]; bool pauseParNous; bool fige; s32 dejaPause; }; V1Parties gV1Parties[8]; }
bool v1LivreAttendDemo();
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/Demo/DemoExecutor.cpp"
#include "Game/Demo/DemoExecutor.hpp"
#include "Game/Demo/DemoActionKeeper.hpp"
#include "Game/Demo/DemoCameraKeeper.hpp"
#include "Game/Demo/DemoFunction.hpp"
#include "Game/Demo/DemoPlayerKeeper.hpp"
#include "Game/Demo/DemoSoundKeeper.hpp"
#include "Game/Demo/DemoSubPartKeeper.hpp"
#include "Game/Demo/DemoTalkAnimCtrl.hpp"
#include "Game/Demo/DemoTimeKeeper.hpp"
#include "Game/Demo/DemoWipeKeeper.hpp"
#include "Game/LiveActor/LiveActorGroup.hpp"
#include "Game/Map/StageSwitch.hpp"
#include "Game/Util/ActorSensorUtil.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/JMapUtil.hpp"
#include "Game/Util/LiveActorUtil.hpp"
#include "Game/Util/ObjUtil.hpp"
#include <algorithm>
#ifdef PETARI_NATIVE
#include <petari/game_compat.hpp>
#endif

static std::map<const DemoExecutor*, std::vector<std::pair<std::string, std::string> > >& v1ActionSe() {
    static std::map<const DemoExecutor*, std::vector<std::pair<std::string, std::string> > > m;
    return m;
}
DemoExecutor::DemoExecutor(const char* pName)
    : DemoCastGroup(pName), mSheetName(), mTimeKeeper(), mSubPartKeeper(), mPlayerKeeper(), mCameraKeeper(), mActionKeeper(), mWipeKeeper(),
      mSoundKeeper(), mSheetKeeper(), _40(), _44(), _48(), _4C(-1), _50(), mActor(), mTalkAnimCtrl(), mTalkMessageCtrl() {
}

void DemoExecutor::init(const JMapInfoIter& rIter) {
    DemoCastGroup::init(rIter);

    mSheetName = MR::getDemoSheetName(rIter);
    v1NoterZoneDemo(this, MR::getPlacedZoneId(rIter));
    mTimeKeeper = new DemoTimeKeeper(this);
    mSubPartKeeper = new DemoSubPartKeeper(this);
    mPlayerKeeper = new DemoPlayerKeeper(this);
    mCameraKeeper = new DemoCameraKeeper(this, rIter);
    mActionKeeper = new DemoActionKeeper(this);
    mWipeKeeper = new DemoWipeKeeper(this);
    mSheetKeeper.push_back(mWipeKeeper);
    mSoundKeeper = new DemoSoundKeeper(this);
    {   // prologue-son : colonne ActionSe de la feuille Sound (G2), ignoree par DemoSoundKeeper.
        JMapInfo* map = nullptr;
        const s32 n = DemoFunction::createSheetParser(this, "Sound", &map);
        for (s32 i = 0; map && i < n; i++) {
            const char* part = nullptr; const char* se = nullptr;
            if (map->getValue(i, "PartName", &part) && map->getValue(i, "ActionSe", &se) && part && se && *se)
                v1ActionSe()[this].push_back(std::make_pair(std::string(part), std::string(se)));
        }
    }
    mSheetKeeper.push_back(mSoundKeeper);
    _40 = MR::createStageSwitchCtrl(this, rIter);

    if (_40->isValidSwitchAppear()) {
        MR::listenNameObjStageSwitchOnAppear(this, _40, MR::Functor(this, &DemoExecutor::startProperDemoSystem));
    }

    DemoFunction::registerDemoExecutor(this);
}

void DemoExecutor::registerDemoActor(LiveActor* pActor, const JMapInfoIter& rIter) {
    DemoCastGroup::registerDemoActor(pActor, rIter);
    mCameraKeeper->initCast(pActor, rIter);
    mActionKeeper->initCast(pActor, rIter);

    for (DemoSheetKeeperBase** it = mSheetKeeper.begin(); it != mSheetKeeper.end(); it++) {
        (*it)->initCast(pActor, rIter);
    }
}

// 0x801474A0 : nom hors de la liste du G2 (et, suppose, livre dans la distribution de la demo).
static bool v1DoitAttendreLivre(const char* nom, LiveActorGroup* groupe) {
    if (!std::getenv("PETARI_V1") || std::getenv("PETARI_V1_DEPART_DIRECT") || !v1LivreExiste() || nom == nullptr) return false;
    if (MR::isEqualString(nom, "\203\163\201\133\203\140\202\251\202\347\202\314\216\350\216\206") || MR::isEqualString(nom, "\203\116\203\142\203\160\215\305\217\111\220\355\223\313\223\374")
        || MR::isEqualString(nom, "\203\155\201\133\203\175\203\213\203\107\203\223\203\146\203\102\203\223\203\117\202\120")) return false;
    LiveActor* livre = v1LivreActeur();
    if (livre == nullptr || groupe == nullptr) return false;
    for (s32 i = 0; i < groupe->getObjNum(); i++) if (groupe->getActor(i) == livre) return true;
    return false;
}

// 0x8013C5F0 : colonne WaitUserInputFlag de la feuille Time (octet +0x09 de chaque partie au G2).
static V1Parties* v1Parties(DemoExecutor* ex) {
    for (V1Parties& p : gV1Parties) if (p.e == ex) return &p;
    for (V1Parties& p : gV1Parties) if (p.e == nullptr) {
        p.e = ex; p.n = 0; p.pauseParNous = false; p.fige = false; p.dejaPause = -1;
        JMapInfo* m = nullptr;
        const s32 n = DemoFunction::createSheetParser(ex, "Time", &m);
        const bool col = m != nullptr && m->searchItemInfo("WaitUserInputFlag") >= 0;
        for (s32 i = 0; i < n && i < 48; i++) { s32 v = 0; if (col) MR::getCsvDataS32(&v, m, "WaitUserInputFlag", i); p.attente[i] = v != 0; p.n = i + 1; }
        std::fprintf(stderr, "[v1-parties] %s : %d parties, WaitUserInputFlag %s\n", ex->mSheetName, int(p.n), col ? "lu" : "absent");
        return &p;
    }
    return nullptr;
}

void DemoExecutor::movement() {
    for (const void*& d : gV1Differee) if (d == this) {
        if (!v1LivreDepartPret()) return;  // 0x80137650 : attente du livre
        d = nullptr;
        mTimeKeeper->start();
        mCameraKeeper->start();
        std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::start));
        std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::startDemo));
        std::fprintf(stderr, "[v1-depart] %s : livre en N15, depart de la demo (0x80137650 / 0x80147780)\n", mSheetName);
        break;
    }
    for (V1AttenteLivre& v1a : gV1Attente) if (v1a.e == this) {
        const bool occ = v1LivreOccupe();
        if (v1a.etat == 1 && occ) { v1a.etat = 2; std::fprintf(stderr, "[v1-attente] %s : livre occupe (fermeture ou tournage)\n", mSheetName);
            for (DemoTalkAnimCtrl** c = mTalkAnimCtrl.begin(); c != mTalkAnimCtrl.end(); ++c) if ((*c)->mHaveCamera) {
                (*c)->endCamera();
                std::fprintf(stderr, "[v1-camera-livre] %s : camera de demo rendue (livre occupe)\n", mSheetName);
            }
        }
        if (v1a.etat == 1 && !occ && !v1LivreAttendDemo() && !std::getenv("PETARI_V1_FIN_LIVRE_ATTENTE")) {
            // 0x80137860 / 0x801476E0 : texte deja ferme et page deja tournee, rien a attendre.
            std::fprintf(stderr, "[v1-fin-livre] %s : livre libre, rien a attendre, fin de la demo (0x80137860 / 0x801476E0)\n", mSheetName);
            v1a.e = nullptr; v1a.etat = 0; mTimeKeeper->mIsPaused = false;
            end();
            return;
        }
        if (v1a.etat == 1 || occ) {
            std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::updateDemo));
            return;
        }
        std::fprintf(stderr, "[v1-attente] %s : livre libre, fin de la demo (0x80137860)\n", mSheetName);
        v1a.e = nullptr; v1a.etat = 0; mTimeKeeper->mIsPaused = false;
        end();
        return;
    }
    if (std::getenv("PETARI_V1") && !std::getenv("PETARI_V1_PARTIES_DIRECT") && mTalkAnimCtrl.begin() != mTalkAnimCtrl.end()
        && mTimeKeeper->mSubPartInfos != nullptr) {
        V1Parties* vp = v1Parties(this);
        const s32 ip = mTimeKeeper->_18;
        if (vp != nullptr && ip >= 0 && ip < vp->n) {
            // 0x80137860 : livre qui ferme son texte ou commence le tournage -> demo figee ; reprise a N15 pas 1.
            if (v1LivreFigeDemo()) {
                if (!vp->fige) { vp->fige = true; std::fprintf(stderr, "[v1-parties] %s : livre occupe, demo figee (0x80137860)\n", mSheetName); }
                if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);
                return;
            }
            if (vp->fige) { vp->fige = false; std::fprintf(stderr, "[v1-parties] %s : page engagee, la demo reprend (0x80147780)\n", mSheetName); }
            const bool derniere = ip == mTimeKeeper->mNumPartInfos - 1;
            if (ip < vp->dejaPause) vp->dejaPause = -1;  // demo relancee
            if (vp->attente[ip] && !derniere) {
                // 0x8013C160 : pause a (duree - 2), reprise quand plus aucun texte du livre ne vit.
                if (!mTimeKeeper->mIsPaused && vp->dejaPause != ip && mTimeKeeper->mCurrentStep == mTimeKeeper->mSubPartInfos->mTotalStep - 2) {
                    mTimeKeeper->mIsPaused = true; vp->pauseParNous = true; vp->dejaPause = ip;
                    if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);  // 0x80147390 : texte remis en mouvement
                    std::fprintf(stderr, "[v1-parties] %s : fin de la partie %d, demo en pause, attente de A (0x8013C160)\n", mSheetName, int(ip));
                } else if (mTimeKeeper->mIsPaused && vp->pauseParNous && !v1LivreTexteVivant() && !v1LivreFigeDemo()) {
                    mTimeKeeper->mIsPaused = false; vp->pauseParNous = false;
                    std::fprintf(stderr, "[v1-parties] %s : texte du livre ferme, reprise (0x801390E0)\n", mSheetName);
                }
            }
        }
    }
    mTimeKeeper->update();

    if (mTimeKeeper->isDemoEnd()) {
        V1AttenteLivre* v1a = nullptr;
        for (V1AttenteLivre& a : gV1Attente) if (a.e == this) { v1a = &a; break; }
        if (v1a == nullptr && std::getenv("PETARI_V1") && mActionKeeper != nullptr && mTimeKeeper->mNumPartInfos > 0) {
            const char* der = mTimeKeeper->mMainPartInfos[mTimeKeeper->mNumPartInfos - 1].mPartName;
            bool texte = false;
            for (s32 i = 0; i < mActionKeeper->mNumInfos; i++) {
                const DemoActionInfo* inf = mActionKeeper->mInfoArray[i];
                if (der != nullptr && inf->mPartName != nullptr && MR::isEqualString(inf->mPartName, der)
                    && (inf->mActionType == 16 || inf->mActionType == 17 || inf->mActionType == 19)) texte = true;
            }
            if (texte) for (V1AttenteLivre& a : gV1Attente) if (a.e == nullptr) {
                a.e = this; a.etat = 1; v1a = &a; mTimeKeeper->mIsPaused = true;
                if (V1StoryBookText* t = getV1StoryBookText()) v1StoryBookTextMouvement(t);  // 0x80147390 : requestMovementOn du texte
                std::fprintf(stderr, "[v1-attente] %s : fin du temps, derniere partie %s avec texte du livre : demo en pause, attente du livre (0x80137A70)\n", mSheetName, der);
                break;
            }
        }
        if (v1a != nullptr) return;
        end();
    } else {
        if (!mTimeKeeper->mIsPaused) {
            mSubPartKeeper->update();
            mPlayerKeeper->update();
            mCameraKeeper->update();
            mActionKeeper->update();
            std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::update));
            auto as = v1ActionSe().find(this);
            if (as != v1ActionSe().end()) for (const auto& ps : as->second)
                if (MR::isDemoPartFirstStep(ps.first.c_str())) AudG2DemoSound(mSheetName, ps.second.c_str());
        }

        std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::updateDemo));
    }
}

void DemoExecutor::start(NameObj* pParam1, const char* pParam2, s32 param3) {
    _44 = pParam1;
    _48 = pParam2;
    _4C = param3;

    bool v1Diff = false;
    if (v1DoitAttendreLivre(mName, mGroup)) for (const void*& d : gV1Differee) if (d == nullptr) { d = this; v1Diff = true; break; }
    if (v1Diff) {
        v1LivreTournerPageDemo();  // 0x80136DE0 : 0x80147830, drapeau +0x3CC
        std::fprintf(stderr, "[v1-depart] %s : depart differe, le livre tourne la page (0x80136DE0)\n", mSheetName);
    } else {
    mTimeKeeper->start();
    mCameraKeeper->start();
    std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::start));

    std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(), std::mem_func(&DemoTalkAnimCtrl::startDemo));
    }

    mActor.clear();

    for (s32 i = 0; i < mGroup->getObjNum(); i++) {
        LiveActor* actor = mGroup->getActor(i);

        MR::sendMsgStartDemo(actor);
        DemoFunction::requestDemoCastMovementOn(actor);

        if (MR::isInvalidClipping(actor)) {
            continue;
        }

        MR::invalidateClipping(actor);
        mActor.push_back(actor);
    }
}

void DemoExecutor::startPart(NameObj* pParam1, const char* pParam2, const char* pParam3, s32 param4) {
    std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(),
                  std::binder2nd< std::mem_fun1_t< void, DemoTalkAnimCtrl, const char* >, const char* >(
                      std::mem_func(&DemoTalkAnimCtrl::setupStartDemoPart), pParam3));
    start(pParam1, pParam2, param4);
    mTimeKeeper->setStartPart(pParam3);
}

void DemoExecutor::startProperDemoSystem() {
    if (mPlayerKeeper->mNumPlayerInfos > 0) {
        MR::requestStartTimeKeepDemoMarioPuppetable(this, mName, nullptr);
    } else {
        MR::requestStartTimeKeepDemo(this, mName, nullptr);
    }
}

void DemoExecutor::startDemoSystemPart(const char* pParam1, s32 param2) {
    std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(),
                  std::binder2nd< std::mem_fun1_t< void, DemoTalkAnimCtrl, const char* >, const char* >(
                      std::mem_func(&DemoTalkAnimCtrl::setupStartDemoPart), pParam1));

    switch (param2) {
    case 1:
        MR::startTimeKeepDemo(this, mName, nullptr);
        break;
    case 2:
        MR::startTimeKeepDemoMarioPuppetable(this, mName, nullptr);
        break;
    }

    mTimeKeeper->setStartPart(pParam1);
}

bool DemoExecutor::tryStartProperDemoSystem() {
    if (mPlayerKeeper->mNumPlayerInfos > 0) {
        return MR::requestStartTimeKeepDemoMarioPuppetable(this, mName, nullptr);
    } else {
        return MR::requestStartTimeKeepDemo(this, mName, nullptr);
    }
}

bool DemoExecutor::tryStartDemoSystemPart(const char* pParam1, s32 param2) {
    std::for_each(mTalkAnimCtrl.begin(), mTalkAnimCtrl.end(),
                  std::binder2nd< std::mem_fun1_t< void, DemoTalkAnimCtrl, const char* >, const char* >(
                      std::mem_func(&DemoTalkAnimCtrl::setupStartDemoPart), pParam1));

    bool result = false;

    switch (param2) {
    case 1:
        result = MR::tryStartTimeKeepDemo(this, mName, nullptr);
        break;
    case 2:
        result = MR::tryStartTimeKeepDemoMarioPuppetable(this, mName, nullptr);
        break;
    }

    if (!result) {
        return false;
    }

    mTimeKeeper->setStartPart(pParam1);
    return true;
}

bool DemoExecutor::tryStartProperDemoSystemPart(const char* pParam1) {
    if (mPlayerKeeper->mNumPlayerInfos > 0) {
        return MR::tryStartTimeKeepDemoMarioPuppetable(this, mName, pParam1);
    } else {
        return MR::tryStartTimeKeepDemo(this, mName, pParam1);
    }
}

void DemoExecutor::pause() {
    mTimeKeeper->mIsPaused = true;
}

void DemoExecutor::resume() {
    mTimeKeeper->mIsPaused = false;
}

void DemoExecutor::addTalkAnimCtrl(DemoTalkAnimCtrl* pCtrl) {
    mTalkAnimCtrl.push_back(pCtrl);
}

void DemoExecutor::addTalkMessageCtrl(LiveActor* pActor, TalkMessageCtrl* pCtrl) {
    DemoTalkMessageCtrl talkMessageCtrl = {pActor, pCtrl};
    mTalkMessageCtrl.push_back(talkMessageCtrl);
}

TalkMessageCtrl* DemoExecutor::findTalkMessageCtrl(const LiveActor* pActor) const {
    for (const DemoTalkMessageCtrl* it = mTalkMessageCtrl.begin(); it != mTalkMessageCtrl.end(); it++) {
        if (it->mActor != pActor) {
            continue;
        }

        return it->mTalkMessageCtrl;
    }

    return nullptr;
}

void DemoExecutor::setTalkMessageCtrl(const LiveActor* pActor, TalkMessageCtrl* pCtrl) {
    for (DemoTalkMessageCtrl* it = mTalkMessageCtrl.begin(); it != mTalkMessageCtrl.end(); it++) {
        if (it->mActor != pActor) {
            continue;
        }

        it->mTalkMessageCtrl = pCtrl;
        break;
    }
}

void DemoExecutor::end() {
    mTimeKeeper->end();
    mSubPartKeeper->end();
    mCameraKeeper->end();
    std::for_each(mSheetKeeper.begin(), mSheetKeeper.end(), std::mem_func(&DemoSheetKeeperBase::end));

    switch (_4C) {
    case 1:
        MR::endDemo(_44, _48);
        break;
    case 2:
        MR::endDemo(_44, _48);
        break;
    }

    if (_40->isValidSwitchDead()) {
        _40->onSwitchDead();
    }

    _44 = nullptr;
    _48 = nullptr;
    _4C = -1;

    std::for_each(mActor.begin(), mActor.end(), std::ptr_fun(MR::validateClipping));

    mActor.clear();
}

void DemoExecutor_EmitUnused(DemoSheetKeeperBase* pKeeper) {
    pKeeper->DemoSheetKeeperBase::update();
    pKeeper->DemoSheetKeeperBase::start();
    pKeeper->DemoSheetKeeperBase::end();
}
