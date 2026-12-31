#include <cstdio>
#include <cstdlib>
void AudG2PlayerDemoBck(const char*, int);
#include <petari/utf16.h>
#line 1 "/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/MacioGalaxy/src/Game/Demo/DemoPlayerKeeper.cpp"
#include "Game/Demo/DemoPlayerKeeper.hpp"
#include "Game/Demo/DemoFunction.hpp"
#include "Game/Util/DemoUtil.hpp"
#include "Game/Util/JMapInfo.hpp"
#include "Game/Util/ObjUtil.hpp"
#include "Game/Util/PlayerUtil.hpp"

namespace {
    // Colonne Visible du G2, rangee a part pour garder la structure DemoPlayerInfo du port.
    struct V1VisibleJoueur { const DemoPlayerInfo* info; s32 visible; };
    V1VisibleJoueur sV1Visibles[256];
    int sV1NbVisibles = 0;
    s32 v1VisibleJoueur(const DemoPlayerInfo* info) {
        for (int i = 0; i < sV1NbVisibles; ++i) if (sV1Visibles[i].info == info) return sV1Visibles[i].visible;
        return -1;
    }
}

DemoPlayerKeeper::DemoPlayerKeeper(const DemoExecutor* pExecutor) : mExecutor(pExecutor), mNumPlayerInfos(0), mPlayerInfos(nullptr) {
    JMapInfo* map = nullptr;
    mNumPlayerInfos = DemoFunction::createSheetParser(mExecutor, "Player", &map);
    mPlayerInfos = new DemoPlayerInfo[mNumPlayerInfos];
    for (int i = 0; i < mNumPlayerInfos; i++) {
        DemoPlayerInfo* playerinfo = &mPlayerInfos[i];
        MR::getCsvDataStrOrNULL(&playerinfo->mPartName, map, "PartName", i);
        MR::getCsvDataStrOrNULL(&playerinfo->mPosName, map, "PosName", i);
        MR::getCsvDataStrOrNULL(&playerinfo->mBckName, map, "BckName", i);
        if (std::getenv("PETARI_V1") && map != nullptr && map->searchItemInfo("Visible") >= 0) {
            s32 visible = -1;
            MR::getCsvDataS32(&visible, map, "Visible", i);
            if (visible != -1) {
                if (sV1NbVisibles >= 256) OSPanic(__FILE__, __LINE__, "trop de lignes Visible (256)");
                sV1Visibles[sV1NbVisibles].info = playerinfo; sV1Visibles[sV1NbVisibles].visible = visible; ++sV1NbVisibles;
            }
        }
    }
}

DemoPlayerInfo::DemoPlayerInfo() : mPosName(nullptr), mPartName(nullptr), mBckName(nullptr) {
}

void DemoPlayerKeeper::update() {
    const DemoPlayerInfo* playerinfo;
    for (int i = 0; i < mNumPlayerInfos; i++) {
        playerinfo = &mPlayerInfos[i];
        if (MR::isDemoPartFirstStep(playerinfo->mPartName)) {
            executePlayer(playerinfo);
        }
        if (playerinfo->mBckName != nullptr && MR::isDemoPartActive(playerinfo->mPartName))
            AudG2PlayerDemoBck(playerinfo->mBckName, MR::getDemoPartStep(playerinfo->mPartName));
    }
}

bool DemoPlayerKeeper::isExistPosName() const {
    for (int i = 0; i < mNumPlayerInfos; i++) {
        if (mPlayerInfos[i].mPosName != nullptr) {
            return true;
        }
    }
    return false;
}

void DemoPlayerKeeper::executePlayer(const DemoPlayerInfo* pPlayerInfo) const {
    if (pPlayerInfo->mPosName != nullptr) {
        MR::setPlayerPosOnGroundAndWait(pPlayerInfo->mPosName);
        if (std::getenv("PETARI_V1")) MR::startBckPlayer("Wait", nullptr);  // fin de 0x8004FD80
    }
    if (pPlayerInfo->mBckName != nullptr) {
        MR::startBckPlayer(pPlayerInfo->mBckName);
    }
    const s32 v1Visible = v1VisibleJoueur(pPlayerInfo);
    if (v1Visible == 0) MR::hidePlayer();
    else if (v1Visible == 1) MR::showPlayer();
    if (v1Visible != -1) std::fprintf(stderr, "[v1-demo-visible] Mario %s (Visible %d)\n", v1Visible ? "montre" : "cache", int(v1Visible));
}
