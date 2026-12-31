# Relance de la scène après une mort de Mario (mode diagnostic). À exécuter depuis patches.py après objets.patch.py :
#   exec(open(str(BASE/"claude-fidelite/reprise.patch.py"), encoding="utf-8").read())
# Utilise PATCHES, DIAG, COMP, BASE de patches.py.
# 1. NativeCompositionAvatarBoundary : les trois prédicats Yoshi exigeaient une publication de la première scène
#    (requirePublication) ; ils renvoient faux sans cette condition, comme la source (mode 0 != 10, ressource absente).
for _fn, _body in (("tryYoshiPushEat", "false"), ("isPlayerElementModeYoshi", "false"), ("tryYoshiLick", "false")):
    PATCHES["NativeCompositionAvatarBoundary"]["edits"].append((
        b"bool " + _fn.encode() + b"() {\n",
        b"bool " + _fn.encode() + b"() {\n    if(" + DIAG + b")return " + _body.encode() + b";\n"))

# 2. nativeSpinRequire : après la demande de relance, l'ancienne scène tourne encore quelques images et
#    SupportPlayOwner::requireLive (SDI et messages invalidés) fait tomber le jeu. En diagnostic : journalisé.
PATCHES["NativeSuperSpinDriverState"] = {
    "source": COMP / "scenario-super-spin-driver-v1/provider-member-v2/generated/src/NativeSuperSpinDriverState.sjis.cpp",
    "object": "NativeSuperSpinDriverState.o",
    "recipe": "compile-spinstate.json",
    "prefix": b"#include <cstdlib>\n#include <cstdio>\n",
    "edits": [
        (b'void nativeSpinRequire(bool condition,const char* why) {\n if(!condition) OSPanic(',
         b'void nativeSpinRequire(bool condition,const char* why) {\n if(!condition&&' + DIAG + b'){static int seen=0;if(seen++<20)std::fprintf(stderr,"[diag-need] spin: %s\\n",why);return;}\n if(!condition) OSPanic('),
    ],
}

# 3. Après requestRestartAfterMiss, l'ancienne scène est retirée mais le contrôleur lui donne encore une image :
#    les gardes de composition (SDI et messages invalidés) tombent une par une (Support, Coin Follow, ...).
#    En diagnostic, cette image est sautée : la scène est déjà condamnée.
PATCHES["NativeMarioFixture"]["edits"].append((
    b"    void executeAction() {\n",
    b"    void executeAction() {\n        if(" + DIAG + b"&&restartPending.load())return;\n"))

# 4. Les mouvements de l'ancienne scène tournent aussi hors du fixture (GameSystemSceneController::updateScene ->
#    SceneFunction::executeMovementList) : un drapeau global posé par la demande de relance les saute jusqu'au retour du départ.
PATCHES["NativeMarioFixture"]["prefix"] = b"bool gDiagSceneRetiring=false;\n" + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"]["edits"] += [
    (b"    restartPending.store(true);\n    started.store(false);",
     b"    restartPending.store(true);\n    gDiagSceneRetiring=" + DIAG + b"!=nullptr;\n    started.store(false);"),
    (b"    const bool restarted=restartPending.exchange(false);\n",
     b"    const bool restarted=restartPending.exchange(false);\n    gDiagSceneRetiring=false;\n"),
]
PATCHES["SceneExecutor"] = {
    "source": COMP / "scenario-cloud-tunnel-v1/provider-cpu-v5/generated/src/SceneExecutor.cpp",
    "object": "SceneExecutor.o",
    "recipe": "compile-sceneexec.json",
    "prefix": b"extern bool gDiagSceneRetiring;\n",
    "edits": [
        (b"void SceneFunction::executeMovementList() {\n",
         b"void SceneFunction::executeMovementList() {\n    if (gDiagSceneRetiring) {\n        return;\n    }\n"),
    ],
}

# 5. La demande de relance tombe au milieu de la liste de mouvements : le reste de l'image (suivi des pièces, etc.)
#    voit une scène déjà invalidée. En diagnostic, la demande est mise en file et exécutée au début de l'image suivante,
#    hors de la liste de mouvements (executeAction).
PATCHES["NativeMarioFixture"]["prefix"] = (b"bool gDiagRestartQueued=false;\nnamespace NativeMarioFixture{void doRestartAfterMissDiag();}\n"
                                           + PATCHES["NativeMarioFixture"]["prefix"])
PATCHES["NativeMarioFixture"]["edits"] += [
    (b"void requestRestartAfterMiss() {\n",
     b"void requestRestartAfterMiss() {\n    if(" + DIAG + b"){gDiagRestartQueued=true;return;}\n    doRestartAfterMissDiag();\n}\nvoid doRestartAfterMissDiag() {\n"),
    (b"        if(" + DIAG + b"&&restartPending.load())return;\n",
     b"        if(" + DIAG + b"&&gDiagRestartQueued){gDiagRestartQueued=false;NativeMarioFixture::doRestartAfterMissDiag();return;}\n"
     b"        if(" + DIAG + b"&&restartPending.load())return;\n"),
]
# La séquence de mort n'est plus dans la nerf d'action : executeAction ne tourne plus. calcAnim tourne à chaque image,
# après la liste de mouvements : c'est là que la demande en file est exécutée.
PATCHES["NativeMarioFixture"]["edits"].append((
    b"    void calcAnim() override {\n        if(diagExitPending&&!isNerve(&action))setNerve(&action);\n",
    b"    void calcAnim() override {\n        if(" + DIAG + b"&&gDiagRestartQueued){gDiagRestartQueued=false;NativeMarioFixture::doRestartAfterMissDiag();return;}\n"
    b"        if(diagExitPending&&!isNerve(&action))setNerve(&action);\n"))

# 6. Reprise au bon point : requestChangeStageAfterMiss du jeu passe *getPlayerRestartIdInfo() comme identifiant de départ
#    (le StartInfo « Mario » de même numéro, p. ex. numéro 3 = (-23175,-7736,-40179)). Le fixture réutilisait l'identifiant initial.
PATCHES["NativeMarioFixture"]["prefix"] = b'#include "Game/Util/SystemUtil.hpp"\n#include "Game/Util/JMapIdInfo.hpp"\n' + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"]["edits"].append((
    b"    controller->mNextSceneControlInfo.setStartIdInfo(*controller->mCurrSceneControlInfo.mStartIdInfo);\n    restartPending.store(true);",
    b"    controller->mNextSceneControlInfo.setStartIdInfo(" + DIAG + b"?*MR::getPlayerRestartIdInfo():*controller->mCurrSceneControlInfo.mStartIdInfo);\n"
    b"    if(" + DIAG + b")std::fprintf(stderr,\"[diag-restart] relance, depart no=%d zone=%d\\n\",int(MR::getPlayerRestartIdInfo()->_0),int(MR::getPlayerRestartIdInfo()->mZoneID));\n"
    b"    restartPending.store(true);"))

# 7. Pendant le retrait de l'ancienne scène, draw() et calcAnim() de la scène du fixture exigent une publication de
#    composition valide (requireSourceCompositionExecution) : sautés tant que gDiagSceneRetiring.
#    Les ancres sont celles du texte d'origine : d'autres patchs (diagExitRan) sont ajoutés plus loin dans la liste.
_REQ = b"        if(NativeOriginalStageComposition::requested())NativeOriginalStageComposition::requireSourceCompositionExecution(*this);\n"
PATCHES["NativeMarioFixture"]["edits"] += [
    (b"    void draw() const override {\n" + _REQ + b"        MR::drawInit();",
     b"    void draw() const override {\n        if(" + DIAG + b"&&gDiagSceneRetiring)return;\n" + _REQ + b"        MR::drawInit();"),
    (_REQ + b"        GameScene::calcAnim();\n",
     b"        if(" + DIAG + b"&&gDiagSceneRetiring)return;\n" + _REQ + b"        GameScene::calcAnim();\n"),
]

# 8. Après une mort, le jeu fait passer hasRetryGalaxySequence() à vrai (requestGalaxyMove type 5) : plus de vol d'introduction
#    (MR::isBeginScenarioStarter) et Mario part du StartInfo demandé. Le progrès de séquence du diagnostic est vide :
#    un drapeau global posé par la relance le remplace.
PATCHES["NativeMarioFixture"]["prefix"] = b"bool gDiagRetried=false;\n" + PATCHES["NativeMarioFixture"]["prefix"]
PATCHES["NativeMarioFixture"]["edits"].append((
    b"    restartPending.store(true);",
    b"    gDiagRetried=gDiagRetried||" + DIAG + b"!=nullptr;\n    restartPending.store(true);"))
PATCHES["SequenceUtil"] = {
    "source": WORK / "macio-mario-source-move-v1/native/block-experiment/offline/fixture-restart-v34/SequenceUtil.sjis.cpp",
    "object": "SequenceUtil.o",
    "recipe": "compile-sequtil.json",
    "prefix": b"extern bool gDiagRetried;\n",
    "edits": [
        (b"        return GameSequenceFunction::hasRetryGalaxySequence();\n",
         b"        return GameSequenceFunction::hasRetryGalaxySequence()||gDiagRetried;\n"),
    ],
}
# Trace des trois premières images de chaque scène : position de Mario à la création.
PATCHES["NativeMarioFixture"]["prefix"] = PATCHES["NativeMarioFixture"]["prefix"].replace(
    b'if(tick%60==0&&std::getenv("PETARI_DIAG_PLACEMENT"))', b'if((tick%60==0||tick<=3)&&std::getenv("PETARI_DIAG_PLACEMENT"))')
