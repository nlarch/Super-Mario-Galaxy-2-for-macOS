# V1 étape 4 : entrées scriptées pour le parcours. Sans ces variables, rien ne change.
#   PETARI_V1_TOUCHES="1800:AB;2400:A"  image:boutons (A, B), appui de 20 images
#   PETARI_V1_POINTEUR="2300:0,-0.1;2900:0.28,0.6"  image:x,y (-1 à 1), conservé jusqu'à la ligne suivante
PATCHES["WPadButton"]["edits"].append((
    b'    mRepeat = mTrigger;\n',
    b'    if(mPad->mChannel==0){static const char* const v1=std::getenv("PETARI_V1_TOUCHES");if(v1){static unsigned frame=0;++frame;\n'
    b'        for(const char* p=v1;p&&*p;){const unsigned at=unsigned(std::atoi(p));const char* c=std::strchr(p,58);if(!c)break;++c;u32 mask=0;for(;*c&&*c!=59;++c){if(*c==65)mask|=WPAD_BUTTON_A;if(*c==66)mask|=WPAD_BUTTON_B;}\n'
    b'            if(frame>=at&&frame<at+20)mHold|=mask;if(frame==at)mTrigger|=mask;if(frame==at+20){mHold&=~mask;mRelease|=mask;}p=*c?c+1:nullptr;}}}\n'
    b'    mRepeat = mTrigger;\n'))
PATCHES["WPadPointer"]["edits"].append((
    b'    mIsPointInScreen = mEnablePastCount > 0;\n',
    b'    if(mPad->mChannel==0){static const char* const v1=std::getenv("PETARI_V1_POINTEUR");if(v1){static unsigned frame=0;++frame;float x=0,y=0;bool ok=false;\n'
    b'        for(const char* p=v1;p&&*p;){float a=0,b=0;unsigned at=0;if(std::sscanf(p,"%u:%f,%f",&at,&a,&b)!=3)break;if(frame>=at){x=a;y=b;ok=true;}p=std::strchr(p,59);if(p)++p;}\n'
    b'        if(ok){mPointingPosArray[0].x=x;mPointingPosArray[0].y=y;mHorizonArray[0].x=1.0f;mHorizonArray[0].y=0.0f;mEnablePastCount=1;mDpdValidFg=2;mIsPointerMoved=true;}}}\n'
    b'    mIsPointInScreen = mEnablePastCount > 0;\n'))
# Départ vers le niveau : le choix du fichier (requestGalaxyMove) ou, pour le test, PETARI_V1_SAUT=IMAGE après le début de FileSelect.
PATCHES["NativeMarioFixture"]["edits"] += [
    (b'void requestStartupScene(const char* name) {\n',
     b'void v1AllerAuNiveau() {\n'
     b'    auto* controller=SingletonHolder<GameSystem>::get()->mSceneController;\n'
     b'    if(!controller||controller->isExistRequest())return;\n'
     b'    gV1SceneOrdinaire=false;started.store(false);\n'
     b'    controller->mNextSceneControlInfo.setScene("Game");controller->mNextSceneControlInfo.setStage(stageName);\n'
     b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
     b'    controller->requestChangeScene();\n'
     b'    std::fprintf(stderr,"[v1] depart vers le niveau\\n");\n'
     b'}\n'
     b'void requestStartupScene(const char* name) {\n'),
    (b'    if (!requested || started || std::strcmp(controller->mCurrSceneControlInfo.mScene,"Game")!=0\n',
     b'    if(' + _V1 + b'&&started&&std::strcmp(controller->mCurrSceneControlInfo.mStage,"FileSelect")==0){\n'
     b'        {auto* seq=SingletonHolder<GameSystem>::get()->mSequenceDirector->mGameSequenceProgress;if(seq&&seq->mStarPointerOnOffController)seq->mStarPointerOnOffController->update();MR::setStarPointerCameraMtxAtGameScene();}\n'
     b'        static unsigned images=0;const char* saut=std::getenv("PETARI_V1_SAUT");\n'
     b'        if(saut&&++images==unsigned(std::atoi(saut)))v1AllerAuNiveau();\n'
     b'        return;\n'
     b'    }\n'
     b'    if (!requested || started || std::strcmp(controller->mCurrSceneControlInfo.mScene,"Game")!=0\n'),
]
PATCHES["GameSequenceFunction"]["prefix"] = b"namespace NativeMarioFixture { void v1AllerAuNiveau(); }\n" + PATCHES["GameSequenceFunction"].get("prefix", b"")
PATCHES["GameSequenceFunction"]["edits"].append((
    b'    void requestGalaxyMove(const GalaxyMoveArgument& rArgument) {\n',
    b'    void requestGalaxyMove(const GalaxyMoveArgument& rArgument) {\n'
    b'        if (std::getenv("PETARI_V1")) { NativeMarioFixture::v1AllerAuNiveau(); return; }\n'))
PATCHES["NativeMarioFixture"]["edits"].append((
    b'void startWhenReady(GameSystemSceneController* controller) {\n',
    b'void v1AllerAuNiveau();\nvoid startWhenReady(GameSystemSceneController* controller) {\n'))
# Trace de visée, seulement avec PETARI_V1_TRACE=1.
PATCHES["StarPointerTarget"] = {
    "source": _LEG / "src/Game/Screen/StarPointerTarget.cpp",
    "object": "StarPointerTarget.cpp.o",
    "recipe": "compile-liveactor.json",
    "prefix": b"#include <cstdio>\n#include <cstdlib>\n",
    "edits": [(b'    f32 radius = calcRadius2d(mRadius3d, radiusMargin, -viewPos.z);\n',
               b'    f32 radius = calcRadius2d(mRadius3d, radiusMargin, -viewPos.z);\n'
               b'    if(std::getenv("PETARI_V1_TRACE")){static unsigned n=0;if(++n%1500<6){TVec2f s(0.0f,0.0f);bool ok=calcScreenPositionFromView(&s,viewPos);'
               b'std::fprintf(stderr,"[v1-vise] monde=%.0f,%.0f,%.0f vue=%.0f,%.0f,%.0f ecran=%d %.0f,%.0f pointeur=%.0f,%.0f rayon=%.1f\\n",worldPos.x,worldPos.y,worldPos.z,viewPos.x,viewPos.y,viewPos.z,ok,s.x,s.y,rPointerPos.x,rPointerPos.y,radius);}}\n')],
}
