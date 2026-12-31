# Sélection d'étoile G2 (ScenarioSelect), entre le fichier et le niveau. Écrit d'après le DOL (0x8048D330-0x8048F4C0) et Dolphin (e13-e15).
# À exécuter depuis patches.py juste avant `def main():`, après les patchs d'étape V1 :
#   exec(open(str(BASE/"claude-scenario/scenario.patch.py"), encoding="utf-8").read())
# Sous PETARI_V1 seulement. requestGalaxyMove passe par la sélection ; PETARI_V1_SAUT va droit au niveau, sauf avec PETARI_V1_SELECTION=1.
_LI = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/layout-integration-v35"
_G2 = b'NativeStationedG2::active()'
PATCHES["ScenarioSelectLayout"] = {
    "source": _LI / "ScenarioSelectLayout.sjis.cpp",
    "object": "ScenarioSelectLayout.o",
    "recipe": "compile-sdi.json",
    "extra_include": str(_LI / "include"),
    "prefix": b'#include <cstdio>\nstatic bool gScenarioRetour=false;\n',
    "edits": [
        # 0x8048D650 : 6 étoiles, nouveaux panneaux New/NewStar/NewComet, compteur BestTime/RaceTime, retour seulement avec au moins une étoile.
        (b'    if (NativeStationedG2::active()) OSPanic(__FILE__, __LINE__, "SB4 scenario-menu selection/camera path is outside the native fixture profile");\n',
         b'    if (' + _G2 + b') {\n'
         b'        MR::showLayout(this);\n'
         b'        s32 normalNum, extraNum;\n'
         b'        const bool isNew = calcDisplayScenarioNum(&normalNum, &extraNum);\n'
         b'        extraNum = 0; // 0x8048E5A0 : les vertes ne comptent qu\'apres la fin a 120 etoiles\n'
         b'        MR::startPaneAnim(this, "ScenarioSelect", "Appear", 0);\n'
         b'        MR::setPaneAnimFrameAndStop(this, "ScenarioSelect", 0.0f, 0);\n'
         b'        startAnimAllNewPane("Appear");\n'
         b'        setAnimRateAllNewPane(0.0f);\n'
         b'        MR::startPaneAnim(this, "ScenarioFrame", "Wait", 0);\n'
         b'        MR::startPaneAnim(this, "StarTop", "StarPositionTop", 0);\n'
         b'        MR::setPaneAnimFrameAndStop(this, "StarTop", normalNum - 1, 0);\n'
         b'        mStarTopFollowPos.set(0.0f, 50.0f);\n'
         b'        MR::setTextBoxMessageRecursive(this, "Galaxy", MR::getCurrentGalaxyNameOnCurrentLanguage());\n'
         b'        MR::hidePaneRecursive(this, "Scenario");\n'
         b'        setPlayerLeft();\n'
         b'        LayoutActor::appear();\n'
         b'        for (const char* pane : {"New", "NewStar", "NewComet", "NewGreenComet1", "NewGreenComet2", "NewGreenComet3"}) MR::hidePaneRecursive(this, pane);\n'
         b'        appearAllStar(normalNum, extraNum, isNew);\n'
         b'        if (isNew) {\n'
         b'            MR::showPaneRecursive(this, "New");\n'
         b'            MR::copyPaneTrans(&mNewTextFollowPos, this, ::cStarPaneName[normalNum - 1]);\n'
         b'        }\n'
         b'        for (const char* pane : {"BestTime", "RaceTime"}) {\n'
         b'            MR::startPaneAnim(this, pane, "SelectIn", 0);\n'
         b'            MR::setPaneAnimFrameAndStop(this, pane, 0.0f, 0);\n'
         b'        }\n'
         b'        mScenarioSky->mTranslation.set(::cSkyTrans);\n'
         b'        mScenarioSky->mScale.set(::cSkyScale);\n'
         b'        mScenarioSky->appear();\n'
         b'        MultiScene::startBtk(mScenarioSky, "ScenarioSelectSky");\n'
         b'        MR::hidePaneRecursive(this, "CometAppear");\n'
         b'        mSelectedScenarioNo = -1;\n'
         b'        _24 = 0;\n'
         b'        _28 = 0;\n'
         b'        gScenarioRetour = GameDataFunction::calcCurrentPowerStarNum() > 0;\n'
         b'        std::fprintf(stderr, "[scenario] apparition etoiles=%d nouvelle=%d retour=%d\\n", int(normalNum), int(isNew), int(gScenarioRetour));\n'
         b'        setNerve(GET_NERVE(ScenarioSelectLayout, ScenarioSelectLayoutNrvAppearStar));\n'
         b'        return;\n'
         b'    }\n'),
        # 0x8048DFD0 : G2 n'a plus BestScore ; BestTime porte le meilleur temps ou reste replié.
        (b'void ScenarioSelectLayout::fadeInText() {\n    const char* stageName = MR::getCurrentStageName();\n',
         b'void ScenarioSelectLayout::fadeInText() {\n    const char* stageName = MR::getCurrentStageName();\n'
         b'    if (' + _G2 + b') {\n'
         b'        _A4 = 0;\n'
         b'        _A8 = mSelectedScenarioNo;\n'
         b'        MR::setTextBoxMessageRecursive(this, "Scenario", MR::getScenarioNameOnCurrentLanguage(stageName, mSelectedScenarioNo));\n'
         b'        MR::showPaneRecursive(this, "Scenario");\n'
         b'        MR::startPaneAnim(this, "Scenario", "SelectIn", 0);\n'
         b'        for (const char* pane : {"BestTime", "RaceTime"}) {\n'
         b'            MR::startPaneAnim(this, pane, "SelectIn", 0);\n'
         b'            MR::setPaneAnimFrameAndStop(this, pane, 0.0f, 0);\n'
         b'        }\n'
         b'        return;\n'
         b'    }\n'),
        (b'void ScenarioSelectLayout::fadeOutText() {\n    const char* stageName = MR::getCurrentStageName();\n\n    _A4 = 1;\n\n    MR::startPaneAnim(this, "Scenario", "SelectOut", 0);\n',
         b'void ScenarioSelectLayout::fadeOutText() {\n    const char* stageName = MR::getCurrentStageName();\n\n    _A4 = 1;\n\n    MR::startPaneAnim(this, "Scenario", "SelectOut", 0);\n'
         b'    if (' + _G2 + b') return;\n'),
        (b'bool ScenarioSelectLayout::tryCancel() {\n',
         b'bool ScenarioSelectLayout::tryCancel() {\n    if (' + _G2 + b' && !gScenarioRetour) return false;\n'),
        (b'void ScenarioSelectLayout::startAnimAllNewPane(const char* pAnimName) {\n',
         b'void ScenarioSelectLayout::startAnimAllNewPane(const char* pAnimName) {\n'
         b'    if (' + _G2 + b') {\n'
         b'        for (const char* pane : {"New", "NewStar", "NewComet", "NewGreenComet1", "NewGreenComet2", "NewGreenComet3"}) MR::startPaneAnim(this, pane, pAnimName, 0);\n'
         b'        return;\n'
         b'    }\n'),
        (b'void ScenarioSelectLayout::setAnimRateAllNewPane(f32 rate) {\n',
         b'void ScenarioSelectLayout::setAnimRateAllNewPane(f32 rate) {\n'
         b'    if (' + _G2 + b') {\n'
         b'        for (const char* pane : {"New", "NewStar", "NewComet", "NewGreenComet1", "NewGreenComet2", "NewGreenComet3"}) MR::setPaneAnimRate(this, pane, rate, 0);\n'
         b'        return;\n'
         b'    }\n'),
        # 0x8048ECC0 : musique de sélection G2.
        (b'        if (!MR::isPlayingStageBgmName("BGM_SENARIO_SEL")) {\n            MR::startStageBGM("BGM_SENARIO_SEL_2", false);\n        }\n',
         b'        if (' + _G2 + b') MR::startStageBGM("BGM_SMG2_COURSESELECT02", false);\n'
         b'        else if (!MR::isPlayingStageBgmName("BGM_SENARIO_SEL")) {\n            MR::startStageBGM("BGM_SENARIO_SEL_2", false);\n        }\n'),
        (b'        startAnimAllNewPane("NewWait");\n        mBackButton->appear();\n',
         b'        startAnimAllNewPane("NewWait");\n        if (gScenarioRetour) mBackButton->appear();\n'),
        (b'    if (trySelect()) {\n        _28 = true;\n',
         b'    if (trySelect()) {\n        std::fprintf(stderr, "[scenario] choix scenario=%d\\n", int(mSelectedScenarioNo));\n        _28 = true;\n'),
        (b'        MR::startCSSound("CS_CLICK_CLOSE", nullptr, 0);\n        mBackButton->disappear();\n',
         b'        MR::startCSSound("CS_CLICK_CLOSE", nullptr, 0);\n        if (gScenarioRetour) mBackButton->disappear();\n'),
        (b'void ScenarioSelectLayout::exeDisappear() {\n    if (MR::isFirstStep(this)) {\n',
         b'void ScenarioSelectLayout::exeDisappear() {\n    if (MR::isFirstStep(this)) {\n        std::fprintf(stderr, "[scenario] fermeture\\n");\n'),
    ],
    "all": [(b'for (s32 i = 0; i < 7; i++)', b'for (s32 i = 0; i < 6; i++)'), (b'for (s32 i = 0; i < 7; ++i)', b'for (s32 i = 0; i < 6; ++i)')],
}
PATCHES["ScenarioSelectLayout"]["prefix"] += b'#include "Game/System/GameDataFunction.hpp"\n'
# Le niveau démarre comme le jeu : la scène est demandée sans scénario, la sélection s'ouvre, et le fil d'init attend le choix.
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'void v1AllerAuNiveau() {\n', b'void v1AllerAuNiveau(bool selection) {\n'),
    (b'    gV1SceneOrdinaire=false;started.store(false);\n'
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage(stageName);\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n',
     b'    gV1SceneOrdinaire=false;started.store(false);\n'
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage(stageName);\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=selection?-1:1;controller->mNextSceneControlInfo.mSelectedScenarioNo=selection?-1:1;\n'
     b'    controller->requestChangeScene();\n'
     b'    if(selection){controller->startScenarioSelectScene();MR::setStarPointerModeBase();std::fprintf(stderr,"[scenario] selection demandee\\n");}\n'),
    (b'        if(saut&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau();\n',
     b'        if(saut&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau(std::getenv("PETARI_V1_SELECTION")!=nullptr);\n'),
    (b'void v1AllerAuNiveau();\nvoid startWhenReady(', b'void v1AllerAuNiveau(bool selection);\nvoid startWhenReady('),
    (b'    void init() override {\n        if (NativeOriginalStageComposition::requested()) { initComposition(); return; }\n',
     b'    void init() override {\n'
     b'        if(std::getenv("PETARI_V1")&&!MR::isScenarioDecided()){\n'
     b'            std::fprintf(stderr,"[scenario] init en attente du choix\\n");\n'
     b'            MR::suspendAsyncExecuteThread("\\203\\126\\201\\133\\203\\223\\217\\211\\212\\372\\211\\273");\n'
     b'            std::fprintf(stderr,"[scenario] init reprise, scenario=%d\\n",int(MR::getCurrentScenarioNo()));\n'
     b'        }\n'
     b'        if (NativeOriginalStageComposition::requested()) { initComposition(); return; }\n'),
]
PATCHES["GameSequenceFunction"]["prefix"] = PATCHES["GameSequenceFunction"]["prefix"].replace(b'void v1AllerAuNiveau();', b'void v1AllerAuNiveau(bool selection);')
PATCHES["GameSequenceFunction"]["edits"] = [(a, b.replace(b'NativeMarioFixture::v1AllerAuNiveau();', b'NativeMarioFixture::v1AllerAuNiveau(true);')) for a, b in PATCHES["GameSequenceFunction"]["edits"]]
# 0x80266F00 : l'étoile G2 reprend l'archive PowerStar, avec les animations de couleur PowerStarColor (btp, brk, btk, bva).
PATCHES["ScenarioSelectStar"]["edits"] = PATCHES["ScenarioSelectStar"].get("edits", []) + [
    (b'    MultiScene::startBtp(this, "PowerStar");\n    MultiScene::startBva(this, "PowerStar");\n'
     b'    MultiScene::setBtpFrameAndStop(this, PowerStar::getBtpFrameCurrentStage(mScenarioNo));\n',
     b'    {\n'
     b'        ModelManager* model = getModelManager();\n'
     b'        const f32 color = PowerStar::getBtpFrameCurrentStage(mScenarioNo);\n'
     b'        model->startBtp("PowerStarColor");\n'
     b'        model->startBrk("PowerStarColor");\n'
     b'        model->startBtk("PowerStarColor");\n'
     b'        model->startBva("PowerStarColor");\n'
     b'        for (J3DFrameCtrl* ctrl : {model->getBtpCtrl(), model->getBrkCtrl(), model->getBtkCtrl()}) {\n'
     b'            ctrl->setFrame(color);\n'
     b'            ctrl->setRate(0.0f);\n'
     b'        }\n'
     b'    }\n'),
]
PATCHES["ScenarioSelectStar"]["prefix"] = b'#include "Game/LiveActor/ModelManager.hpp"\n#include <JSystem/J3DGraphAnimator/J3DAnimation.hpp>\n' + PATCHES["ScenarioSelectStar"].get("prefix", b"")
