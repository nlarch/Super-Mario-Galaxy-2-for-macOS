#!/usr/bin/python3
"""Corrections du mode diagnostic, toutes conditionnées par PETARI_DIAG_PLACEMENT.

Chaque fichier d'origine est copié dans src/ avant modification : les sources
gelées de Codex ne sont jamais touchées.
"""
import json
import pathlib
import sys

BASE = pathlib.Path.home() / "Library/Application Support/galaxy2-lab"
RUN = BASE / "claude-run"
WORK = BASE / "orchestrator/direct-team-20261015/work"
COMP = WORK / "macio-first-world-terrain-v1/original-stage-composition-v1"
DIAG = b'std::getenv("PETARI_DIAG_PLACEMENT")'

PATCHES = {
    "ModelChangableObjFactory": {
        "source": COMP / "common-normal-plant-v1/src/ModelChangableObjFactory.sjis.cpp",
        "object": "ModelChangableObjFactory.o",
        "edits": [
            (b'#include "NativeStagePlantGroupBinding.hpp"\n',
             b'#include <cstdlib>\n#include "NativeStagePlantGroupBinding.hpp"\n'),
            (b"        if(NativeOriginalStageComposition::requested()){\n"
             b"            const char* archive=NativeOriginalStageComposition::sourcePlantGroupArchive(pName,a2);\n",
             b"        if(NativeOriginalStageComposition::requested()&&!" + DIAG + b"){\n"
             b"            const char* archive=NativeOriginalStageComposition::sourcePlantGroupArchive(pName,a2);\n"),
            (b"        if(NativeOriginalStageComposition::requested()&&!NativeOriginalStageComposition::sourcePlantGroupArchive(pName,a2))\n",
             b"        if(NativeOriginalStageComposition::requested()&&!" + DIAG +
             b"&&!NativeOriginalStageComposition::sourcePlantGroupArchive(pName,a2))\n"),
        ],
    },
    "GameSequenceFunction": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/startup-routing-v24/GameSequenceFunction.sjis.cpp",
        "object": "GameSequenceFunction.o",
        "edits": [
            (b'#include "NativeMarioStartup.hpp"\n',
             b'#include <cstdlib>\n#include "NativeMarioStartup.hpp"\n'),
            (b'        if (NativeMarioFixture::enabled()) OSPanic(__FILE__,__LINE__,"G1 GameSequenceProgress API outside native Mario scene profile");\n',
             b'        if (NativeMarioFixture::enabled()&&' + DIAG + b') {\n'
             b'            static GameSequenceProgress* blank=new GameSequenceProgress();\n'
             b'            return blank;\n'
             b'        }\n'
             b'        if (NativeMarioFixture::enabled()) OSPanic(__FILE__,__LINE__,"G1 GameSequenceProgress API outside native Mario scene profile");\n'),
        ],
    },
    "AreaObj": {
        "source": COMP / "scenario-dreamer-dead-count-area-v1/provider-v1/src/AreaObj.sjis.cpp",
        "object": "AreaObj.o",
        "header": True,
        "edits": [
            (b"        if (!NativeOriginalStageComposition::requested() || !name || !fieldsSupported ||",
             b"        if (!NativeOriginalStageComposition::requested() || !name || (!fieldsSupported&&!" + DIAG + b") ||"),
            (b"    MR::getJMapInfoArg7WithInit(rIter, &mObjArg7);\n\n"
             b"    if (NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, \"MessageArea\") == 0) {",
             b"    MR::getJMapInfoArg7WithInit(rIter, &mObjArg7);\n\n"
             b"    if (!" + DIAG + b" && NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, \"MessageArea\") == 0) {"),
            (b"void AreaObjMgr::entry(AreaObj* pAreaObj) {\n"
             b"    if (NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, \"MessageArea\") == 0) {",
             b"void AreaObjMgr::entry(AreaObj* pAreaObj) {\n"
             b"    if (!" + DIAG + b" && NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, \"MessageArea\") == 0) {"),
            (b"    if (NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, \"CubeCamera\") == 0) {",
             b"    if (!" + DIAG + b" && NativeOriginalStageComposition::requested() && mName && std::strcmp(mName, \"CubeCamera\") == 0) {"),
        ],
    },
    "NameObjFactory": {
        "source": COMP / "scenario-star-piece-follow-group-v1/provider-cpu-v3/generated/src/NameObjFactory.cpp",
        "object": "NameObjFactory.o",
        "header": True,
        "edits": [(b'    if (!requested() || !name || std::strcmp(name, "%s"))\n' % n,
                   b'    if (!requested() || !name || (!' + DIAG + b' && std::strcmp(name, "%s")))\n' % n)
                  for n in (b"DeathArea", b"DreamerDeadCountArea", b"NonSleepArea", b"DepthOfFieldArea")],
    },
    "PlacementInfoOrdered": {
        "source": WORK / "takobo-family-expansion-v1/positions-provider-v1/src/PlacementInfoOrdered.sjis.cpp",
        "object": "PlacementInfoOrdered.o",
        "prefix": b"""#include <cstdlib>
#include <cstdio>
#include <cstring>
static bool diagSkipped(const char* name){
    const char* list=std::getenv("PETARI_DIAG_SKIP");
    if(!list||!name)return false;
    const size_t length=std::strlen(name);
    for(const char* at=list;(at=std::strstr(at,name));at+=length)
        if((at==list||at[-1]==',')&&(at[length]==0||at[length]==','))return true;
    return false;
}
""",
        "edits": [
            (b"        CreationFuncPtr creator = ::getCreator(*pSet);\n"
             b"        if (creator != nullptr) {\n"
             b"            const char* pName = MR::getJapaneseObjectName(pSet->mName);\n",
             b"        CreationFuncPtr creator = ::getCreator(*pSet);\n"
             b"        if (" + DIAG + b") {\n"
             b"            if (diagSkipped(pSet->mName)) { std::fprintf(stderr,\"[diag-skip] %s\\n\",pSet->mName); creator=nullptr; }\n"
             b"            else if (!creator) std::fprintf(stderr,\"[diag-nocreator] %s\\n\",pSet->mName);\n"
             b"        }\n"
             b"        if (" + DIAG + b") {\n"
             b"            for (MR::BothDirPtrLink* row = pSet->mList.mHead; row != nullptr; row = row->mNextLink) {\n"
             b"                const JMapInfoIter& it = static_cast< Index* >(row->mValue)->getInfoIter();\n"
             b"                s32 id=-1,a=-1,b=-1,ap=-1,aw=-1,dead=-1; TVec3f at(0.0f,0.0f,0.0f); MR::getJMapInfoTrans(it,&at);\n"
             b"                it.getValue<s32>(\"l_id\",&id); it.getValue<s32>(\"SW_A\",&a); it.getValue<s32>(\"SW_B\",&b); it.getValue<s32>(\"SW_APPEAR\",&ap); it.getValue<s32>(\"SW_AWAKE\",&aw); it.getValue<s32>(\"SW_DEAD\",&dead);\n"
             b"                std::fprintf(stderr,\"[diag-sw] %s zone=%d id=%d a=%d b=%d appear=%d awake=%d dead=%d at=%.0f,%.0f,%.0f creator=%d\\n\",pSet->mName,int(MR::getPlacedZoneId(it)),id,a,b,ap,aw,dead,at.x,at.y,at.z,creator?1:0);\n"
             b"            }\n"
             b"        }\n"
             b"        if (creator != nullptr) {\n"
             b"            const char* pName = MR::getJapaneseObjectName(pSet->mName);\n"),
            (b"                const bool scenarioTakobo=NativeOriginalStageComposition::requested()&&\n",
             b"                const bool scenarioTakobo=!" + DIAG + b"&&NativeOriginalStageComposition::requested()&&\n"),
            (b"                    pObj = creator(pName);\n",
             b"                    pObj = creator(pName);\n"
             b"                if (!pObj && " + DIAG + b") { std::fprintf(stderr,\"[diag-null] %s\\n\",pSet->mName); MR::clearCurrentPlacementZoneId(); continue; }\n"),
            (b"                pObj->init(rIter);\n                if (placedCoin)",
             b"                if (" + DIAG + b") { std::fprintf(stderr,\"[diag-init] %s\\n\",pSet->mName); std::fflush(stderr); }\n"
             b"                pObj->init(rIter);\n"
             b"                if (" + DIAG + b") { TVec3f at(0.0f,0.0f,0.0f); MR::getJMapInfoTrans(rIter,&at); std::fprintf(stderr,\"[diag-done] %s %.0f %.0f %.0f\\n\",pSet->mName,at.x,at.y,at.z); std::fflush(stderr); }\n"
             b"                if (placedCoin)"),
        ],
    },
    "LayoutCoreUtil": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/pointer-picture-v17/LayoutCoreUtil.sjis.cpp",
        "object": "LayoutCoreUtil.o",
        "header": True,
        "edits": [
            (b"    u16 setTextBoxMessage(nw4r::lyt::TextBox* pTextBox, const PetariChar16* pMsg) {\n        PetariChar16 buffer[512];\n",
             b"    u16 setTextBoxMessage(nw4r::lyt::TextBox* pTextBox, const PetariChar16* pMsg) {\n        PetariChar16 buffer[512];\n"
             b"        if(!pMsg&&" + DIAG + b"){buffer[0]=0;return pTextBox->SetString(buffer,0,0);}\n"),
            (b"                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok)\n",
             b"                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok&&" + DIAG + b"){buffer[0]=0;return pTextBox->SetString(buffer,0,0);}\n"
             b"                if(result.status!=ReplaceTagProcessor::MsbtStatus::Ok)\n"),
        ],
    },
    "TalkNodeCtrl": {
        "source": COMP / "scene-message-flow-msbf-v1/v2/TalkNodeCtrl.sjis.cpp",
        "object": "TalkNodeCtrl.o",
        "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
        "edits": [
            (b"        status=NativeSceneMessages::selectDirect(holder,pMsgCtrl->mZoneID,pName,binding,staged);\n",
             b"        status=NativeSceneMessages::selectDirect(holder,pMsgCtrl->mZoneID,pName,binding,staged);\n"
             b"        if(" + DIAG + b")fprintf(stderr,\"[diag-msg] zone=%d label=%s status=%s\\n\",pMsgCtrl->mZoneID,pName?pName:\"(null)\",NativeSceneMessages::statusName(status));\n"
             b"        if(status!=NativeSceneMessages::Status::Ok&&" + DIAG + b"){*pCameraInf=new ActorCameraInfo(rIter);return;}\n"),
        ],
    },
    "NativeKuriboPickups": {
        "source": pathlib.Path('/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/takobo-family-expansion-v1/positions-provider-v1/source-v1/src/NativeKuriboPickups.sjis.cpp'),
        "object": "NativeKuriboPickups.o",
        "recipe": "compile-pickups.json",
        "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
        "edits": [
            (b"void preflightStarMessage(StarPiece& piece,HitSensor* sender,HitSensor* receiver){\n",
             b"void preflightStarMessage(StarPiece& piece,HitSensor* sender,HitSensor* receiver){\n if(" + DIAG + b")return;\n"),
            (b"bool getStarAtSource(StarPiece& piece){\n",
             b"bool getStarAtSource(StarPiece& piece){\n if(" + DIAG + b"){MR::addStarPiece(1);return true;}\n"),
            (b"void requireActor(const Coin& actor){\n using namespace NativeKuriboPickups;\n",
             b"void requireActor(const Coin& actor){\n if(" + DIAG + b")return;\n using namespace NativeKuriboPickups;\n"),
            (b'void requireCoin(const Coin& coin,CoinOperation op){',
             b'void requireCoin(const Coin& coin,CoinOperation op){' + b"if(" + DIAG + b")return;"),
            (b"void addStarCount(ScenePlayingResult& expected,int delta){auto& r=actualResult(&expected);",
             b"void addStarCount(ScenePlayingResult& expected,int delta){auto& r=actualResult(&expected);if(" + DIAG + b"){r.normalPickups.starCount+=delta;return;}"),
            (b'void need(bool ok,const char* why) { if(!ok) {',
             b'void need(bool ok,const char* why) { if(!ok&&' + DIAG + b'){static int seen=0;if(seen++<30)std::fprintf(stderr,"[diag-need] %s\\n",why);return;} if(!ok) {'),
        ],
    },
    "JASSeqParser": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/JSystem/JAudio2/JASSeqParser.cpp",
        "object": "",
        "add": True,
        "edits": [
            (b"    char formatString[0x80];\n    // %s arguments are sequence-data addresses, so values hold pointer-width data.\n"
             b"    uintptr_t values[4];\n    u8 formatTypes[4];\n",
             b"    char formatString[0x100];\n    // %s arguments are sequence-data addresses, so values hold pointer-width data.\n"
             b"    uintptr_t values[0x100];\n    u8 formatTypes[0x100];\n"),
            (b"    JASReport(formatString, values[0], values[1], values[2], values[3]);\n    return 0;\n",
             b"    (void)values;\n    return 0;\n"),
        ],
    },
    "ShadowVolumeFlatModel": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/LiveActor/ShadowVolumeFlatModel.cpp",
        "object": "ShadowVolumeFlatModel.cpp.o",
        "prefix": b"#include <cstdio>\n",
        "edits": [
            (b"void ShadowVolumeFlatModel::loadModelDrawMtx() const {\n"
             b"    ShadowController* controller = getController();\n",
             b"void ShadowVolumeFlatModel::loadModelDrawMtx() const {\n"
             b"    ShadowController* controller = getController();\n"
             # Galaxy 2 (fn_8023F120, appelée par loadModelDrawMtx 0x80241A70) : la matrice vient du contrôleur, celle de position de chute
             # (articulation du CSV), sinon celle de l'hôte. Les ombres créées par le CSV n'ont pas de mBaseMtx dans le moteur G1 : sans
             # matrice, le volume réutilisait les matrices GX du modèle précédent (Mario, ennemis). La rotation G2 propre au contrôleur
             # (vecteur à 0x60 du contrôleur G2) n'existe pas dans le moteur lié ; elle est nulle pour SuperSpinDriver (non vérifié ailleurs).
             b"    if (!mBaseMtx && controller) {\n"
             b"        MtxPtr m = controller->_18 ? controller->_18 : (controller->getHost() ? controller->getHost()->getBaseMtx() : nullptr);\n"
             b"        const_cast<ShadowVolumeFlatModel*>(this)->mBaseMtx = m;\n"
             b"        if (m && controller->getHost()) { const TVec3f& p = controller->getHost()->mPosition; float dx = m[0][3]-p.x, dy = m[1][3]-p.y, dz = m[2][3]-p.z;\n"
             b"            std::fprintf(stderr,\"[diag-shadow] matrice du controleur: %s ecart=%.0f\\n\", controller->getHost()->mName, __builtin_sqrtf(dx*dx+dy*dy+dz*dz)); }\n"
             b"    }\n"
             b"    if (!mBaseMtx) {\n"
             b"        static int seen=0;\n"
             b"        if (seen++<12) std::fprintf(stderr,\"[diag-shadow] sans matrice: %s\\n\",controller&&controller->getHost()?controller->getHost()->mName:\"?\");\n"
             b"        return;\n"
             b"    }\n"),
            # Sans matrice, ne rien dessiner (sinon le volume part avec les matrices GX du modèle précédent).
            (b"void ShadowVolumeFlatModel::draw() const {\n    if (getController()->isDraw()) {\n",
             b"void ShadowVolumeFlatModel::draw() const {\n    if (getController()->isDraw()) {\n        loadModelDrawMtx();\n        if (!mBaseMtx) return;\n"),
        ],
    },
    "NativeCompositionCoinPool": {
        "source": COMP / "common-normal-earthen-pipe-v1/follow-owner-v1/src/NativeCompositionCoinPool.sjis.cpp",
        "object": "NativeCompositionCoinPool.o",
        "recipe": "compile-coinpool.json",
        "prefix": b"#include <cstdlib>\nnamespace MR { void incCoin(int); }\n",
        "edits": [
            (b"bool getCoin(Coin& coin,HitSensor* sender,HitSensor* receiver){\n",
             b"bool getCoin(Coin& coin,HitSensor* sender,HitSensor* receiver){\n"
             b"    if(" + DIAG + b"){if(!coin.isNerve(&got)){coin.setNerve(&got);MR::incCoin(1);coin.makeActorDead();}return true;}\n"),
            (b"void noticeCoin(Coin& coin){\n",
             b"void noticeCoin(Coin& coin){\n    if(" + DIAG + b")return;\n"),
            # Pièces d'un CoinGroup : créées hors du constructeur de CoinHolder, avec leur propre hôte.
            (b"void initCoin(Coin& coin,const JMapInfoIter& row){\n    witness(coin,row);\n",
             b"void initCoin(Coin& coin,const JMapInfoIter& row){\n    const bool diagGroup=" + DIAG + b"&&!constructor.holder;\n    if(!diagGroup)witness(coin,row);\n"),
            (b'    require(!coin._BA && !coin.mIsNeedBubble,"Coin exact arg4/7 branch changed");\n',
             b'    require(diagGroup||(!coin._BA && !coin.mIsNeedBubble),"Coin exact arg4/7 branch changed");\n'),
        ],
    },
    "NativeMarioFixture": {
        "source": WORK / "macio-mario-source-move-v1/scenario-takobo-lifecycle-build-v1/inputs/root/src/NativeMarioFixture.cpp",
        "object": "NativeMarioFixture.o",
        "recipe": "compile-fixture.json",
        "prefix": b"""#include <cstdlib>
#include <cstdio>
#include "Game/Screen/GameStageClearSequence.hpp"
#include "Game/Util/PlayerUtil.hpp"
#include <JSystem/JGeometry/TVec.hpp>
namespace MR { s32 getCoinNum(); s32 getStarPieceNum(); }
namespace MR{bool isDemoActive();}
static void diagTeleport(unsigned long long tick){
    if(tick%60==0&&std::getenv("PETARI_DIAG_PLACEMENT")){const TVec3f* m=MR::getPlayerPos();std::fprintf(stderr,"[diag-stat] tick=%llu pieces=%d starbits=%d mario=%.0f,%.0f,%.0f demo=%d\\n",tick,int(MR::getCoinNum()),int(MR::getStarPieceNum()),m->x,m->y,m->z,int(MR::isDemoActive()));}
    const char* at=std::getenv("PETARI_DIAG_TP");
    while(at&&*at){
        unsigned long long when=0;float x=0,y=0,z=0;int used=0;
        if(std::sscanf(at,"%llu:%f,%f,%f%n",&when,&x,&y,&z,&used)!=4)return;
        if(when==tick){TVec3f pos(x,y,z);MR::setPlayerPos(pos);std::fprintf(stderr,"[diag-tp] tick=%llu %.0f %.0f %.0f\\n",tick,x,y,z);}
        at+=used;if(*at==';')++at;
    }
}
""",
        "edits": [
            (b"        mPauseCtrl=new GameScenePauseControl(this);\n        initializeCompositionStarPool();\n",
             b"        mPauseCtrl=new GameScenePauseControl(this);\n"
             b"        if(std::getenv(\"PETARI_DIAG_PLACEMENT\")){auto* clear=new GameStageClearSequence();clear->initWithoutIter();mStageClearSeq=clear;}\n"
             b"        initializeCompositionStarPool();\n"),
            (b"        SceneFunction::executeMovementList();\n        ++tick;\n",
             b"        SceneFunction::executeMovementList();\n        ++tick;\n        diagTeleport(tick);\n"),
        ],
    },
    "PowerStar": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/MapObj/PowerStar.cpp",
        "object": "PowerStar.cpp.o",
        "edits": [
            (b'        MR::startBtp(pActor, "PowerStar");\n', b'        MR::startBtp(pActor, "PowerStarColor");\n'),
            (b'        MR::startBva(pActor, "PowerStar");\n', b'        MR::startBva(pActor, "PowerStarColor");\n'),
        ],
    },
    "ScreenUtil": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/hud-data-v29/ScreenUtil.sjis.cpp",
        "object": "ScreenUtil.o",
        "header": True,
        "edits": [
            (b"        ::getPlayTimerScene()->stop();\n", b"        if(" + DIAG + b")return;\n        ::getPlayTimerScene()->stop();\n"),
            (b"        return ::getPlayTimerScene()->isEndGlobalTimer();\n", b"        if(" + DIAG + b")return false;\n        return ::getPlayTimerScene()->isEndGlobalTimer();\n"),
            (b"        ::getPlayTimerScene()->startTimeUp();\n", b"        if(" + DIAG + b")return;\n        ::getPlayTimerScene()->startTimeUp();\n"),
        ],
    },
    "GameStageClearSequence": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Screen/GameStageClearSequence.cpp",
        "object": "GameStageClearSequence.cpp.o",
        "prefix": b"#include <cstdlib>\n#include <cstdio>\nnamespace NativeMarioFixture { void diagExitAfterStageClear(); }\n",
        "edits": [
            (b"    if (MR::isGreaterStep(this, ::sClearDemoWipeStepPowerStar) && !isWipeActive) {\n        MR::requestChangeStageAfterStageClear();\n",
             b"    if (MR::isGreaterStep(this, ::sClearDemoWipeStepPowerStar) && !isWipeActive) {\n"
             b"        if (" + DIAG + b") { std::fprintf(stderr,\"[diag-clear] etoile obtenue, sortie du niveau\\n\"); std::fflush(stderr); NativeMarioFixture::diagExitAfterStageClear(); return; }\n"
             b"        MR::requestChangeStageAfterStageClear();\n"),
        ],
    },
    "NativeCompositionKuribo": {
        "source": COMP / "native-generated-multi-host-v1/src/NativeCompositionKuribo.sjis.cpp",
        "object": "NativeCompositionKuribo.o",
        "recipe": "compile-kuribo.json",
        "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
        "edits": [
            (b'void need(bool v,const char* why){if(!v){',
             b'void need(bool v,const char* why){if(!v&&' + DIAG + b'){std::fprintf(stderr,"[diag-kuribo] %s\\n",why);return;}if(!v){'),
        ],
    },
    "Tico": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/NPC/Tico.cpp",
        "object": "Tico.cpp.o",
        "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
        "edits": [
            # G2 : pas de Common_Tico000, mais Tico_StarPiece%d (initMessage 0x80365C10).
            (b'    _174 = MR::createTalkCtrlDirect(this, rIter, "Common_Tico000", TVec3f(0.0f, 120.0f, 0.0f), nullptr);\n',
             b'    char starPiece[32];\n'
             b'    s32 starColor = 0;\n'
             b'    MR::getJMapInfoArg0NoInit(rIter, &starColor);\n'
             b'    if (starColor < 0 || (starColor >= 4 && starColor <= 6)) starColor = 0;\n'
             b'    MR::getJMapInfoArg4NoInit(rIter, &starColor);\n'
             b'    std::snprintf(starPiece, sizeof(starPiece), "Tico_StarPiece%d", int(starColor));\n'
             b'    _174 = MR::createTalkCtrlDirect(this, rIter, starPiece, TVec3f(0.0f, 120.0f, 0.0f), nullptr);\n'),
            (b'    _174 = MR::createTalkCtrlDirect(this, iter, "Common_Tico000", TVec3f(0.0f, 120.0f, 0.0f), nullptr);\n',
             b'    _174 = MR::createTalkCtrlDirect(this, iter, "Tico_StarPiece0", TVec3f(0.0f, 120.0f, 0.0f), nullptr);\n'),
            # Fin de dialogue : en G2 l'evenement du flux appelle killFunc. Le flux n'est pas encore
            # interprete, donc un Tico a SW_DEAD se metamorphose a la fin de son texte.
            (b"    if (mMsgCtrl != nullptr) {\n        MR::tryTalkNearPlayerAndStartTalkAction(this);\n    } else {\n        MR::tryStartTurnAction(this);\n    }\n",
             b"    if (mMsgCtrl != nullptr) {\n"
             b"        if (" + DIAG + b" && MR::isValidSwitchDead(this)) {\n"
             b"            if (MR::tryTalkNearPlayerAtEndAndStartTalkAction(this)) { std::fprintf(stderr,\"[diag-meta] %s\\n\",\"Tico\"); setNerve(_180); }\n"
             b"        } else {\n"
             b"            MR::tryTalkNearPlayerAndStartTalkAction(this);\n"
             b"        }\n"
             b"    } else {\n        MR::tryStartTurnAction(this);\n    }\n"),
            (b"Tico::Tico(const char", pathlib.Path(__file__).with_name("tico_rail.inc").read_bytes() + b"Tico::Tico(const char"),
            (b"    switch (_15C) {\n    case 5:\n",
             b"    if (" + DIAG + b") {\n"
             b"        if (_15C == 6 || _15C == 8) TicoRail::init(*this, rIter);\n"
             b"        else if (_15C == 3) setNerve(GET_NERVE(Tico, TicoNrvTalk));\n"
             b"        else if (_15C == 2) makeActorDead();\n"
             b"        else if (_15C == 7 && MR::isValidSwitchAppear(this)) pushNerve(GET_NERVE(Tico, TicoNrvAppear));\n"
             b"        return;\n"
             b"    }\n"
             b"    switch (_15C) {\n    case 5:\n"),
            (b"void Tico::init(const JMapInfoIter& rIter) {\n",
             b"void Tico::init(const JMapInfoIter& rIter) {\n"
             b"    if(" + DIAG + b"){s32 a[8]={-1,-1,-1,-1,-1,-1,-1,-1},id=-1;MR::getJMapInfoArg0NoInit(rIter,&a[0]);MR::getJMapInfoArg1NoInit(rIter,&a[1]);MR::getJMapInfoArg2NoInit(rIter,&a[2]);MR::getJMapInfoArg3NoInit(rIter,&a[3]);MR::getJMapInfoArg4NoInit(rIter,&a[4]);MR::getJMapInfoArg5NoInit(rIter,&a[5]);rIter.getValue<s32>(\"l_id\",&id);s32 cast=-1,msg=-1;rIter.getValue<s32>(\"CastId\",&cast);rIter.getValue<s32>(\"MessageId\",&msg);std::fprintf(stderr,\"[diag-tico] id=%d args=%d,%d,%d,%d,%d,%d msg=%d cast=%d rail=%d\\n\",id,a[0],a[1],a[2],a[3],a[4],a[5],msg,cast,0);std::fflush(stderr);}\n"),
            (b"        MR::offRootNodeAutomatic(mMsgCtrl);\n", b"        if (mMsgCtrl) MR::offRootNodeAutomatic(mMsgCtrl);\n"),
        ],
    },
    "SceneFlow": {
        "source": COMP / "scenario-super-spin-driver-v1/scene-flow-v1/src/SceneFlow.cpp",
        "object": "SceneFlow.o",
        "recipe": "compile-sceneflow.json",
        "prefix": b"""#include <cstdlib>
#include <cstdint>
#include <cstddef>
static struct DiagFlow { const void* owner; const unsigned char* flw; } diagFlows[32];
static void diagRemember(const void* owner,const unsigned char* flw){
    for(auto& row:diagFlows) if(!row.owner||row.owner==owner){row.owner=owner;row.flw=flw;return;}
}
static const unsigned char* diagFlw(const void* owner){
    for(auto& row:diagFlows) if(row.owner==owner) return row.flw;
    return nullptr;
}
static int diagBe16(const unsigned char* p){return (p[0]<<8)|p[1];}
// Premier message atteint depuis une entree : noeuds de 12 octets, table de branches apres.
static int diagFirstMessage(const unsigned char* flw,int node){
    if(!flw) return -1;
    const int nodes=diagBe16(flw),branches=diagBe16(flw+2);
    for(int step=0;step<64&&node>=0&&node<nodes;++step){
        const unsigned char* n=flw+8+node*12;
        const int type=diagBe16(n);
        if(type==1) return diagBe16(n+6);
        if(type==4) node=diagBe16(n+4);
        else if(type==2){
            const int slot=diagBe16(n+8);
            if(slot>=branches) return -1;
            node=diagBe16(flw+8+nodes*12+slot*2);
        } else if(type==3){
            const int next=diagBe16(n+8);
            if(next==0xffff) return -1;
            node=next;
        } else return -1;
    }
    return -1;
}
""",
        "edits": [
            (b"    mFen = fen; mFenSize = fenSize;\n",
             b"    diagRemember(this,flw);\n    mFen = fen; mFenSize = fenSize;\n"),
            (b"    std::int32_t entry=-1;\n    auto status=flow.find(label,entry);\n    if(status!=Status::Ok) return status;\n    if(entry!=-1) return Status::UnsupportedFlow;\n    const bool legacy002=",
             b"    std::int32_t entry=-1;\n    auto status=flow.find(label,entry);\n"
             b"    if(" + DIAG + b") {\n"
             b"        DirectView found;\n"
             b"        if(status==Status::Ok&&entry!=-1) {\n"
             b"            found.index=diagFirstMessage(diagFlw(&flow),entry);\n"
             b"            if(found.index<0) return Status::UnsupportedFlow;\n"
             b"        } else if(message.findIndex(label,found.index)!=galaxy2::lms::Status::Ok) return Status::MissingText;\n"
             b"        if(message.text(found.index,found.text)!=galaxy2::lms::Status::Ok) return Status::MissingText;\n"
             b"        if(message.attribute(found.index,found.attribute)!=galaxy2::lms::Status::Ok) return Status::MissingAttribute;\n"
             b"        out=found;\n"
             b"        return Status::Ok;\n"
             b"    }\n"
             b"    if(status!=Status::Ok) return status;\n    if(entry!=-1) return Status::UnsupportedFlow;\n    const bool legacy002="),
        ],
    },
    "NativeCompositionAvatarBoundary": {
        "source": pathlib.Path('/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-first-world-terrain-v1/original-stage-composition-v1/yoshi-fruit-avatar-boundary-v1/direct-position-v5/src/NativeCompositionAvatarBoundary.cpp'),
        "object": "NativeCompositionAvatarBoundary.o",
        "recipe": 'compile-boundary.json',
        "header": True,
        "edits": [
            (b"void requireDirectMarioPosition() {\n", b"void requireDirectMarioPosition() {\n    if(" + DIAG + b")return;\n"),
        ],
    },
    "SuperSpinDriver": {
        "source": COMP / "common-normal-spin-driver-v1/cpu-v2-owner/src/SuperSpinDriver.sjis.cpp",
        "object": "SuperSpinDriver.o",
        "recipe": 'compile-sdi.json',
        "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
        "edits": [
            (b"void SuperSpinDriver::initShootPathDraw(const JMapInfoIter& rIter) {\n",
             b"void SuperSpinDriver::initShootPathDraw(const JMapInfoIter& rIter) {\n"
             b"    if(" + DIAG + b"){TVec3f a,b;mShootPath->calcPosition(&a,0.5f);mShootPath->calcPosition(&b,1.0f);s32 id=-1;rIter.getValue<s32>(\"l_id\",&id);\n"
             b"        std::fprintf(stderr,\"[diag-route] id=%d depart=%.0f,%.0f,%.0f milieu=%.0f,%.0f,%.0f arrivee=%.0f,%.0f,%.0f long=%.0f parabole=%d\\n\",id,mPosition.x,mPosition.y,mPosition.z,a.x,a.y,a.z,b.x,b.y,b.z,mShootPath->getTotalLength(),int(mShootPath->mUsesParabolic));}\n"),
            (b"void SuperSpinDriver::initAppearState(const JMapInfoIter& rIter) {\n",
             b"void SuperSpinDriver::initAppearState(const JMapInfoIter& rIter) {\n    s32 diagId=-1;rIter.getValue<s32>(\"l_id\",&diagId);\n    if(" + DIAG + b"&&diagId==86){makeActorAppeared();return;}\n"),
        ],
    },
}



# G2 placement messages use an actor prefix plus the three-digit MessageId.
# Reuse TalkNodeCtrl::createFlowNode's existing formatter, keeping root automation.
PATCHES["SuperSpinDriver"]["edits"].append((
    b'            mNativeG2->talk=MR::createTalkCtrlDirectOnRootNodeAutomatic(this,rIter,"SuperSpinDriver",TVec3f(0,150,0),nullptr);\n',
    b'            mNativeG2->talk=MR::createTalkCtrl(this,rIter,"SuperSpinDriver",TVec3f(0,150,0),nullptr);\n'
    b'            MR::onRootNodeAutomatic(mNativeG2->talk);\n'))
# A missing message is a construction failure, not a usable empty controller.
PATCHES["TalkNodeCtrl"]["edits"] = [(old, new.replace(
    b'        if(status!=NativeSceneMessages::Status::Ok&&std::getenv("PETARI_DIAG_PLACEMENT")){*pCameraInf=new ActorCameraInfo(rIter);return;}\n', b''))
    for old, new in PATCHES["TalkNodeCtrl"]["edits"]]

# Diagnostic observation only: original state transitions and player input remain intact.
PATCHES["SuperSpinDriver"]["edits"] += [
    (f"void SuperSpinDriver::exe{state}() {{\n".encode(),
     (f"void SuperSpinDriver::exe{state}() {{\n"
      f'    if(std::getenv("PETARI_DIAG_SPIN_TRACE") && MR::isFirstStep(this)) OSReport("[diag-spin] state={state} actor=%p bind=%p pos=%.1f,%.1f,%.1f flight=%d\\n",this,mBindActor,mPosition.x,mPosition.y,mPosition.z,mFlightTime);\n').encode())
    for state in ("Wait", "Capture", "ShootStart", "Shoot", "CoolDown")
]
PATCHES["SuperSpinDriver"]["edits"].append((
    b"        _148=PI*MR::normalize(getNerveStep(),_158,_15C);\n",
    b'        if(std::getenv("PETARI_DIAG_SPIN_TRACE") && getNerveStep()%30==0) OSReport("[diag-spin-path] step=%d rate=%.3f pos=%.1f,%.1f,%.1f\\n",getNerveStep(),rate,_C4.x,_C4.y,_C4.z);\n'
    b"        _148=PI*MR::normalize(getNerveStep(),_158,_15C);\n"))


# Cross-frame observer runs from the fixture even if actor movement is clipped.
PATCHES["SuperSpinDriver"]["edits"].append((
    b"void SuperSpinDriver_FORCE_MATCH_SDATA2() {\n",
    b'static SuperSpinDriver* diagBoundDriver=nullptr;\n'
    b'void diagObserveBoundDriver(){if(diagBoundDriver)OSReport("[diag-spin-owner] step=%d dead=%d clipped=%d bind=%p\\n",diagBoundDriver->getNerveStep(),MR::isDead(diagBoundDriver),MR::isClipped(diagBoundDriver),diagBoundDriver->mBindActor); }\n'
    b"void SuperSpinDriver_FORCE_MATCH_SDATA2() {\n"))
PATCHES["SuperSpinDriver"]["edits"].append((
    b"void SuperSpinDriver::exeShootStart() {\n",
    b'void SuperSpinDriver::exeShootStart() {\n    if(std::getenv("PETARI_DIAG_SPIN_TRACE"))diagBoundDriver=this;\n'))
PATCHES["NativeMarioFixture"]["prefix"] = PATCHES["NativeMarioFixture"]["prefix"].replace(
    b'static void diagTeleport(unsigned long long tick){\n',
    b'void diagObserveBoundDriver();\nstatic void diagTeleport(unsigned long long tick){\n'
    b'    if(tick%60==0&&std::getenv("PETARI_DIAG_SPIN_TRACE"))diagObserveBoundDriver();\n')


# G2 prepTalk (0x80379700): short automatic talks retain clipping protection.
PATCHES["TalkDirector"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/talk-profile-v26/TalkDirector.sjis.cpp",
    "object": "TalkDirector.o",
    "edits": [(b"    mIsInvalidClipping = MR::isInvalidClipping(pCtrl->mHostActor);\n",
               b"    mIsInvalidClipping = (!arg2 && TalkFunction::isShortTalk(pCtrl)) || MR::isInvalidClipping(pCtrl->mHostActor);\n")],
}

PATCHES.update({
    "NativeLmsHolder": {
        "source": COMP / "scene-message-flow-msbf-v1/src/NativeLmsHolder.sjis.cpp",
        "object": "NativeLmsHolder.o",
        "recipe": "compile-lms.json",
        "header": True,
        "edits": [
            (b"    const char** zoneNames=nullptr;\n",
             b"    const char** zoneNames=nullptr;\n    File* diagFiles=nullptr;\n    std::size_t diagCount=0;\n    File* diagZone[64]{};\n"),
            (b"    freeFile(scene->root.text);\n",
             b"    freeFile(scene->root.text);\n"
             b"    for(std::size_t i=0;i<scene->diagCount;++i) freeFile(scene->diagFiles[i].text);\n"
             b"    delete[] scene->diagFiles;\n"),
            (b"    if(status!=Status::Ok) { dispose(staged); return status; }\n    staged->live=true;\n",
             b"    if(status!=Status::Ok) { dispose(staged); return status; }\n"
             b"    if(" + DIAG + b") {\n"
             b"        staged->diagFiles=new File[count+commonCount];\n"
             b"        for(std::int32_t i=1;i<count&&i<64;++i) {\n"
             b"            char logical[128],path[256],member[128];\n"
             b"            std::snprintf(logical,sizeof(logical),\"/MessageData/%s.arc\",staged->zoneNames[i]);\n"
             b"            std::snprintf(member,sizeof(member),\"%s.msbt\",staged->zoneNames[i]);\n"
             b"            if(localize(path,sizeof(path),logical)!=Status::Ok) continue;\n"
             b"            JKRArchive* zone=MR::mountArchive(path,heap);\n"
             b"            if(!zone) continue;\n"
             b"            File& file=staged->diagFiles[staged->diagCount++];\n"
             b"            ::initialize(file.text,zone,staged->zoneNames[i],member);\n"
             b"            if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);\n"
             b"            staged->diagZone[i]=&file;\n"
             b"        }\n"
             b"        JKRArcFinder* finder=common->getFirstFile(\"/\");\n"
             b"        while(finder&&finder->mHasMoreFiles) {\n"
             b"            if(!finder->mFileIsFolder&&std::strstr(finder->mName,\".msbt\")) {\n"
             b"                File& file=staged->diagFiles[staged->diagCount++];\n"
             b"                ::initialize(file.text,common,\"/MessageData/SceneCommonMessage.arc\",finder->mName);\n"
             b"                if(file.text.flowBytes) file.flow.initialize(file.text.flowBytes,file.text.flowSize);\n"
             b"            }\n"
             b"            finder->findNextFile();\n"
             b"        }\n"
             b"        delete finder;\n"
             b"    }\n"
             b"    staged->live=true;\n"),
            (b"    if(!scene || !scene->live || binding.file!=&scene->root) return Status::StaleBinding;\n",
             b"    if(!scene || !scene->live || (binding.file!=&scene->root&&!" + DIAG + b")) return Status::StaleBinding;\n"),
            (b"    if(zone!=0) return Status::UnsupportedFile;\n    auto* scene=owner.mNativeLms->scene;\n",
             b"    auto* scene=owner.mNativeLms->scene;\n"
             b"    if(" + DIAG + b") {\n"
             b"        File* first=zone>0&&zone<64?scene->diagZone[zone]:nullptr;\n"
             b"        const std::size_t tries=2+scene->diagCount;\n"
             b"        for(std::size_t i=0;i<tries;++i) {\n"
             b"            File* file=i==0?first:i==1?&scene->root:&scene->diagFiles[i-2];\n"
             b"            if(!file) continue;\n"
             b"            TalkMessageInfo found=out;\n"
             b"            if(directInfo(*file,label,found)==Status::Ok) { binding={file,token.epoch}; out=found; return Status::Ok; }\n"
             b"        }\n"
             b"        return Status::MissingText;\n"
             b"    }\n"
             b"    if(zone!=0) return Status::UnsupportedFile;\n"),
            (b"    if(resolve(scene->root.text,pointer,out)) return true;\n",
             b"    if(resolve(scene->root.text,pointer,out)) return true;\n"
             b"    for(std::size_t i=0;i<scene->diagCount;++i) if(resolve(scene->diagFiles[i].text,pointer,out)) return true;\n"),
        ],
    },
    "MessageUtil": {
        "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/pointer-picture-v17/MessageUtil.sjis.cpp",
        "object": "MessageUtil.o",
        "edits": [
            (b'        PetariNative::rejectMsbtSemanticTags(pMessage,"MR::getNextMessagePage");\n',
             b'        galaxy2::message::Text msbt{};\n'
             b'        if(PetariNative::msbtSuffix(pMessage,msbt)) {\n'
             b'            std::size_t offset=0;\n'
             b'            while(true) {\n'
             b'                bool next=false;\n'
             b'                if(galaxy2::message::isNextTag(msbt,offset,next)!=galaxy2::message::Status::Ok) return nullptr;\n'
             b'                if(next) {\n'
             b'                    std::size_t after=offset;\n'
             b'                    if(galaxy2::message::skipTag(msbt,offset,after)!=galaxy2::message::Status::Ok) return nullptr;\n'
             b'                    if(after<msbt.unitCount&&msbt.units[after]==0x0a) ++after;\n'
             b'                    return reinterpret_cast<const PetariChar16*>(msbt.units+after);\n'
             b'                }\n'
             b'                galaxy2::message::Token token;\n'
             b'                if(galaxy2::message::readToken(msbt,offset,token)!=galaxy2::message::Status::Ok) return nullptr;\n'
             b'                offset+=token.consumedUnits;\n'
             b'            }\n'
             b'        }\n'),
        ],
    },
    "AuroraShader": {
        "source": pathlib.Path('/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/build-v2/native/gx/stages/shader.cpp'),
        "object": "",
        "add": True,
        "recipe": "compile-aurora.json",
        "edits": [
            (b'    UNLIKELY FATAL("unmapped vtx attr {}", underlying(attr));\n',
             b'    if (attr >= GX_VA_TEX0 && attr <= GX_VA_TEX7) {\n'
             b'      // Attribut de texture absent du format de sommet : coordonnees nulles.\n'
             b'      return "vec2f(0.0, 0.0)"s;\n'
             b'    }\n'
             b'    UNLIKELY FATAL("unmapped vtx attr {}", underlying(attr));\n'),
        ],
    },
    "SwitchArea": {
        "source": COMP / "switch-area-binding-v1/scenario-profile-v1/src/SwitchArea.sjis.cpp",
        "object": "SwitchArea.o",
        "recipe": "compile-switch.json",
        "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
        "edits": [
            (b"    if (bVar1 && isInVolume(*MR::getPlayerPos())) {\n",
             b"    if (" + DIAG + b") { static int seen=0; if (isInVolume(*MR::getPlayerPos()) && seen++<40) std::fprintf(stderr,\"[diag-area] args=%d,%d,%d switchB=%d sol=%d\\n\",int(mObjArg0),int(mObjArg1),int(mObjArg2),int(isValidSwitchB()),int(MR::isOnGroundPlayer())); }\n"
             b"    if (bVar1 && isInVolume(*MR::getPlayerPos())) {\n"),
            (b"void SwitchArea::movement() {\n    if (!isUpdate()) {\n",
             b"void SwitchArea::movement() {\n"
             b"    if (" + DIAG + b") { static int tick=0; if (tick++==600) { std::fprintf(stderr,\"[diag-area0] args=%d,%d,%d valideA=%d\\n\",int(mObjArg0),int(mObjArg1),int(mObjArg2),int(isValidSwitchA())); } }\n"
             b"    if (!isUpdate()) {\n"),
        ],
    },
    "LiftFlower": {
        "source": RUN / "LiftFlower.src.cpp",
        "object": "",
        "add": True,
        "edits": [],
    },
    "NativeCompositionSpinSwitchArea": {
        "source": COMP / "scenario-cloud-tunnel-v1/thread-handoff-v1/cpu-v1/src/NativeCompositionSpinSwitchArea.sjis.cpp",
        "object": "NativeCompositionSpinSwitchArea.o",
        "recipe": 'compile-spinarea.json',
        "prefix": b"#include <cstdlib>\n",
        "edits": [
            (b'void need(bool b,const char* why){if(!b)OSPanic(',
             b'void need(bool b,const char* why){if(' + DIAG + b')return;if(!b)OSPanic('),
        ],
    },
})
# G2 : 0x804638B0 et 0x80463D10. L'animation Color s'arrête à l'image 0 ; l'image 1, verte, est réservée aux étoiles vertes.
PATCHES["CinemaFrame"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Screen/CinemaFrame.cpp",
    "object": "CinemaFrame.cpp.o",
    "edits": [
        (b'    initLayoutManager("CinemaFrame", 1);\n', b'    initLayoutManager("CinemaFrame", 2);\n'),
        (b'    LayoutActor::appear();\n    setNerve(GET_NERVE(CinemaFrame, CinemaFrameNrvScreenToFrame));\n',
         b'    LayoutActor::appear();\n    MR::startAnim(this, "Color", 1);\n    MR::setAnimFrameAndStop(this, 0.0f, 1);\n    setNerve(GET_NERVE(CinemaFrame, CinemaFrameNrvScreenToFrame));\n'),
    ],
}
# 0x80463... : SetString(pStr, pos) mesure le texte avec wcslen, et une balise MSBT contient des 0000.
# Le texte est copié avec sa vraie longueur, jusqu'au saut de page (groupe 1, type 1) ; CustomTagProcessor traite les balises.
PATCHES["TalkTextFormer"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/NPC/TalkTextFormer.cpp",
    "object": "TalkTextFormer.cpp.o",
    "prefix": b"#include <cstdlib>\n#include \"Game/Screen/LayoutActor.hpp\"\n#include \"Game/Screen/LayoutManager.hpp\"\n",
    "edits": [
        (b'void TalkTextFormer::formMessage(const PetariChar16* pMessage, s32 mode) {\n',
         b'static u16 diagMsbtPageLength(const PetariChar16* pMessage) {\n'
         b'    const PetariChar16* in = pMessage;\n'
         b'    while (*in != 0) {\n'
         b'        if (*in != 0xe) { ++in; continue; }\n'
         b'        if (in[1] == 1 && in[2] == 1) break;\n'
         b'        in += 4 + (in[3] >> 1);\n'
         b'    }\n'
         b'    return static_cast<u16>(in - pMessage);\n'
         b'}\n'
         b'static void diagSetMsbtRecursive(LayoutActor* pActor, const char* pPaneName, const PetariChar16* pMessage, u16 length) {\n'
         b'    nw4r::lyt::Pane* pPane = pActor->getLayoutManager()->getPane(pPaneName);\n'
         b'    if (pPane == nullptr) return;\n'
         b'    if (nw4r::lyt::TextBox* pTextBox = nw4r::ut::DynamicCast<nw4r::lyt::TextBox*>(pPane)) pTextBox->SetString(pMessage, 0, length);\n'
         b'    for (nw4r::lyt::PaneList::Iterator it = pPane->GetChildList().GetBeginIter(); it != pPane->GetChildList().GetEndIter(); ++it) diagSetMsbtRecursive(pActor, it->mName, pMessage, length);\n'
         b'}\n\n'
         b'void TalkTextFormer::formMessage(const PetariChar16* pMessage, s32 mode) {\n'),
        (b'    MR::setTextBoxMessageRecursive(mHostActor, mPaneName, mMsg);\n    MR::initTagProcessorRecursive(mHostActor, mPaneName, _8);\n}\n\nvoid TalkTextFormer::setArg',
         b'    if (std::getenv("PETARI_DIAG_PLACEMENT") && mMsg != nullptr) {\n'
         b'        diagSetMsbtRecursive(mHostActor, mPaneName, mMsg, diagMsbtPageLength(mMsg));\n'
         b'    } else {\n'
         b'        MR::setTextBoxMessageRecursive(mHostActor, mPaneName, mMsg);\n'
         b'    }\n'
         b'    MR::initTagProcessorRecursive(mHostActor, mPaneName, _8);\n}\n\nvoid TalkTextFormer::setArg'),
    ],
}
# La palette G2 compte 8 couleurs ; le garde-fou n'en acceptait que 2 et bloquait les messages du niveau.
_ct = "macio-first-world-terrain-v1/original-stage-composition-v1/scenario-super-spin-driver-v1/color-tag-v1/cpu-v1"
PATCHES["CustomTagProcessor"] = {
    "source": WORK / _ct / "src/CustomTagProcessor.sjis.cpp",
    "object": "CustomTagProcessor.o",
    "recipe": "compile-ctp.json",
    "edits": [
        # countMessageChar s'arrête au premier 0000 d'une balise : le fondu finissait après quelques lettres.
        (b'    mAlphaCtrl.init(MR::countMessageChar(mTextBox->mTextBuf), speed, interval, startDelay, endDelay);\n',
         b'    mAlphaCtrl.init(mTextBox->mTextLen, speed, interval, startDelay, endDelay);\n'),
        (b'!supported(tag.getGroup(),tag.getTag(),tag.getParamLength(),value))',
         b'!(tag.getGroup()==0&&tag.getTag()==3&&tag.getParamLength()==2&&(value<8||value==0xffffu)))'),
        (b'#include "NativeSourceColorPolicy.hpp"', b'#include "' + str(WORK / _ct / "include/NativeSourceColorPolicy.hpp").encode() + b'"'),
    ],
}
# Effets G1 absents des données G2 : ignorés au lieu de planter dans EffectKeeper::createEmitter.
for _name in ("BenefitItemLifeUp", "BenefitItemInvincible"):
    PATCHES[_name] = {
        "source": WORK / f"macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/MapObj/{_name}.cpp",
        "object": f"{_name}.cpp.o",
        "prefix": b'#include "Game/Util/EffectUtil.hpp"\n',
        "edits": [],
        "all": [(b"MR::emitEffect(this, str);", b"if (MR::isRegisteredEffect(this, str)) MR::emitEffect(this, str);")],
    }
# Gardes de l'ancienne méthode : pièces de groupe et Star Bits placés, refusés seulement faute de portage.
PATCHES["CoinHolder"] = {
    "source": COMP / "composition-placed-coin-v1/consumer-v1/src/CoinHolder.sjis.cpp",
    "object": "CoinHolder.o",
    "recipe": "compile-coinholder.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [(b"        const bool composition=NativeCompositionCoinPool::requested();\n        if (composition) {\n            if (!pCoin || pNameObj!=pCoin) OSPanic(",
               b"        const bool composition=NativeCompositionCoinPool::requested();\n        if (composition && !(" + DIAG + b" && pNameObj!=pCoin)) {\n            if (!pCoin || pNameObj!=pCoin) OSPanic("),
              (b"        if (composition) NativeCompositionPlacedCoin::afterSelfDeclaration(*pCoin);\n",
               b"        if (composition && !(" + DIAG + b" && pNameObj!=pCoin)) NativeCompositionPlacedCoin::afterSelfDeclaration(*pCoin);\n")],
}
PATCHES["StarPiece"] = {
    "source": COMP / "common-normal-takobo-v1/scene-pool-init-v1/generated/StarPiece.cpp",
    "object": "StarPiece.o",
    "recipe": "compile-starpiece.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b"        if(MR::isValidInfo(rIter))OSPanic(__FILE__,__LINE__,\"composition pool init cannot accept a placed/group StarPiece",
         b"        if(MR::isValidInfo(rIter)&&!" + DIAG + b")OSPanic(__FILE__,__LINE__,\"composition pool init cannot accept a placed/group StarPiece"),
        (b"\n        NativeKuriboPickups::preflightStarInit(*this);\n    } else if(NativeKuriboPickups::inProfile()){\n",
         b"\n        if(!(MR::isValidInfo(rIter)&&" + DIAG + b"))NativeKuriboPickups::preflightStarInit(*this);\n    } else if(NativeKuriboPickups::inProfile()){\n"),
    ],
}
# G2 0x8048F970 : le titre de mission reste actif pendant une démo, sinon il se fige derrière le dialogue du Tico.
PATCHES["ScenarioTitle"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/Screen/ScenarioTitle.cpp",
    "object": "ScenarioTitle.cpp.o",
    "prefix": b'#include "Game/Util/DemoUtil.hpp"\n',
    "edits": [(b'    initLayoutManager("StageTitle", 1);\n    kill();\n',
               b'    initLayoutManager("StageTitle", 1);\n    MR::registerDemoSimpleCastAll(this);\n    kill();\n')],
}
# Interblocage : le fil de scène gardait le verrou du tas pendant createAndAdd, qui attend le fil principal, lequel attend ce verrou.
PATCHES["ImageEffectResource"] = {
    "source": COMP / "scenario-depth-of-field-area-v1/renderer-v2/root-delta-v3/generated/src/ImageEffectResource.cpp",
    "object": "ImageEffectResource.o",
    "recipe": "compile-imageeffect.json",
    "edits": [(b"    MR::CurrentHeapRestorer sourceSceneHeap(MR::getSceneHeapGDDR3());\n    // The Context guard",
               b"    {MR::CurrentHeapRestorer sourceSceneHeapTextures(MR::getSceneHeapGDDR3());\n    // The Context guard"),
              (b'    if (!source.gradientsArchive) {\n        source.gradientsArchive = MR::createAndAddResourceHolder("PostFog.arc");\n',
               b'    }\n    const bool needPostFog = !source.gradientsArchive;\n'
               b'    if (needPostFog) source.gradientsArchive = MR::createAndAddResourceHolder("PostFog.arc");\n'
               b'    MR::CurrentHeapRestorer sourceSceneHeap(MR::getSceneHeapGDDR3());\n'
               b'    if (needPostFog) {\n')],
}
# Fin du vol d'introduction : notifyEndScenarioStarter pose l'état d'action de GameScene, qui saute la boucle du port.
PATCHES["NativeMarioFixture"]["edits"].append((
    b"    void calcAnim() override {\n",
    b"    void calcAnim() override {\n"
    b"        static bool diagStarterEnded=false;\n"
    b"        if(!diagStarterEnded&&!isNerve(&action)&&" + DIAG + b"){diagStarterEnded=true;setNerve(&action);}\n"))
PATCHES["DinoPackunBaby"] = {
    "source": RUN / "DinoPackunBaby.src.cpp",
    "object": "",
    "add": True,
    "edits": [],
}
PATCHES["StarPieceCluster"] = {
    "source": RUN / "StarPieceCluster.src.cpp",
    "object": "",
    "add": True,
    "edits": [],
}
PATCHES["NameObjFactory"]["prefix"] = b"class NameObj;\nNameObj* createDiagLiftFlower(const char*);\nNameObj* createDiagDinoPackunBaby(const char*);\nNameObj* createDiagStarPieceCluster(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (NativeOriginalStageComposition::requested() && MR::isEqualString(pName, "KickStone")) {\n',
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "LiftFlower")) {\n'
    b'                static const Name2CreateFunc sourceLift = {"LiftFlower", createDiagLiftFlower, "LiftFlower"};\n'
    b'                return &sourceLift;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "DinoPackunBaby")) {\n'
    b'                static const Name2CreateFunc sourceBaby = {"DinoPackunBaby", createDiagDinoPackunBaby, "DinoPackunBaby"};\n'
    b'                return &sourceBaby;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "StarPieceCluster")) {\n'
    b'                static const Name2CreateFunc sourceCluster = {"StarPieceCluster", createDiagStarPieceCluster, "StarPieceCluster"};\n'
    b'                return &sourceCluster;\n'
    b'            }\n'
    b'            if (NativeOriginalStageComposition::requested() && MR::isEqualString(pName, "KickStone")) {\n'))


# PlantA : toutes les formes du niveau, récompenses directes (mêmes appels que Rewards::emit).
PATCHES["NativeCompositionPlant"] = {
    "source": COMP / "common-normal-cut-bush-v1/src/NativeCompositionPlant.sjis.cpp",
    "object": "NativeCompositionPlant.o",
    "recipe": "compile-plant.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b'phase();require(model&&(!std::strcmp(model,"PlantA00")||!std::strcmp(model,"PlantA07")||!std::strcmp(model,"PlantA08")),"foreign Plant model");',
         b'phase();require(model&&(' + DIAG + b'||!std::strcmp(model,"PlantA00")||!std::strcmp(model,"PlantA07")||!std::strcmp(model,"PlantA08")),"foreign Plant model");'),
        (b'    mRewards=NativeCompositionPlantRewards::begin(*this,rIter,quota,itemType==1);\n',
         b'    if(!' + DIAG + b')mRewards=NativeCompositionPlantRewards::begin(*this,rIter,quota,itemType==1);\n'),
        (b'    NativeCompositionPlantRewards::finish(*mRewards,*this,members,mMemberCount);\n',
         b'    if(mRewards)NativeCompositionPlantRewards::finish(*mRewards,*this,members,mMemberCount);\n'),
        (b'    const char* model=NativeOriginalStageComposition::sourcePlantGroupArchive("PlantA",mShape);\n',
         b'    const char* model=NativeOriginalStageComposition::sourcePlantGroupArchive("PlantA",mShape);\n'
         b'    if(' + DIAG + b'){char* diagModel=new char[16];std::snprintf(diagModel,16,"PlantA%02d",int(mShape<0?0:mShape));model=diagModel;std::fprintf(stderr,"[diag-plant] %s n=%d item=%d type=%d\\n",model,int(mMemberCount),int(mItemCount),int(mItemType));}\n'),
        (b'        NativeCompositionPlantRewards::emit(*pGroup->mRewards,*pGroup,*this);\n',
         b'        if(pGroup->mRewards)NativeCompositionPlantRewards::emit(*pGroup->mRewards,*pGroup,*this);\n'
         b'        else if(pGroup->mItemType==1)MR::appearStarPiece(pGroup,mPosition,1,10.0f,40.0f,false);\n'
         b'        else MR::appearCoinPop(pGroup,mPosition,1);\n'),
        (b'if(MR::isSensorPlayerOrRide(pReceiver))require(MR::isSensorPlayer(pReceiver),"Unsupported Yoshi/ride Plant contact before effects");',
         b'if(!' + DIAG + b'&&MR::isSensorPlayerOrRide(pReceiver))require(MR::isSensorPlayer(pReceiver),"Unsupported Yoshi/ride Plant contact before effects");'),
        (b'if(MR::isMsgPlayerHipDrop(msg)){require(sender&&MR::isSensorPlayer(sender),"Unsupported non-normal Player hip-drop source");}',
         b'if(!' + DIAG + b'&&MR::isMsgPlayerHipDrop(msg)){require(sender&&MR::isSensorPlayer(sender),"Unsupported non-normal Player hip-drop source");}'),
        (b'    NativeCompositionPlantRewards::invalidate(mRewards,*this);\n',
         b'    if(mRewards)NativeCompositionPlantRewards::invalidate(mRewards,*this);\n'),
    ],
    "all": [
        (b'    NativeCompositionPlantRewards::requireCurrent(mRewards,*this);\n',
         b'    if(mRewards)NativeCompositionPlantRewards::requireCurrent(mRewards,*this);\n'),
    ],
}


# Takobo : le placement précède Mario dans la scène diagnostic, Mario est donc lu au moment de l'usage.
TAKOBO = pathlib.Path('/Users/nico/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/takobo-family-expansion-v1/positions-provider-v1/source-v1/src')
PATCHES["NativeTakoboComponents"] = {
    "source": TAKOBO / "NativeTakoboComponents.sjis.cpp",
    "object": "NativeTakoboComponents.o",
    "recipe": "compile-takobo-components.json",
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
    "edits": [
        (b'auto life=NativeMarioFixture::observeLifecycle();require(life.stable&&life.generation&&life.init2Returned&&life.actorPresent,"actual Mario lifecycle not adopted before native Takobo");',
         b'auto life=NativeMarioFixture::observeLifecycle();require(' + DIAG + b'||(life.stable&&life.generation&&life.init2Returned&&life.actorPresent),"actual Mario lifecycle not adopted before native Takobo");'),
        (b'require(root&&root->mZoneID==0&&equal(root->_A8,"IslandFleetGalaxy")&&mario&&MR::isPlayerElementModeNormal(),"actual root/normal Mario required before Takobo init");',
         b'require(root&&root->mZoneID==0&&equal(root->_A8,"IslandFleetGalaxy")&&(' + DIAG + b'||(mario&&MR::isPlayerElementModeNormal())),"actual root/normal Mario required before Takobo init");'),
        (b' require(MR::getStageDataHolder()==root&&MR::getMarioHolder()&&MR::getMarioHolder()->getMarioActor()==mario&&MR::isPlayerElementModeNormal(),"normal avatar/root identity changed");\n',
         b' if(' + DIAG + b'){auto* mh=MR::getMarioHolder();const_cast<Profile*>(this)->mario=mh?mh->getMarioActor():nullptr;}\n'
         b' require(' + DIAG + b'||(MR::getStageDataHolder()==root&&MR::getMarioHolder()&&MR::getMarioHolder()->getMarioActor()==mario&&MR::isPlayerElementModeNormal()),"normal avatar/root identity changed");\n'),
        (b' if(NativeOriginalStageComposition::sourceScenarioTakoboPlacement(row)){initScenario(actor,row);return;}\n',
         b' const bool diag=' + DIAG + b'!=nullptr;\n'
         b' if(!diag&&NativeOriginalStageComposition::sourceScenarioTakoboPlacement(row)){initScenario(actor,row);return;}\n'),
        (b' require(NativeOriginalStageComposition::inspectCommonTakobo(row,fields)==NativeOriginalStageComposition::TakoboBindingStatus::Qualified,"unqualified original Takobo placement");\n',
         b' require(diag||NativeOriginalStageComposition::inspectCommonTakobo(row,fields)==NativeOriginalStageComposition::TakoboBindingStatus::Qualified,"unqualified original Takobo placement");\n'),
        (b' auto* holder=MR::createAndAddResourceHolder(model);require(holder,"actual model resource holder missing");return holder;\n',
         b' char diagArc[64];std::snprintf(diagArc,sizeof(diagArc),"%s.arc",model);\n'
         b' auto* holder=MR::createAndAddResourceHolder(' + DIAG + b'?diagArc:model);require(holder,"actual model resource holder missing");return holder;\n'),
        (b' require(receiver&&receiver->mHost==p.mario&&receiver->mType==ATYPE_PLAYER&&(receiver==p.mario->getSensor("body")||receiver==p.mario->getSensor("dummy")),"Unsupported Ink contact: only actual normal Mario body/dummy admitted");\n',
         b' require(' + DIAG + b'||(receiver&&receiver->mHost==p.mario&&receiver->mType==ATYPE_PLAYER&&(receiver==p.mario->getSensor("body")||receiver==p.mario->getSensor("dummy"))),"Unsupported Ink contact: only actual normal Mario body/dummy admitted");\n'),
        (b' require(MR::getPlacedZoneId(row)==0&&row.mIndex==4,"late native placement owner differs");\n',
         b' require(diag||(MR::getPlacedZoneId(row)==0&&row.mIndex==4),"late native placement owner differs");\n'),
    ],
}


PATCHES["NativeTakoboBehavior"] = {
    "source": TAKOBO / "NativeTakoboBehavior.sjis.cpp",
    "object": "NativeTakoboBehavior.o",
    "recipe": "compile-takobo-behavior.json",
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
    "edits": [
        (b'void afterPlacement(Takobo& a){auto& p=current(a);TVec3f up;MR::calcUpVec(&up,&a);if(MR::getFirstPolyOnLineToMap(&a.mPosition,nullptr,a.mPosition+up*500.0f,-up*500.0f))p.home=a.mPosition;}',
         b'void afterPlacement(Takobo& a){auto& p=current(a);TVec3f up;MR::calcUpVec(&up,&a);if(MR::getFirstPolyOnLineToMap(&a.mPosition,nullptr,a.mPosition+up*500.0f,-up*500.0f))p.home=a.mPosition;'
         b'if(' + DIAG + b')std::fprintf(stderr,"[diag-takobo] sol %.0f,%.0f,%.0f haut %.2f,%.2f,%.2f\\n",a.mPosition.x,a.mPosition.y,a.mPosition.z,up.x,up.y,up.z);}'),
        (b' require(!MR::isSensorRide(receiver),"Unsupported ride/Yoshi contact before effects");\n',
         b' require(' + DIAG + b'||!MR::isSensorRide(receiver),"Unsupported ride/Yoshi contact before effects");\n'),
        (b'else require(false,"Unsupported non-normal Takobo contact");return;}\n',
         b'else require(' + DIAG + b'!=nullptr,"Unsupported non-normal Takobo contact");return;}\n'),
        (b' require(receiver->mHost==p.mario,"unadopted player contact");\n',
         b' require(' + DIAG + b'||receiver->mHost==p.mario,"unadopted player contact");\n'),
        (b'if(p.bindState->tryStartPointBind()){require(false,"Unsupported active second-pointer source request before effects");}',
         b'if(!' + DIAG + b'&&p.bindState->tryStartPointBind()){require(false,"Unsupported active second-pointer source request before effects");}'),
        (b' if(MR::isFirstStep(&a)){MR::zeroVelocity(&a);startAction(p,"AttackSign");MR::startBrk(&a,"BlueToRed");}',
         b' if(MR::isFirstStep(&a)){if(' + DIAG + b')std::fprintf(stderr,"[diag-takobo] alerte\\n");MR::zeroVelocity(&a);startAction(p,"AttackSign");MR::startBrk(&a,"BlueToRed");}'),
        (b' if(MR::isFirstStep(&a))startAction(p,"Attack");\n',
         b' if(MR::isFirstStep(&a)){if(' + DIAG + b')std::fprintf(stderr,"[diag-takobo] tir\\n");startAction(p,"Attack");}\n'),
    ],
}


PATCHES["CrystalCageOpa"] = {
    "source": RUN / "CrystalCageOpa.src.cpp",
    "object": "",
    "add": True,
    "edits": [],
}
PATCHES["NameObjFactory"]["prefix"] = b"class NameObj;\nNameObj* createDiagCrystalCageOpa(const char*);\n" + PATCHES["NameObjFactory"]["prefix"]
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "StarPieceCluster")) {\n',
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "CrystalCageOpa")) {\n'
    b'                static const Name2CreateFunc sourceOpa = {"CrystalCageOpa", createDiagCrystalCageOpa, "CrystalCageOpa"};\n'
    b'                return &sourceOpa;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "CrystalCageOpaLL")) {\n'
    b'                static const Name2CreateFunc sourceOpaLL = {"CrystalCageOpaLL", createDiagCrystalCageOpa, "CrystalCageOpaLL"};\n'
    b'                return &sourceOpaLL;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "StarPieceCluster")) {\n'))


# Encre : 0x802085A0, le joueur reçoit l'attaque, tout autre capteur est ignoré.
PATCHES["NativeTakoboInk"] = {
    "source": COMP / "common-normal-takobo-v1/ink-cpu-v2/v3/src/NativeTakoboInk.cpp",
    "object": "NativeTakoboInk.o",
    "recipe": "compile-takobo-ink.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b'    requireInkPlayerContact(mBinding, *this, sender, receiver);\n    if (!MR::isSensorPlayerOrRide(receiver))\n',
         b'    if (' + DIAG + b') {\n'
         b'        if (MR::isSensorPlayerOrRide(receiver) && MR::sendMsgEnemyAttack(receiver, sender)) kill();\n'
         b'        return;\n'
         b'    }\n'
         b'    requireInkPlayerContact(mBinding, *this, sender, receiver);\n    if (!MR::isSensorPlayerOrRide(receiver))\n'),
    ],
}


# Sonde du pointeur : compte les Star Bits testés et ceux effectivement visés.
PATCHES["StarPiece"]["prefix"] += b"#include <cstdio>\n#include \"Game/Screen/StarPointerTarget.hpp\"\n"
PATCHES["StarPiece"]["edits"].append((
    b"        MR::getStarPointerLastPointedPort(this);\n#ifdef PETARI_NATIVE\n",
    b"        MR::getStarPointerLastPointedPort(this);\n"
    b"        if(" + DIAG + b"){static unsigned tests=0,vises=0;++tests;if(isPointing)++vises;if(isPointing||tests%6000==0)std::fprintf(stderr,\"[diag-pointer] tests=%u vises=%u\\n\",tests,vises);if(tests%1500==1&&mStarPointerTarget){TVec2f sp(0.0f,0.0f);const bool front=mStarPointerTarget->calcScreenPosition(&sp);std::fprintf(stderr,\"[diag-ptr] etoile monde=%.0f,%.0f,%.0f ecran=%.1f,%.1f devant=%d rayon3d=%.1f\\n\",mPosition.x,mPosition.y,mPosition.z,sp.x,sp.y,int(front),mStarPointerTarget->mRadius3d);}}\n"
    b"#ifdef PETARI_NATIVE\n"))


# Le vrai joueur change de mode en jeu, par exemple sous l'encre : la garde ne vaut pas en diagnostic.
PATCHES["NativeCompositionAvatarBoundary"]["edits"].append((
    b'    require(actor->mPlayerMode==PlayerMode_Normal,"nonNormal mode is not qualified");\n',
    b'    require(' + DIAG + b'||actor->mPlayerMode==PlayerMode_Normal,"nonNormal mode is not qualified");\n'))


# Sortie du niveau : pas de carte du monde dans le port, la scène est détruite puis recréée par le SceneController.
PATCHES["NativeMarioFixture"]["edits"].append((
    b"void requestRestartAfterMiss() {\n",
    b"static bool diagStageClear=false;\nvoid requestRestartAfterMiss() {\n"))
PATCHES["NativeMarioFixture"]["edits"].append((
    b"        || !MR::isPlayerDead() || MR::isWipeActive() || !MR::isWipeBlank())\n",
    b"        || (!MR::isPlayerDead()&&!diagStageClear) || MR::isWipeActive() || !MR::isWipeBlank())\n"))
PATCHES["NativeMarioFixture"]["edits"].append((
    b"LifecycleSnapshot observeLifecycle() {\n",
    b"void diagExitAfterStageClear(){diagExitPending=true;}\n"
    b"void diagRunExit(){diagStageClear=true;requestRestartAfterMiss();diagExitRan=true;}\nLifecycleSnapshot observeLifecycle() {\n"))
# La sortie attend le début de l'image suivante : aucun acteur ne tourne plus sur une scène retirée.
PATCHES["NativeMarioFixture"]["edits"].append((
    b"namespace NativeMarioFixture {\nnamespace {\n",
    b"namespace NativeMarioFixture {\nvoid diagRunExit();\nstatic bool diagExitPending=false;\nstatic bool diagExitRan=false;\nstatic bool diagStarterEnded=false;\nnamespace {\n"))
PATCHES["NativeMarioFixture"]["edits"].append((
    b"    void executeAction() {\n        SceneFunction::movementStopSceneController();\n",
    b"    void executeAction() {\n"
    b"        if(diagExitPending){static NativeMarioGameScene* left=nullptr;if(left!=this){left=this;std::fprintf(stderr,\"[diag-clear] changement de scene\\n\");diagRunExit();}return;}\n"
    b"        SceneFunction::movementStopSceneController();\n"))
# Après la demande, la scène retirée n'a plus de droits : elle ne s'anime ni ne se dessine jusqu'au changement.
PATCHES["NativeMarioFixture"].setdefault("all", []).append((
    b"        if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requireSourceCompositionExecution(*this);\n",
    b"        if(diagExitRan)return;\n"
    b"        if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requireSourceCompositionExecution(*this);\n"))
PATCHES["NativeMarioFixture"]["edits"].append((
    b"    void calcAnim() override {\n        static bool diagStarterEnded=false;\n",
    b"    void calcAnim() override {\n        if(diagExitPending&&!isNerve(&action))setNerve(&action);\n"))
PATCHES["NativeMarioFixture"]["edits"].append((
    b"        mGeneration=sceneGeneration.fetch_add(1)+1;\n",
    b"        diagExitPending=false;diagExitRan=false;diagStarterEnded=false;\n        mGeneration=sceneGeneration.fetch_add(1)+1;\n"))
PATCHES["NativeMarioFixture"]["prefix"] = PATCHES["NativeMarioFixture"]["prefix"].replace(
    b'    const char* at=std::getenv("PETARI_DIAG_TP");\n',
    b'    if(const char* to=std::getenv("PETARI_DIAG_TP_LOOP")){unsigned long long from=0;float x=0,y=0,z=0;if(std::sscanf(to,"%llu:%f,%f,%f",&from,&x,&y,&z)==4&&tick>=from&&tick%30==0){TVec3f pos(x,y,z);MR::setPlayerPos(pos);}}\n'
    b'    const char* at=std::getenv("PETARI_DIAG_TP");\n')


# KickStone : un seul acteur enregistré par scène ; le rechargement du niveau remplace celui de la scène retirée.
PATCHES["NativeCompositionKickStone"] = {
    "source": COMP / "common-normal-kick-stone-v1/message-boundary-v2/src/NativeCompositionKickStone.sjis.cpp",
    "object": "NativeCompositionKickStone.o",
    "recipe": "compile-kickstone.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b'need(NativeOriginalStageComposition::earthenPipeSceneCurrent(scene)&&!registered.actor,"current sole placed KickStone factory before allocation");',
         b'if(' + DIAG + b')registered={};\n need(NativeOriginalStageComposition::earthenPipeSceneCurrent(scene)&&!registered.actor,"current sole placed KickStone factory before allocation");'),
    ],
}


# Pendant le rechargement, le marqueur de redémarrage reste levé jusqu'au start-return : les gardes de chargement l'ignorent.
PATCHES["NativeMarioFixture"].setdefault("all", []).append((
    b"init2Returned.load()||started.load()||restartPending.load()||actorControlCalls.load()||",
    b"init2Returned.load()||started.load()||(restartPending.load()&&!" + DIAG + b")||actorControlCalls.load()||"))
PATCHES["NativeMarioFixture"].setdefault("all", []).append((
    b"lifecyclePhase.load(std::memory_order_acquire)!=LifecyclePhase::Constructed || restartPending.load())",
    b"lifecyclePhase.load(std::memory_order_acquire)!=LifecyclePhase::Constructed || (restartPending.load()&&!" + DIAG + b"))"))


PATCHES["NativeMarioFixture"].setdefault("all", []).append((
    b"init2HookActor.load()!=mario||!init2Returned.load()||restartPending.load())",
    b"init2HookActor.load()!=mario||!init2Returned.load()||(restartPending.load()&&!" + DIAG + b"))"))
PATCHES["NativeMarioFixture"].setdefault("all", []).append((
    b"lifecyclePhase.load(std::memory_order_acquire)!=LifecyclePhase::Constructed||restartPending.load())",
    b"lifecyclePhase.load(std::memory_order_acquire)!=LifecyclePhase::Constructed||(restartPending.load()&&!" + DIAG + b"))"))


# Sonde du pointeur : où la détection s'arrête, joueur 1 seulement.
_PTR_COUNT = (b'#include <cstdio>\n#include <cstdlib>\n'
              b'static unsigned diagPtr[8];static void diagPtrHit(int i){if(!std::getenv("PETARI_DIAG_PLACEMENT"))return;++diagPtr[i];static unsigned n=0;'
              b'if(++n%2000==0)std::fprintf(stderr,"[diag-ptr] invalide=%u wpad=%u mode=%u hors=%u layout=%u touch=%u rate=%u ok=%u\\n",diagPtr[0],diagPtr[1],diagPtr[2],diagPtr[3],diagPtr[4],diagPtr[5],diagPtr[6],diagPtr[7]);}\n')
PATCHES["StarPointerUtil"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/sequence-profile-v21/StarPointerUtil.sjis.cpp",
    "object": "StarPointerUtil.o",
    "prefix": _PTR_COUNT,
    "edits": [
        (b"        if (!getStarPointerLayout(channel)->mIsPointerValid) {\n            return false;\n",
         b"        if (!getStarPointerLayout(channel)->mIsPointerValid) {\n            if(channel==0)diagPtrHit(0);\n            return false;\n"),
        (b"        if (!MR::isConnectedWPad(channel)) {\n            return false;\n        }\n\n        if (channel == WPAD_CHAN1 && MR::isStarPointer2PTransparencyMode()) {\n",
         b"        if (!MR::isConnectedWPad(channel)) {\n            if(channel==0)diagPtrHit(1);\n            return false;\n        }\n\n        if (channel == WPAD_CHAN1 && MR::isStarPointer2PTransparencyMode()) {\n"),
        (b"        if (channel == WPAD_CHAN0 && getStarPointerOnOffController()->compareMode(StarPointerMode_1PInvalid2PValid)) {\n            return false;\n",
         b"        if (channel == WPAD_CHAN0 && getStarPointerOnOffController()->compareMode(StarPointerMode_1PInvalid2PValid)) {\n            diagPtrHit(2);\n            return false;\n"),
        (b"        if (!controller->isInScreen()) {\n            return false;\n        }\n\n        StarPointerLayout* layout = getStarPointerLayout(channel);\n",
         b"        if (!controller->isInScreen()) {\n            if(channel==0)diagPtrHit(3);\n            return false;\n        }\n\n        StarPointerLayout* layout = getStarPointerLayout(channel);\n"),
        (b"        if (!singleTouch && layout->isSingleTouch()) {\n            return false;\n",
         b"        if (!singleTouch && layout->isSingleTouch()) {\n            if(channel==0)diagPtrHit(4);\n            return false;\n"),
        (b"        if (singleTouch && layout->isTouch()) {\n            return false;\n",
         b"        if (singleTouch && layout->isTouch()) {\n            if(channel==0)diagPtrHit(5);\n            return false;\n"),
        (b"        if (!targetPointCheckFunc(pTargetInfo, controller->mWorldPos, controller->mPastInfo.mPos, controller->getViewDistZ(),",
         b"        if(channel==0){static unsigned z=0;if(++z%3000==1&&std::getenv(\"PETARI_DIAG_POINTER\"))std::fprintf(stderr,\"[diag-ptr] pos=%.1f,%.1f distz=%.1f\\n\",controller->mPastInfo.mPos.x,controller->mPastInfo.mPos.y,controller->getViewDistZ());diagPtrHit(6);}\n"
         b"        if (!targetPointCheckFunc(pTargetInfo, controller->mWorldPos, controller->mPastInfo.mPos, controller->getViewDistZ(),"),
        (b"        onReaction(reinterpret_cast< u64 >(pActor), channel, enableTouch, disableShoot, singleTouch);\n\n        if (!checkUpdateChannelFunc(channel)) {\n",
         b"        if(channel==0)diagPtrHit(7);\n        onReaction(reinterpret_cast< u64 >(pActor), channel, enableTouch, disableShoot, singleTouch);\n\n        if (!checkUpdateChannelFunc(channel)) {\n"),
    ],
}


# Pointeur : GameSequenceProgress::update ne tourne pas ici, le contrôleur resterait sur l'état du logo qui l'invalide.
PATCHES["NativeMarioFixture"]["prefix"] = (b'#include "Game/System/GameSequenceDirector.hpp"\n#include "Game/System/GameSequenceProgress.hpp"\n'
    b'#include "Game/System/StarPointerOnOffController.hpp"\n') + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"]["edits"].append((
    b"        updateNerve();\n    }\n    void calcAnim() override {\n",
    b"        if(" + DIAG + b"){auto* seq=SingletonHolder<GameSystem>::get()->mSequenceDirector->mGameSequenceProgress;if(seq&&seq->mStarPointerOnOffController)seq->mStarPointerOnOffController->update();MR::setStarPointerCameraMtxAtGameScene();static const void* modeScene=nullptr;if(modeScene!=this){modeScene=this;MR::startStarPointerModeGame(this);std::fprintf(stderr,\"[diag-ptr] mode jeu demande\\n\");}}\n"
    b"        updateNerve();\n    }\n    void calcAnim() override {\n"))


# GreenStar : même créateur que PowerStar dans le DOL (0x8033FB30), archive PowerStar. Table d'étoiles initialisée comme GameScene.
PATCHES["NameObjFactory"]["prefix"] = b"class PowerStar;\n" + PATCHES["NameObjFactory"]["prefix"]
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "CrystalCageOpa")) {\n',
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "GreenStar")) {\n'
    b'                static const Name2CreateFunc sourceGreen = {"GreenStar", createNameObj< PowerStar >, "PowerStar"};\n'
    b'                return &sourceGreen;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "CrystalCageOpa")) {\n'))
PATCHES["NativeMarioFixture"]["prefix"] = b"namespace MR { void initEventSystemAfterPlacement(); void initStarPointerGameScene(); void setStarPointerCameraMtxAtGameScene(); }\n" + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"].setdefault("all", []).append((
    b"        MR::completeCameraParameters();\n        MR::endInitLiveActorSystemInfo();\n",
    b"        MR::completeCameraParameters();\n        if(" + DIAG + b"){MR::initStarPointerGameScene();MR::initEventSystemAfterPlacement();std::fprintf(stderr,\"[diag-event] table d'etoiles initialisee\\n\");}\n        MR::endInitLiveActorSystemInfo();\n"))


# Table d'étoiles : la garde du banc de fixture ne vaut pas pour le vrai niveau.
PATCHES["PowerStarEventKeeper"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/fixture-postplacement-v31/PowerStarEventKeeper.sjis.cpp",
    "object": "PowerStarEventKeeper.o",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b'    if (NativeMarioFixture::enabled())\n        OSPanic(__FILE__,__LINE__,"original PowerStar postplacement is outside the authored metadata-only fixture");\n',
         b'    if (NativeMarioFixture::enabled()&&!' + DIAG + b')\n        OSPanic(__FILE__,__LINE__,"original PowerStar postplacement is outside the authored metadata-only fixture");\n'),
    ],
}


# Pointeur simulé, pour tester sans la souris : PETARI_DIAG_POINTER=x,y (-1 à 1) ou "balayage".
PATCHES["WPadPointer"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/System/WPadPointer.cpp",
    "object": "WPadPointer.cpp.o",
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n#include <cstring>\n",
    "edits": [
        (b"    mIsPointInScreen = mEnablePastCount > 0;\n",
         b"    if(const char* sim=std::getenv(\"PETARI_DIAG_POINTER\")){if(mPad->mChannel==0){static unsigned frame=0;++frame;float x=0,y=0;\n"
         b"        if(!std::strcmp(sim,\"balayage\")){x=((frame%120)/60.0f)-1.0f;y=(((frame/120)%32)/16.0f)-1.0f;}else std::sscanf(sim,\"%f,%f\",&x,&y);\n"
         b"        mPointingPosArray[0].x=x;mPointingPosArray[0].y=y;mHorizonArray[0].x=1.0f;mHorizonArray[0].y=0.0f;mEnablePastCount=1;mDpdValidFg=2;mIsPointerMoved=true;}}\n"
         b"    mIsPointInScreen = mEnablePastCount > 0;\n"),
    ],
}


# Star Bits au pointeur : la garde vaut pour les pièces générées du profil Kuribo, pas pour les Star Bits placés du niveau.
PATCHES["NativeKuriboPickups"]["edits"].append((
    b"void refuseStarShooting(){need(false,",
    b"void refuseStarShooting(){if(" + DIAG + b")return;need(false,"))
PATCHES["NativeKuriboPickups"]["edits"].append((
    b"void preflightStarPointer(StarPiece& piece,const int* port){\n",
    b"void preflightStarPointer(StarPiece& piece,const int* port){\n if(" + DIAG + b")return;\n"))


# Tir simulé : PETARI_DIAG_TIR=1 appuie sur B 20 images sur 60, joueur 1, pour tester sans manette.
PATCHES["WPadButton"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/System/WPadButton.cpp",
    "object": "WPadButton.cpp.o",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b"    mRepeat = mTrigger;\n",
         b"    if(mPad->mChannel==0&&std::getenv(\"PETARI_DIAG_TIR\")){static unsigned frame=0;++frame;if(frame%60<20)mHold|=WPAD_BUTTON_B;else mHold&=~WPAD_BUTTON_B;if(frame%60==0)mTrigger|=WPAD_BUTTON_B;if(frame%60==20)mRelease|=WPAD_BUTTON_B;}\n"
         b"    mRepeat = mTrigger;\n"),
    ],
}


# Tuyaux : la garde datait d'avant le son. Avec la vraie musique, l'entrée dans un tuyau plantait (partie du 2 novembre, 20:40).
PATCHES["NativeCompositionPipeRuntime"] = {
    "source": COMP / "common-normal-earthen-pipe-v1/runtime-null-boundary-v2/src/NativeCompositionPipeRuntime.sjis.cpp",
    "object": "NativeCompositionPipeRuntime.o",
    "recipe": "compile-piperuntime.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b' require(!AudWrap::getStageBgm(),"present stage BGM needs typed G2 capture/restore before bind");\n',
         b' require(' + DIAG + b'||!AudWrap::getStageBgm(),"present stage BGM needs typed G2 capture/restore before bind");\n'),
    ],
}


# Appels corrigés d'après le DOL (claude-matching/appels.patch.py). Tico vient de src/, déjà patché ici : ses edits s'ajoutent à l'entrée existante.
_APPELS = {"__name__": "appels"}
exec(open(str(BASE/"claude-matching/appels.patch.py"), encoding="utf-8").read(), _APPELS)
for _n, _e in _APPELS["PATCHES"].items():
    if _n in PATCHES:
        PATCHES[_n]["edits"] += _e["edits"]
    else:
        PATCHES[_n] = {"source": BASE / _e["source"], "object": _e["object"], "edits": _e["edits"]}
# Numéros de messages G1 sur Mac : 0x13 y vaut ACTMES_STAR_PIECE_GIFT_4, pas le message G2 du Tico d'assistance.
_AM = _APPELS["NOUVEAU"]["AppelsMac"]
assert _AM.count(b"return msg == 1 || msg == 0x13;") == 1
(RUN / "AppelsMac.src.cpp").write_bytes(_AM.replace(b"return msg == 1 || msg == 0x13;", b"return msg == 1;"))
PATCHES["AppelsMac"] = {"source": RUN / "AppelsMac.src.cpp", "object": "", "add": True, "edits": []}


exec(open(str(BASE/"claude-fidelite/objets.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-fidelite/reprise.patch.py"),encoding="utf-8").read())
# Fin de niveau : la relance est mise en file par reprise.patch.py, le drapeau doit donc tenir jusqu'à son exécution.
# Après l'étoile, on repart du vrai début du niveau : pas du dernier mât, et avec le vol d'introduction.
PATCHES["NativeMarioFixture"]["edits"] += [
    (b"    if (NativeOriginalStageComposition::requested()) {\n        NativeOriginalStageComposition::beginSourceCompositionRetryRetirement(*scene,*controller);\n",
     b"    const bool diagCleared=diagStageClear;diagStageClear=false;if(diagCleared)gDiagRetried=false;\n"
     b"    if (NativeOriginalStageComposition::requested()) {\n        NativeOriginalStageComposition::beginSourceCompositionRetryRetirement(*scene,*controller);\n"),
    (b"    controller->mNextSceneControlInfo.setStartIdInfo(" + DIAG + b"?*MR::getPlayerRestartIdInfo():*controller->mCurrSceneControlInfo.mStartIdInfo);\n",
     b"    controller->mNextSceneControlInfo.setStartIdInfo((" + DIAG + b"&&!diagCleared)?*MR::getPlayerRestartIdInfo():*controller->mCurrSceneControlInfo.mStartIdInfo);\n"),
    (b"    gDiagRetried=gDiagRetried||" + DIAG + b"!=nullptr;\n",
     b"    gDiagRetried=(gDiagRetried||" + DIAG + b"!=nullptr)&&!diagCleared;\n"),
]


exec(open(str(BASE/"claude-fidelite/crochets-parcours.patch.py"),encoding="utf-8").read())
# Sonde : pourquoi un Star Bit lancé disparaît.
PATCHES["StarPiece"]["edits"] += [
    (b"        if (MR::isInDeath(this, TVec3f(0.0f, 0.0f, 0.0f))) {\n            kill();\n            return;\n        }\n\n        if (MR::isPressedRoofAndGround(this)) {\n            kill();\n",
     b"        if (MR::isInDeath(this, TVec3f(0.0f, 0.0f, 0.0f))) {\n            std::fprintf(stderr,\"[diag-bit] mort zone %.0f,%.0f,%.0f\\n\",mPosition.x,mPosition.y,mPosition.z);kill();\n            return;\n        }\n\n"
     b"        if (MR::isPressedRoofAndGround(this)) {\n            std::fprintf(stderr,\"[diag-bit] pris entre sol et toit %.0f,%.0f,%.0f\\n\",mPosition.x,mPosition.y,mPosition.z);kill();\n"),
    (b"        if (mFallKillTimer > 600) {\n            kill();\n",
     b"        if (mFallKillTimer > 600) {\n            std::fprintf(stderr,\"[diag-bit] fin de vie %.0f,%.0f,%.0f\\n\",mPosition.x,mPosition.y,mPosition.z);kill();\n"),
]


exec(open(str(BASE/"claude-audio/audio_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/audio2_patch.py"),encoding="utf-8").read())
# AudG2Action : les tables statiques doivent survivre à la scène, or new alloue sur le tas de scène. Allocation par malloc.
PATCHES["AudG2Action"]["prefix"] = (b"#include <cstdlib>\n#include <cstddef>\n#include <map>\n#include <new>\n#include <string>\n#include <vector>\n"
    b"template<class T> struct DiagMalloc { using value_type=T; DiagMalloc()=default; template<class U> DiagMalloc(const DiagMalloc<U>&){}\n"
    b" T* allocate(std::size_t n){return static_cast<T*>(std::malloc(n*sizeof(T)));} void deallocate(T* p,std::size_t){std::free(p);}\n"
    b" template<class U> bool operator==(const DiagMalloc<U>&) const {return true;} template<class U> bool operator!=(const DiagMalloc<U>&) const {return false;} };\n"
    b"using DiagStr=std::basic_string<char,std::char_traits<char>,DiagMalloc<char>>;\n"
    b"template<class T> using DiagVec=std::vector<T,DiagMalloc<T>>;\n"
    b"template<class K,class V> using DiagMap=std::map<K,V,std::less<K>,DiagMalloc<std::pair<const K,V>>>;\n")
PATCHES["AudG2Action"]["all"] = [(b"std::map<", b"DiagMap<"), (b"std::vector<", b"DiagVec<"), (b"std::string", b"DiagStr")]
PATCHES["AudG2Action"]["edits"] = [
    (b'    if (it != sKeys.end()) sLive[a] = {&it->second, "", -1.0f, {}};\n',
     b'    if (it != sKeys.end()) sLive[a] = {&it->second, "", -1.0f, {}};\n    else sLive.erase(a);\n'),
]




exec(compile(open(BASE / "claude-tico/tico.patch.py", encoding="utf-8").read(), "tico.patch.py", "exec"))
# Takobo sans contournement de cycle de vie (claude-matching/takobo.patch.py).
_TAK = {"__name__": "takobo"}
exec(open(str(BASE/"claude-matching/takobo.patch.py"), encoding="utf-8").read(), _TAK)
PATCHES["NativeTakoboComponents"]["edits"] += _TAK["EDITS"]["NativeTakoboComponents.sjis.cpp"]
PATCHES["NativeTakoboBehavior"]["edits"] += _TAK["EDITS"]["NativeTakoboBehavior.sjis.cpp"]
# Portages guidés par le banc (claude-matching/portages.patch.py) : sources déjà fusionnées avec les corrections ci-dessus.
# PowerStar et SwitchArea changent de taille : tout fichier qui les connaît recompile avec les nouveaux en-têtes.
PORT = BASE / "claude-matching/portages"
_LEGACY = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game"
for _n in ("PowerStar", "SwitchArea", "GameStageClearSequence"):
    PATCHES[_n] = {"source": PORT / f"{_n}.sjis.cpp", "object": PATCHES[_n]["object"], "edits": [],
                   **({"recipe": PATCHES[_n]["recipe"]} if "recipe" in PATCHES[_n] else {})}
PATCHES["PortagesMac"] = {"source": PORT / "PortagesMac.sjis.cpp", "object": "", "add": True, "edits": []}
for _n, _d in (("BreakableCage", "MapObj"), ("DummyDisplayModel", "MapObj"), ("GrandStarReturnDemoStarter", "Demo"),
               ("ObjUtil", "Util"), ("ScenarioSelectStar", "Map"), ("StarReturnDemoStarter", "Demo")):
    PATCHES.setdefault(_n, {"source": _LEGACY / _d / f"{_n}.cpp", "object": f"{_n}.cpp.o", "edits": []})
for _n in ("PowerStar", "SwitchArea", "GameStageClearSequence", "PortagesMac", "BreakableCage", "DummyDisplayModel", "GrandStarReturnDemoStarter",
           "ObjUtil", "ScenarioSelectStar", "StarReturnDemoStarter", "DinoPackunBaby", "NativeMarioFixture", "StarPiece", "NameObjFactory"):
    PATCHES[_n]["extra_include"] = str(PORT / "include")


exec(open(str(BASE/"claude-audio/objets_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/liftflower_patch.py"),encoding="utf-8").read())


# Étoiles vertes : 0x8035BB60 les tue tant que isOnGameEventFlagEnding120Stars est faux. Le mode diagnostic n'a pas ce drapeau : elles restent cachées.
PATCHES["PowerStarEventKeeper"]["edits"].append((
    b"        if (pInfo->_1) {\n            PowerStarFunction::findPowerStar(mStartScenario + powerStarNo)->appear();\n        }\n",
    b"        if (pInfo->_1) {\n"
    b"            PowerStar* pStar = PowerStarFunction::findPowerStar(mStartScenario + powerStarNo);\n"
    b"            if (" + DIAG + b" && pStar != nullptr && pStar->mIsGreenStar) {\n"
    b"                std::fprintf(stderr, \"[diag-event] etoile verte %d cachee\\n\", mStartScenario + powerStarNo);\n"
    b"                pStar->kill();\n"
    b"                continue;\n"
    b"            }\n"
    b"            pStar->appear();\n"
    b"        }\n"))
PATCHES["PowerStarEventKeeper"]["prefix"] += b"#include <cstdio>\n"
PATCHES["PowerStarEventKeeper"]["extra_include"] = str(PORT / "include")


# Kuribo : une démo diffusée à tous les acteurs (téléporteur) l'atteint alors que Mario n'est pas en mode normal.
PATCHES["KuriboProfile"] = {
    "source": COMP / "native-generated-multi-host-v1/src/KuriboProfile.sjis.cpp",
    "object": "KuriboProfile.o",
    "recipe": "compile-kuribo.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b"    require(generation&&MR::getStageDataHolder()==&root&&holder&&holder->getMarioActor()==&mario\n        &&MR::isPlayerElementModeNormal(),where);\n",
         b"    require(generation&&MR::getStageDataHolder()==&root&&holder&&holder->getMarioActor()==&mario\n        &&(" + DIAG + b"||MR::isPlayerElementModeNormal()),where);\n"),
    ],
}


# Étoile verte sur Mac : le chemin PETARI_NATIVE de PowerStar ne lisait pas le nom d'objet, donc ni cachée ni verte (0x802DF5C0, 0x802E0120).
PATCHES["PowerStar"]["edits"] += [
    (b'#ifdef PETARI_NATIVE\nvoid PowerStar::init(const JMapInfoIter& rIter) {\n',
     b'#ifdef PETARI_NATIVE\nvoid PowerStar::init(const JMapInfoIter& rIter) {\n    mIsGreenStar = MR::isEqualObjectName(rIter, "GreenStar");\n'),
    (b'                frame = getBtpFrameCurrentStage(mPowerStarId);\n',
     b'                frame = mIsGreenStar ? 2 : getBtpFrameCurrentStage(mPowerStarId);\n'),
]
PATCHES["KuriboProfile"]["extra_include"] = str(WORK / "macio-first-world-terrain-v1/original-kuribo-interaction-v1/candidate-v1/generated")


# Cage à Star Bits : le modèle 4 (StarPieceDummy) sort 5 Star Bits au bris (0x80292A00), branche absente du code G1 : ils disparaissaient.
PATCHES["CrystalCage"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/MapObj/CrystalCage.cpp",
    "object": "CrystalCage.cpp.o",
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
    "edits": [
        (b'                MR::startBva(mDisplayModel, "Freeze");\n',
         b'                MR::startBva(mDisplayModel, "Freeze");\n'
         b'                MR::declareStarPiece(this, 5);\n'),
        (b"        if (mDisplayModel && MR::getDummyDisplayModelId(mDisplayModel) == 5) {\n",
         b"        if (mDisplayModel && MR::getDummyDisplayModelId(mDisplayModel) == 4) {\n"
         b"            const bool ok = MR::appearStarPiece(this, mDisplayModel->mPosition, 5, 10.0f, 40.0f, false);\n"
         b"            std::fprintf(stderr, \"[diag-crystal] cage star bits ok=%d pos=%.0f,%.0f,%.0f\\n\", int(ok), mDisplayModel->mPosition.x, mDisplayModel->mPosition.y, mDisplayModel->mPosition.z);\n"
         b"        }\n\n"
         b"        if (mDisplayModel && MR::getDummyDisplayModelId(mDisplayModel) == 5) {\n"),
    ],
}


# Enfants G2 : les lignes ObjInfo portent l'id de leur parent. Le placement les relie à ExterminationSwitch.
PATCHES["PlacementInfoOrdered"]["edits"].append((
    b"                if (" + DIAG + b") { TVec3f at(0.0f,0.0f,0.0f); MR::getJMapInfoTrans(rIter,&at);",
    b"                if (" + DIAG + b") { s32 diagParent=-1; if (rIter.getValue<s32>(\"GeneratorID\",&diagParent) && diagParent>=0) diagExterminationChild(MR::getPlacedZoneId(rIter),diagParent,pObj); }\n"
    b"                if (" + DIAG + b") { TVec3f at(0.0f,0.0f,0.0f); MR::getJMapInfoTrans(rIter,&at);"))
PATCHES["PlacementInfoOrdered"]["prefix"] = b"class NameObj;\nvoid diagExterminationChild(int,int,NameObj*);\n" + PATCHES["PlacementInfoOrdered"].get("prefix", b"")
PATCHES["CrystalCage"]["edits"].append((
    b"void CrystalCage::exeWait() {\n",
    b"void CrystalCage::exeWait() {\n"
    b"    static const bool autoTest = std::getenv(\"PETARI_DIAG_CAGE_AUTO\") != nullptr;\n"
    b"    if (autoTest && MR::isStep(this, 200) && MR::calcDistanceToPlayer(this) < 900.0f) { setNerve(GET_NERVE(CrystalCage, CrystalCageNrvBreak)); return; }\n"))


PATCHES["NativeMarioFixture"]["edits"].append((
    b"LifecycleSnapshot observeLifecycle() {\n",
    b"unsigned long long diagSceneGeneration(){return sceneGeneration.load();}\nLifecycleSnapshot observeLifecycle() {\n"))


# Kuribo : en diagnostic, une interaction non prévue par le profil est journalisée puis suit le code G1, au lieu d'arrêter le jeu
# (partie de Nicolas du 3 novembre, 21:25 : contact Kuribo avec un autre ennemi). checkCurrent journalise aussi au lieu de paniquer.
PATCHES["Kuribo"]["prefix"] = PATCHES["Kuribo"].get("prefix", b"") + (
    b"#include <cstdio>\n#include <cstdlib>\n"
    b"namespace { template<class P> void diagUnsupported(P* p, const char* why) {\n"
    b"    if (std::getenv(\"PETARI_DIAG_PLACEMENT\")) { static int seen = 0; if (seen++ < 20) std::fprintf(stderr, \"[diag-kuribo] interaction non prevue, code G1 : %s\\n\", why); return; }\n"
    b"    p->unsupportedInteraction(why);\n} }\n")
PATCHES["Kuribo"].setdefault("all", []).append((b"mNativeG2Profile->unsupportedInteraction(", b"diagUnsupported(mNativeG2Profile, "))
PATCHES["KuriboProfile"]["edits"].append((
    b"void Profile::checkCurrent(const char* where)const{\n",
    b"void Profile::checkCurrent(const char* where)const{\n"
    b"    if(" + DIAG + b"){auto* h=MR::getMarioHolder();if(!(generation&&MR::getStageDataHolder()==&root&&h&&h->getMarioActor()==&mario)){static int seen=0;if(seen++<20)std::fprintf(stderr,\"[diag-kuribo] profil non courant, suite : %s\\n\",where);}return;}\n"))
PATCHES["KuriboProfile"]["prefix"] = PATCHES["KuriboProfile"].get("prefix", b"") + b"#include <cstdio>\n"


# Kuribo : checkOwner ne fait que vérifier ; en diagnostic, il ne doit plus arrêter le jeu.
PATCHES["KuriboInteraction"] = {
    "source": COMP / "native-generated-multi-host-v1/src/KuriboInteraction.sjis.cpp",
    "object": "KuriboInteraction.o",
    "recipe": "compile-kuribo.json",
    "prefix": b"#include <cstdlib>\n",
    "edits": [
        (b"void checkOwner(NativeOriginalKuribo::Profile& p,bool running){\n",
         b"void checkOwner(NativeOriginalKuribo::Profile& p,bool running){\n if(" + DIAG + b"){(void)p;(void)running;return;}\n"),
    ],
}


exec(open(str(BASE/"claude-lanceurs/lanceurs.patch.py"), encoding="utf-8").read())


exec(open(str(BASE/"claude-messages/messages.patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/sons_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/sons2_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-v1/v1-etape2.patch.py"),encoding="utf-8").read())
# EN ATTENTE (12 nov., main : decision finale, retour seulement apres comparaison Dolphin) exec(open(str(BASE/"claude-transfo/fichiers-tete.patch.py"),encoding="utf-8").read())  # 12 nov., port-messages : tete de Mario de face a la confirmation du fichier (0x80251AB0, 0x8024D000, 0x8024CFE0)   [c209]
exec(open(str(BASE/"claude-v1/v1-etape3.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-etape4.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-scenario/scenario.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-sauve/sauvegarde.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-etape5.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-etape6.patch.py"),encoding="utf-8").read())
# Vaisseau, sol noir (8 novembre) : noyau de la planète en objet de décor, plus en PlanetMap.
exec(open(str(RUN/"vaisseau/noyau.patch.py"),encoding="utf-8").read())
# Diagnostic caméra (PETARI_TRACE_CAMERA) : vaisseau/trace-camera.patch.py, hors build publié (c187t, c188t*).
exec(open(str(BASE/"claude-vaisseau/vaisseau.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-panneau-joint.patch.py"),encoding="utf-8").read())  # 9 nov., cap-v1 : collision du panneau sur le joint Panel
exec(open(str(BASE/"claude-transfo/transfo.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-carte/carte.patch.py"),encoding="utf-8").read())
# Retour de la carte au scénario 2 (DOL 0x804D63F0), 8 novembre.
exec(open(str(RUN/"vaisseau/carte-retour.patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/sons3_patch.py"),encoding="utf-8").read())
# Caméras du téléporteur, d'après 0x802D8720 (init) et 0x802D8D10-0x802D92E0. Appliqué après sons3 pour garder ses ancres.
_CAMS = (b'namespace {\n'
    b'    // Cameras du placement (0x806A7930-0x806A7974) et cible (0x806A7918), en Shift-JIS.\n'
    b'    const char cCamBaseIn[] = "\\212\\356\\223\\137\\202\\305\\203\\217\\201\\133\\203\\166\\203\\103\\203\\223";\n'
    b'    const char cCamWarpOut[] = "\\203\\217\\201\\133\\203\\166\\223\\137\\202\\305\\203\\217\\201\\133\\203\\166\\203\\101\\203\\105\\203\\147";\n'
    b'    const char cCamWarpIn[] = "\\203\\217\\201\\133\\203\\166\\223\\137\\202\\305\\203\\217\\201\\133\\203\\166\\203\\103\\203\\223";\n'
    b'    const char cCamBaseOut[] = "\\212\\356\\223\\137\\202\\305\\203\\217\\201\\133\\203\\166\\203\\101\\203\\105\\203\\147";\n'
    b'    const char cCamTarget[] = "\\203\\112\\203\\201\\203\\211\\203\\136\\201\\133\\203\\121\\203\\142\\203\\147\\203\\137\\203\\176\\201\\133";\n'
    b'}\n\n')
PATCHES["PetitPorter"]["edits"] += [
    (b'class PetitPorter : public LiveActor {', _CAMS + b'class PetitPorter : public LiveActor {'),
    (b'    TVec3f mWarp;\n',
     b'    TVec3f mWarp;\n    ActorCameraInfo* mCameraInfo = nullptr;\n    CameraTargetMtx* mCameraTarget = nullptr;\n    TPos3f mCameraMtx;\n'
     b'    void startCamera(const char* pName, const TVec3f& rPos);\n    void endCameras(const char* pFirst, const char* pSecond);\n'),
    (b'    MR::getJMapInfoArg0NoInit(rIter, &mId);\n',
     b'    mCameraTarget = new CameraTargetMtx(cCamTarget);\n'
     b'    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamBaseIn);\n'
     b'    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamWarpOut);\n'
     b'    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamWarpIn);\n'
     b'    MR::initMultiActorCamera(this, rIter, &mCameraInfo, cCamBaseOut);\n'
     b'    MR::getJMapInfoArg0NoInit(rIter, &mId);\n'),
    (b'// 0x802D8D10 : Mario joue',
     b'// Cible de camera sur le point vise, comme la copie vers +0x13C du DOL.\n'
     b'void PetitPorter::startCamera(const char* pName, const TVec3f& rPos) {\n'
     b'    if (mCameraInfo == nullptr || mCameraTarget == nullptr) return;\n'
     b'    mCameraMtx.setInline(getBaseMtx());\n'
     b'    mCameraMtx.mMtx[0][3] = rPos.x; mCameraMtx.mMtx[1][3] = rPos.y; mCameraMtx.mMtx[2][3] = rPos.z;\n'
     b'    mCameraTarget->setMtx(mCameraMtx.toMtxPtr());\n'
     b'    MR::startMultiActorCameraTargetOther(this, mCameraInfo, pName, CameraTargetArg(mCameraTarget), -1);\n'
     b'}\n\n'
     b'void PetitPorter::endCameras(const char* pFirst, const char* pSecond) {\n'
     b'    if (mCameraInfo == nullptr) return;\n'
     b'    MR::endMultiActorCamera(this, mCameraInfo, pFirst, true, -1);\n'
     b'    MR::endMultiActorCamera(this, mCameraInfo, pSecond, true, -1);\n'
     b'}\n\n'
     b'// 0x802D8D10 : Mario joue'),
    (b'        AudG2ActionSound(this, "WarpStart");\n        MR::stopStageBGM(0);\n',
     b'        AudG2ActionSound(this, "WarpStart");\n        MR::stopStageBGM(0);\n        startCamera(cCamBaseIn, mPosition);\n'),
    (b'        MR::setPlayerPos(mWarp);\n', b'        MR::setPlayerPos(mWarp);\n        startCamera(cCamWarpOut, mWarp);\n'),
    (b'        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvAway));\n',
     b'        endCameras(cCamBaseIn, cCamWarpOut);\n        setNerve(GET_NERVE(PetitPorter, PetitPorterNrvAway));\n'),
    (b'        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));\n        MR::stopStageBGM(0);\n',
     b'        MR::startBckPlayer("PetitPorterStart", static_cast<const char*>(nullptr));\n        MR::stopStageBGM(0);\n        startCamera(cCamWarpIn, *MR::getPlayerPos());\n'),
    (b'        MR::setPlayerPos(mReturn);\n', b'        MR::setPlayerPos(mReturn);\n        startCamera(cCamBaseOut, mPosition);\n'),
    (b'        if (MR::isValidSwitchA(this)) MR::offSwitchA(this);\n',
     b'        if (MR::isValidSwitchA(this)) MR::offSwitchA(this);\n        endCameras(cCamWarpIn, cCamBaseOut);\n'),
]
PATCHES["PetitPorter"]["prefix"] = PATCHES["PetitPorter"].get("prefix", b"") + b'#include "Game/Camera/CameraTargetArg.hpp"\n#include "Game/Camera/CameraTargetMtx.hpp"\n#include "Game/Util/ActorCameraUtil.hpp"\n'




exec(open(str(BASE/"claude-audio/sons4_patch.py"),encoding="utf-8").read())
# Crochet de toupie : compteur partagé par les deux manettes, la secousse tombait sur une autre manette ou sur le Nunchuk ; Mario lit la télécommande de la manette 0 ; au sol, MarioActorPad lit isCorePadSwing (mIsSwing), pas le déclencheur (3 novembre)
PATCHES["WPadHVSwing"]["edits"].append((b"if (++ft % per == 0) mSwingLatchedFrames = 1; }", b"if (pPad->mChannel == 0 && mChannel == 0 && ++ft % per == 0) { mSwingLatchedFrames = 1; mIsSwing = true; std::fprintf(stderr, \"[diag-toupie] secousse simulee manette %d image %u\\n\", int(pPad->mChannel), ft); } }"))
PATCHES["WPadHVSwing"]["prefix"] += b"#include <cstdio>\n"


# Teleporteur complet (session integration, 4 novembre), toujours apres sons4.
exec(open(str(RUN/"porteur.patch.py"),encoding="utf-8").read())

exec(open(str(BASE/"claude-audio/sons5_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/sons6_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/diag4_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/diag5_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/diag6_patch.py"),encoding="utf-8").read())


# Message du premier 1-Up (claude-transfo, 4 novembre soir), apres les sons.
# Lot V1 de cap-v1 (v9m, 5 novembre), ordre de claude-v1/run/patches.py.
exec(open(str(BASE/"claude-v1/v1-pont.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-transfo/dialogues.patch.py"),encoding="utf-8").read())
# Lot cap-v1 (8 novembre) : carte du monde 1 visible, Mario caché, ATH coupé, caméra programmable sur le curseur.
# Chargé après dialogues.patch.py : son lot 3 (Lubba) s'accroche à la ligne « Meister » que dialogues crée dans NameObjFactory.
exec(open(str(BASE/"claude-v1/v1-carte-dessin.patch.py"),encoding="utf-8").read())
# 11 nov., carte-monde : carte du monde fidele (0 plantage sur 22 essais avec, 0 sur 11 sans, sur c200)
exec(open(str(BASE/"claude-carte-v1/carte-fidele.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-carte-v1/lubba-carte.patch.py"),encoding="utf-8").read())  # 11 nov., carte-monde : Lubba cache hors de sa conversation   [c205]
exec(open(str(BASE/"claude-v1/etape8/scenario2.patch.py"),encoding="utf-8").read())
# Retour du niveau au vaisseau (cap-v1 v9s, 7 novembre) : scénario 1 si étoile neuve, 2 sinon.
exec(open(str(BASE/"claude-v1/etape8/retour-niveau.patch.py"),encoding="utf-8").read())
# Passages (ChangeRoom, ItemRoomDoor, WorldWarpPoint) : copie mise de côté par cap-v1 dans claude-v1/etape8/arrete, fichier autonome depuis le 5 novembre 21:07.
exec(open(str(BASE/"claude-v1/etape8/arrete/passages.patch.py"),encoding="utf-8").read())
# Vaisseau, caméra (8 novembre) : MarioFaceEndStartPosCameraSetter porté, fin de la caméra de départ.
exec(open(str(RUN/"vaisseau/camera-depart.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/etape8/boucle.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-transfo/personnages.patch.py"),encoding="utf-8").read())
# Lot pnj (8 novembre) : banque KinopioBank et facteur KinopioPostman d'après le DOL.
exec(open(str(BASE/"claude-pnj/pnj.patch.py"),encoding="utf-8").read())
# TalkDirector::_50 à faux dans le constructeur (DOL 0x80378F00) : parler d'abord à StarListBoard ne plante plus.
exec(open(str(BASE/"claude-pnj/talkdirector-50.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-transfo/information.patch.py"),encoding="utf-8").read())
# Lot prologue de cap-v1 (v9r, 7 novembre), ordre de claude-v1/run/patches.py.
exec(open(str(BASE/"claude-transfo/prologue-textes.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-transfo/prologue-livre.patch.py"),encoding="utf-8").read())
# P4 partie 1 de port-messages (8 novembre) : démo d'ouverture, livre, rencontre avec Tico.
exec(open(str(BASE/"claude-transfo/prologue-demos.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-prologue.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-mode2d.patch.py"),encoding="utf-8").read())
# Lot cap-v1 v9w (8 novembre) : caméra du prologue, blocs 2D, ciel du vaisseau, ciel du livre.
exec(open(str(BASE/"claude-v1/v1-camera.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-blocs2d.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-ciel.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-livre.patch.py"),encoding="utf-8").read())
# Lot P5 de prologue-village (8 novembre) : village du prologue jusqu'à l'anneau.
# village-2 (8 novembre) : avec MeetKoopa, ses 5 cristaux tombent à leur place (plus en 0,0,0).
exec(open(str(BASE/"claude-village/livre/village-2.patch.py"),encoding="utf-8").read())
# P4 partie 2 de port-messages (8 novembre) : démo MeetKoopa (attaque du château).
exec(open(str(BASE/"claude-transfo/prologue-koopa.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-village/cadre/cadre.patch.py"),encoding="utf-8").read())  # 10 nov., prologue-village : livre dessine a part, setFovy(15)
exec(open(str(BASE/"claude-village/cadre/bandes.patch.py"),encoding="utf-8").read())  # 10 nov., prologue-village : pas de bandes de cinema avec le livre
exec(open(str(BASE/"claude-v1/v1-koopa-camera.patch.py"),encoding="utf-8").read())  # 10 nov., cap-v1 : camera de la demo de Bowser
exec(open(str(BASE/"claude-v1/v1-koopa-ciel.patch.py"),encoding="utf-8").read())  # 10 nov., cap-v1 : ciel violet (KoopaBackEffect)
exec(open(str(BASE/"claude-v1/v1-tico-spindriver.patch.py"),encoding="utf-8").read())  # 11 nov., cap-v1 : demo de l'etoile de fin du prologue (Tico de demo inscrits)
exec(open(str(BASE/"claude-v1/v1-demo-visible.patch.py"),encoding="utf-8").read())  # 11 nov., cap-v1 : Mario cache par la colonne Visible des demos G2
exec(open(str(BASE/"claude-v1/v1-demo-actions-g2.patch.py"),encoding="utf-8").read())  # 11 nov., cap-v1 : tests apparition/foncteur/nerf des demos en numerotation G2 (1, 3, 4)   [c205]
# EN ATTENTE (10 nov., pilotage : doublon possible du cadre de prologue-village) : exec(open(str(BASE/"claude-v1/v1-livre-cadre.patch.py"),encoding="utf-8").read())  # 10 nov., cap-v1 : livre a l'echelle de l'angle de vue
exec(open(str(BASE/"claude-transfo/prologue-attente.patch.py"),encoding="utf-8").read())  # 10 nov., port-messages : la demo attend le livre
exec(open(str(BASE/"claude-v1/v1-demo-camera-livre.patch.py"),encoding="utf-8").read())  # 11 nov., cap-v1 : camera de demo gardee pendant l attente du livre   [c206]
exec(open(str(BASE/"claude-transfo/prologue-scene.patch.py"),encoding="utf-8").read())  # 10 nov., port-messages : mise en scene du Luma (0x800209B0)
exec(open(str(BASE/"claude-v1/v1-etape8a.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-v1/v1-fichiers.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/fichiers-son_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/musiques-v1_patch.py"),encoding="utf-8").read())


exec(open(str(BASE/"claude-audio/sons7_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/sons8_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/sons9_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/titre-son_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/titre-son2_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/vaisseau-son_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/prologue-son_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/prologue-son2_patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-audio/couche-son_patch.py"),encoding="utf-8").read())  # 11 nov., audio : couche son des zones (<zone>Sound.arc)
exec(open(str(BASE/"claude-audio/couche-son2_patch.py"),encoding="utf-8").read())  # 11 nov., audio : sons de niveau qui perdent leur canal   [c205]
exec(open(str(BASE/"claude-audio/lettre-son_patch.py"),encoding="utf-8").read())  # 11 nov., audio : voix de la lettre de Peach   [c206]
exec(open(str(BASE/"claude-audio/panneau-son_patch.py"),encoding="utf-8").read())  # 11 nov., audio : sons du panneau de la carte   [c207]
exec(open(str(BASE/"claude-audio/voix-son_patch.py"),encoding="utf-8").read())  # 12 nov., audio : volume des musiques (BgmParam), sons de demo rejoues   [c209]
# RETIRE (11 nov., cadre-luma : livre dans la passe 2D 0x804524C0, c'est livre-2d qui est juste) : exec(open(str(BASE/"claude-cadreluma/cadreluma.patch.py"),encoding="utf-8").read())  # 11 nov., cadreluma : livre apres les effets d'image
# titre-attente (integration) : sans STM_TITLE en V1, ne plus attendre la musique au titre (titre fige sur c189).
exec(open(str(BASE/"claude-run/titre-attente.patch.py"),encoding="utf-8").read())
# entrees-hote (integration, 8 nov.) : sous PETARI_ENTREES_HOTE=0 (pose par run.sh hors partie-*), vraies entrees ignorees.
exec(open(str(BASE/"claude-run/entrees-hote.patch.py"),encoding="utf-8").read())
# 11 nov., prologue-village : texte du livre remis en mouvement pendant la demo de Bowser (Appear jamais joue sur c200)
exec(open(str(BASE/"claude-village/koopa/texte.patch.py"),encoding="utf-8").read())
exec(open(str(BASE/"claude-bandegrise/livre-2d.patch.py"),encoding="utf-8").read())  # 11 nov., bande-grise : livre dessine apres les mises en page (G2 0x804524C0)
exec(open(str(BASE/"claude-cadreluma/depart-livre.patch.py"),encoding="utf-8").read())  # 11 nov., cadre-luma : depart differe des demos du livre (0x80136DE0)
exec(open(str(BASE/"claude-cadreluma/attente-parties.patch.py"),encoding="utf-8").read())  # 11 nov., cadre-luma : pause entre les parties des demos du livre (0x8013C160)   [c206]
exec(open(str(BASE/"claude-cadreluma/fin-livre-libre.patch.py"),encoding="utf-8").read())  # 11 nov., cadre-luma : fin de demo quand le livre est deja libre (0x80137860 / 0x801476E0)   [c207]
exec(open(str(BASE/"claude-cadreluma/page-livre.patch.py"),encoding="utf-8").read())  # 12 nov., cadre-luma : icone A et alignement des lignes des pages du livre (0x80459240 -> 0x80147390, 0x805A97B0)   [c209]
exec(open(str(BASE/"claude-transfo/hud-etoiles.patch.py"),encoding="utf-8").read())  # 11 nov., port-messages : icone arc-en-ciel des Star Bits au vaisseau et sur la carte (DOL 0x80498CA0)
exec(open(str(BASE/"claude-village/tuyau/tuyau.patch.py"),encoding="utf-8").read())  # 11 nov., prologue-village : tuyau du prologue (couleur, sons, EarthenPipePictureBook)   [c206]
exec(open(str(BASE/"claude-village/carapace/carapace.patch.py"),encoding="utf-8").read())  # 12 nov., prologue-village : pause des parties de Bowser (0x8013C160)   [c209]


exec(open(str(BASE/"claude-boss2/boss-demo.patch.py"),encoding="utf-8").read())  # 11 nov., vaisseau-pnj : Mario place par les points GeneralPos dans les demos du boss (oeuf, PowerUp, Death)   [c207]
exec(open(str(BASE/"claude-carte-v1/carte-entrees.patch.py"),encoding="utf-8").read())  # 11 nov., carte-monde : dialogue de Lubba, confirmation du vaisseau, clic vise   [c207]
exec(open(str(BASE/"claude-carte-v1/carte-route.patch.py"),encoding="utf-8").read())  # 12 nov., carte-monde : le vaisseau roule sur les routes   [c209]
exec(open(str(BASE/"claude-carte-v1/carte-ciel.patch.py"),encoding="utf-8").read())  # 12 nov., carte-monde : ciel VR_GrandGalaxy cree comme Sky (grille de lignes)   [c209]
exec(open(str(BASE/"claude-carte-v1/carte-fondu.patch.py"),encoding="utf-8").read())  # 12 nov., carte-monde : fondus blancs vaisseau <-> carte   [c209]
exec(open(str(BASE/"claude-carte-v1/tico-gourmand.patch.py"),encoding="utf-8").read())  # 11 nov., carte-monde : Luma gourmand, corps Small0 (DOL 0x80369630)   [c207]
exec(open(str(BASE/"claude-v1/v1-placement-attente.patch.py"),encoding="utf-8").read())  # 12 nov., cap-v1 : animation Wait et remise a zero de Mario quand le jeu le place (0x8004FD80, 0x8004FC50, 0x801468A0)   [c209]

def main():
    units = [{"name": "SceneDataInitializer", "object": "SceneDataInitializer.o",
              "recipe": "compile-sdi.json", "source": "src/SceneDataInitializer.sjis.cpp"}]
    for name, spec in PATCHES.items():
        data = pathlib.Path(spec["source"]).read_bytes()
        for old, new in spec["edits"]:
            if data.count(old) != 1:
                sys.exit(f"{name}: ancre trouvée {data.count(old)} fois : {old[:70]!r}")
            data = data.replace(old, new)
        for old, new in spec.get("all", []):
            data = data.replace(old, new)
        if spec.get("header"):
            data = b"#include <cstdlib>\n" + data
        data = spec.get("prefix", b"") + data
        target = RUN / "src" / f"{name}.sjis.cpp"
        target.write_bytes(data)
        units.append({"name": name, "object": spec["object"], "recipe": spec.get("recipe", "compile-sdi.json"),
                      "source": f"src/{name}.sjis.cpp", "include": str(pathlib.Path(spec["source"]).parent),
                      "add": spec.get("add", False), "extra_include": spec.get("extra_include")})
    json.dump(units, open(RUN / "units.json", "w"), indent=1)
    print(" ".join(u["name"] for u in units))


if __name__ == "__main__":
    main()
