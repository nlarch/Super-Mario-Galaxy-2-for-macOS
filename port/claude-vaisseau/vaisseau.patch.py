# V1 étape 6 : panneau WorldMapAccessPanel du vaisseau et demande de la carte WorldMap01Galaxy. Sous PETARI_V1 seulement.
# À exécuter depuis patches.py après v1-etape6.patch.py :
#   exec(open(str(BASE/"claude-vaisseau/vaisseau.patch.py"),encoding="utf-8").read())
PATCHES["WorldMapAccessPanel"] = {"source": BASE / "claude-vaisseau/WorldMapAccessPanel.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1WorldMapAccessPanel(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "WorldMapAccessPanel")) {\n'
    b'                static const Name2CreateFunc v1Panel = {"WorldMapAccessPanel", createV1WorldMapAccessPanel, "WorldMapAccessPanel"};\n'
    b'                return &v1Panel;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
# Demande de scène comme les autres départs V1 : la carte est une scène Game, scénario 1.
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'void v1AllerAuVaisseau() {\n',
     b'void v1AllerALaCarte() {\n'
     b'    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;\n'
     b'    if(!controller||controller->isExistRequest())return;\n'
     b'    gV1SceneOrdinaire=false;started.store(false);\n'
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage("WorldMap01Galaxy");\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n'
     b'    std::fprintf(stderr,"[v1] depart vers la carte WorldMap01Galaxy\\n");\n'
     b'}\n'
     b'void v1AllerAuVaisseau() {\n'),
]
# Entrée de test : PETARI_V1_STICK="IMAGE:x,y;IMAGE:x,y" (-1 à 1), chaque valeur gardée jusqu'à la suivante ; images de la manette 0.
PATCHES["WPadStick"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis/src/Game/System/WPadStick.cpp",
    "object": "WPadStick.cpp.o",
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n#include <cstring>\n",
    "edits": [(b'    if (!MR::isDeviceFreeStyle(pStatus)) {\n        return;\n    }\n\n    TVec2f stickPrev(mStick);\n'
               b'    mStick.set(pStatus->ex_status.fs.stick.x, pStatus->ex_status.fs.stick.y);\n',
               b'    static const char* const v1Stick = std::getenv("PETARI_V1_STICK");\n'
               b'    float v1X = 0.0f, v1Y = 0.0f;\n'
               b'    if (v1Stick && mPad->mChannel == 0) {\n'
               b'        static unsigned frame = 0;\n'
               b'        ++frame;\n'
               b'        for (const char* p = v1Stick; p && *p;) {\n'
               b'            unsigned at = 0; float x = 0.0f, y = 0.0f;\n'
               b'            if (std::sscanf(p, "%u:%f,%f", &at, &x, &y) != 3) break;\n'
               b'            if (frame >= at) { v1X = x; v1Y = y; }\n'
               b'            p = std::strchr(p, 59);\n'
               b'            if (p) ++p;\n'
               b'        }\n'
               b'    } else if (!MR::isDeviceFreeStyle(pStatus)) {\n        return;\n    }\n\n    TVec2f stickPrev(mStick);\n'
               b'    if (v1Stick && mPad->mChannel == 0) mStick.set(v1X, v1Y);\n'
               b'    else mStick.set(pStatus->ex_status.fs.stick.x, pStatus->ex_status.fs.stick.y);\n')],
}
