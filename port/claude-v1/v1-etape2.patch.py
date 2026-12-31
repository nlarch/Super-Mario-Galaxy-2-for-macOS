# V1 étape 2 : derrière PETARI_V1=1, la fin du logo mène à la scène FileSelect au lieu du niveau.
# À exécuter depuis patches.py, juste avant `def main():` :
#   exec(open(str(BASE/"claude-v1/v1-etape2.patch.py"), encoding="utf-8").read())
# Sans PETARI_V1, aucun chemin ne change : le mode diagnostic et le lanceur restent identiques.
_V1 = b'std::getenv("PETARI_V1")'
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage(stageName);\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n',
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage(' + _V1 + b'?"FileSelect":stageName);\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n'
     b'    if(' + _V1 + b')std::fprintf(stderr,"[v1] logo fini, demande de FileSelect\\n");\n'),
    (b'    return enabled() && name && std::strcmp(name,"Game")==0 ? new NativeMarioGameScene() : nullptr;\n',
     b'    if(' + _V1 + b'){auto* c=SingletonHolder<GameSystem>::get()->mSceneController;if(c&&(std::strcmp(c->mNextSceneControlInfo.mStage,"FileSelect")==0||std::strcmp(c->mCurrSceneControlInfo.mStage,"FileSelect")==0)){std::fprintf(stderr,"[v1] scene Game ordinaire pour FileSelect\\n");return nullptr;}}\n'
     b'    return enabled() && name && std::strcmp(name,"Game")==0 ? new NativeMarioGameScene() : nullptr;\n'),
    (b'    if (!requested || started || std::strcmp(controller->mCurrSceneControlInfo.mScene,"Game")!=0\n',
     b'    if(' + _V1 + b'&&requested&&!started&&std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")==0){\n'
     b'        {const char* t="\\203\\126\\201\\133\\203\\223\\217\\211\\212\\372\\211\\273";if(MR::isSuspendedAsyncExecuteThread(t)){MR::resumeAsyncExecuteThread(t);std::fprintf(stderr,"[v1] init FileSelect reveillee\\n");}}\n'
     b'        if(controller->isReadyToStartScene()){GameSequenceFunction::startScene();started.store(true);MR::forceOpenWipeFade();std::fprintf(stderr,"[v1] FileSelect demarre\\n");}\n'
     b'        return;\n'
     b'    }\n'
     b'    if (!requested || started || std::strcmp(controller->mCurrSceneControlInfo.mScene,"Game")!=0\n'),
]
# La scène FileSelect n'a pas d'archive de messages de zone : on laisse le chargeur sans état de scène.
PATCHES["NativeLmsHolder"]["edits"].append((
    b'    if(!rootName || std::strcmp(rootName,"IslandFleetGalaxy")) return Status::UnsupportedFile;\n',
    b'    if(' + _V1 + b'&&rootName&&!std::strcmp(rootName,"FileSelect")){std::fprintf(stderr,"[v1] pas de messages de zone pour FileSelect\\n");return Status::Ok;}\n'
    b'    if(!rootName || std::strcmp(rootName,"IslandFleetGalaxy")) return Status::UnsupportedFile;\n'))
PATCHES["NativeLmsHolder"]["prefix"] = b"#include <cstdio>\n#include <cstdlib>\n" + PATCHES["NativeLmsHolder"].get("prefix", b"")
# FileSelect tourne sur une scène Game ordinaire : son Mario n'a pas de propriétaire de composition.
PATCHES["NativeMarioFixture"]["edits"].append((
    b'        if (!scene) OSPanic(__FILE__,__LINE__,"source Mario init2 without composition scene owner");\n',
    b'        if(!scene&&' + _V1 + b')return;\n'
    b'        if (!scene) OSPanic(__FILE__,__LINE__,"source Mario init2 without composition scene owner");\n'))
# Le ciel de FileSelect : le disque G2 fournit BeyondTitleSky, sans animation d'os.
_LEG = BASE / "orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/offline/build-v2/legacy-sjis"
PATCHES["FileSelectSky"] = {
    "source": _LEG / "src/Game/Map/FileSelectSky.cpp",
    "object": "FileSelectSky.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "edits": [(b'    initModelManagerWithAnm("CometNearOrbitSky", nullptr, false);\n',
               b'    initModelManagerWithAnm(std::getenv("PETARI_V1") ? "BeyondTitleSky" : "CometNearOrbitSky", nullptr, false);\n'),
              (b'        MR::startBck(this, "CometNearOrbitSky");\n        MR::startBtk(this, "CometNearOrbitSky");\n',
               b'        if (std::getenv("PETARI_V1")) MR::startBtk(this, "BeyondTitleSky");\n'
               b'        else { MR::startBck(this, "CometNearOrbitSky"); MR::startBtk(this, "CometNearOrbitSky"); }\n')],
}
# G2 n'a pas de calque BrosButton (choix Mario/Luigi de G1) : le bouton reste mort sous PETARI_V1.
PATCHES["BrosButton"] = {
    "source": _LEG / "src/Game/Screen/BrosButton.cpp",
    "object": "BrosButton.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "edits": [(b'void BrosButton::init(const JMapInfoIter& rIter) {\n',
               b'void BrosButton::init(const JMapInfoIter& rIter) {\n    if (std::getenv("PETARI_V1")) { kill(); return; }\n'),
              (b'void BrosButton::appear(bool isSelectedMario) {\n',
               b'void BrosButton::appear(bool isSelectedMario) {\n    if (std::getenv("PETARI_V1")) return;\n')],
}
# Interrupteur central : tant que la scène V1 n'est pas le niveau, la composition du niveau est inactive.
# patch_sdi.py a déjà écrit la source quand ce fichier s'exécute (ordre de bg.sh et cycle.sh).
_sdi = RUN / "src/SceneDataInitializer.sjis.cpp"
_d = _sdi.read_bytes()
_a = b'bool requested(){\n    const char* value=std::getenv("PETARI_NATIVE_ORIGINAL_STAGE_COMPOSITION");if(!value)return false;\n'
if b'gV1SceneOrdinaire' not in _d:
    if _d.count(_a) != 1: sys.exit("ancre requested introuvable")
    _sdi.write_bytes(_d.replace(_a, b'bool requested(){\n    if(gV1SceneOrdinaire)return false;\n' + _a[len(b'bool requested(){\n'):]).replace(
        b'namespace NativeOriginalStageComposition {\n', b'bool gV1SceneOrdinaire=false;\nnamespace NativeOriginalStageComposition {\n', 1))
PATCHES["NativeMarioFixture"]["prefix"] = b"extern bool gV1SceneOrdinaire;\n" + PATCHES["NativeMarioFixture"]["prefix"]
# Sans composition, MessageHolder refuse les scènes G2 : FileSelect n'a pas de messages de zone.
PATCHES["MessageHolder"] = {
    "source": COMP / "scene-message-flow-msbf-v1/src/MessageHolder.sjis.cpp",
    "object": "MessageHolder.o",
    "recipe": "compile-lms.json",
    "header": True,
    "edits": [(b'        OSPanic(__FILE__, __LINE__, "SB4 scene/MSBF message flow is not yet integrated");\n',
               b'        if (std::getenv("PETARI_V1")) return;\n'
               b'        OSPanic(__FILE__, __LINE__, "SB4 scene/MSBF message flow is not yet integrated");\n')],
}
# Le premier StarPiece marque la fin du placement de FileSelect : la composition du niveau se retire ici,
# car le chargement de la scène et son placement passent encore par elle.
PATCHES["StarPiece"]["prefix"] = b"extern bool gV1SceneOrdinaire;\n" + PATCHES["StarPiece"].get("prefix", b"")
PATCHES["StarPiece"]["edits"].append((
    b'void StarPiece::init(const JMapInfoIter& rIter) {\n',
    b'void StarPiece::init(const JMapInfoIter& rIter) {\n    if(std::getenv("PETARI_V1")&&MR::isEqualStageName("FileSelect"))gV1SceneOrdinaire=true;\n'))
# Les effets du logo de titre G1 n'existent pas dans les données G2 : sous PETARI_V1, le logo s'affiche sans eux.
_TITRE = _LEG / "src/Game/Screen/TitleSequenceProduct.cpp"
PATCHES["TitleSequenceProduct"] = {
    "source": _TITRE,
    "object": "TitleSequenceProduct.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "edits": [],
    "all": [(b'MR::emitEffect(mLogoLayout,', b'if (!std::getenv("PETARI_V1")) MR::emitEffect(mLogoLayout,'),
            (b'MR::deleteEffect(mLogoLayout,', b'if (!std::getenv("PETARI_V1")) MR::deleteEffect(mLogoLayout,'),
            (b'MR::forceDeleteEffect(mLogoLayout,', b'if (!std::getenv("PETARI_V1")) MR::forceDeleteEffect(mLogoLayout,')],
}
PATCHES["NativeMarioFixture"]["prefix"] = b"namespace MR { void forceOpenWipeFade(); }\n" + PATCHES["NativeMarioFixture"]["prefix"]
# Caméra de l'écran de fichiers : distances mesurées dans le DOL (0x80648B18-0x80648B3C), différentes de G1.
PATCHES["FileSelectCameraController"] = {
    "source": _LEG / "src/Game/Map/FileSelectCameraController.cpp",
    "object": "FileSelectCameraController.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "edits": [(b'    const Vec cFarTarget = {0.0f, 800.0f, 0.0f};\n    const Vec cFarPoint = {0.0f, 0.0f, 15000.0f};\n    const Vec cNearTargetOffset = {0.0f, 1100.0f, 0.0f};\n',
               b'    const bool cV1 = std::getenv("PETARI_V1") != nullptr;\n'
               b'    const Vec cFarTarget = {0.0f, cV1 ? 1500.0f : 800.0f, 0.0f};\n'
               b'    const Vec cFarPoint = {0.0f, cV1 ? 1500.0f : 0.0f, cV1 ? 10000.0f : 15000.0f};\n'
               b'    const Vec cNearTargetOffset = {0.0f, cV1 ? 1400.0f : 1100.0f, 0.0f};\n')],
}
# exeDead du titre ne tourne que si FileSelector rappelle updateNerve : sans cela, le logo reste figé sur son flash blanc.
PATCHES["FileSelector"] = {
    "source": _LEG / "src/Game/Map/FileSelector.cpp",
    "object": "FileSelector.cpp.o",
    "recipe": "compile-liveactor.json",
    "header": True,
    "edits": [(b'        FILE_SELECTOR_MILESTONE("FileSelector.TitleEnd");\n',
               b'        FILE_SELECTOR_MILESTONE("FileSelector.TitleEnd");\n'
               b'        if (std::getenv("PETARI_V1")) { mTitle->kill(); mTitle->updateNerve(); std::fprintf(stderr, "[v1] logo de titre retire\\n"); }\n')],
}
# Le vrai ciel de FileSelect est l'objet placé BeyondTitleSky (ProductMapObjDataTable : ProjectionMapSky).
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "StarPieceCluster")) {\n',
    b'            if (' + _V1 + b' && MR::isEqualString(pName, "BeyondTitleSky")) {\n'
    b'                static const Name2CreateFunc sourceTitleSky = {"BeyondTitleSky", createNameObj< ProjectionMapSky >, "BeyondTitleSky"};\n'
    b'                return &sourceTitleSky;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "StarPieceCluster")) {\n'))
PATCHES["FileSelector"]["edits"].append((
    b'    mSky->appear();\n',
    b'    if (!std::getenv("PETARI_V1")) mSky->appear();\n'))
# La liste blanche des ciels de composition n'admet que HalfGalaxySky : BeyondTitleSky appartient à FileSelect.
_SKY = COMP / "common-normal-sky-binding-v1"
_cmds = json.load(open(_SKY / "COMPILE-COMMANDS.json"))
_argv = next(c for c in _cmds["commands"] if any(t.endswith("Sky.sjis.cpp") for t in c))
json.dump({"argv": _argv, "cwd": _cmds["cwd"]}, open(RUN / "compile-sky.json", "w"))
PATCHES["Sky"] = {
    "source": _SKY / "src/Sky.sjis.cpp",
    "object": "Sky.o",
    "recipe": "compile-sky.json",
    "header": True,
    "edits": [(b'void validateCompositionSkyArchive(const char* modelName) {\n',
               b'void validateCompositionSkyArchive(const char* modelName) {\n'
               b'    if (std::getenv("PETARI_V1") && modelName && std::strcmp(modelName, "BeyondTitleSky") == 0) return;\n')],
}
# G2 a 3 fichiers en ligne (Dolphin, e02) au lieu de 6 en anneau : sous PETARI_V1, 1 à gauche, 2 au centre, 3 à droite ; 4 à 6 cachés.
PATCHES["FileSelector"]["edits"] += [
    (b'        f32 theta = static_cast< f32 >(-(i + 4)) * thetaStep - ::sItemThetaOffset[i] * MR::pi() / 180.0f;\n',
     b'        if (std::getenv("PETARI_V1")) {\n'
     b'            const s32 id = ::sIndexOrder[i];\n'
     b'            if (id <= 3) _98[i].set((id - 2) * 3000.0f, offset, 0.0f); else _98[i].set(0.0f, offset - 100000.0f, 0.0f);\n'
     b'            continue;\n'
     b'        }\n'
     b'        f32 theta = static_cast< f32 >(-(i + 4)) * thetaStep - ::sItemThetaOffset[i] * MR::pi() / 180.0f;\n'),
    (b'void FileSelector::appearAllItems() {\n    for (int i = 0; i < mItems->getObjNum(); i++) {\n        mItems->getActor(i)->appear();\n',
     b'void FileSelector::appearAllItems() {\n    for (int i = 0; i < mItems->getObjNum(); i++) {\n'
     b'        if (std::getenv("PETARI_V1") && ::sIndexOrder[i] > 3) continue;\n'
     b'        mItems->getActor(i)->appear();\n'),
]
