# Chantier 5 (SuperSpinDriver) et trace de SwitchArea. À exécuter depuis patches.py, juste avant def main(), après le bloc du banc :
#   exec(open(str(BASE/"claude-lanceurs/lanceurs.patch.py"), encoding="utf-8").read())
# Utilise PATCHES, DIAG, COMP, BASE, RUN de patches.py. S'applique après reprise.patch.py (qui crée PATCHES["NativeSuperSpinDriverState"]).
_LANCEURS = BASE / "claude-lanceurs"

# --- SuperSpinDriver ---
# 1. Plus de forçage de l'id 86. En mission 1, son interrupteur 1060 n'a aucun écrivain chargé (ManekuriAZone est absente de la
#    couche LayerA/LayerD) : il reste caché, conforme à initAppearState 0x8031E950.
_avant = len(PATCHES["SuperSpinDriver"]["edits"])
PATCHES["SuperSpinDriver"]["edits"] = [e for e in PATCHES["SuperSpinDriver"]["edits"] if b"diagId==86" not in e[1]]
if len(PATCHES["SuperSpinDriver"]["edits"]) != _avant - 1:
    sys.exit("lanceurs : forçage de l'id 86 introuvable")
PATCHES["SuperSpinDriver"]["edits"] += [
    # 2. 0x8031E0F0 : AwakeControlFunc::addAwakeControl, équivalent G1 ; la garde « Awake = -1 » tombe.
    (b'        s32 awake=0;nativeSpinRequire(rIter.getValue<s32>("SW_AWAKE",&awake)&&awake==-1,"unqualified positive Awake");\n',
     b'        MR::useStageSwitchSleep(this,rIter);\n'),
    # 3. Le contexte n'est plus limité à la scène 1 d'IslandFleetGalaxy (0x803209E0 lit seulement le pointeur du tracé).
    (b'        nativeSpinRequire(MR::getCurrentStageName()&&MR::getCurrentScenarioNo()==1,"stale storage source context");return;\n',
     b'        return;\n'),
    # 4. 0x8031EB50 : pas d'apparition tant que l'interrupteur B est actif. Trace de l'apparition.
    (b'void SuperSpinDriver::appear() {\n    if (!MR::isDead(this)) {\n',
     b'void SuperSpinDriver::appear() {\n'
     b'    if (MR::isValidSwitchB(this) && MR::isOnSwitchB(this)) {\n        return;\n    }\n\n'
     b'    if(' + DIAG + b'&&MR::isDead(this))std::fprintf(stderr,"[diag-lanceur] apparition pos=%.0f,%.0f,%.0f\\n",mPosition.x,mPosition.y,mPosition.z);\n'
     b'    if (!MR::isDead(this)) {\n'),
    # 5. 0x8031F970 : G2 parle aussi dans NonActive.
    (b'        MR::startBck(this, "NonActive");\n        MR::validateClipping(this);\n    }\n\n    addSwingSignRotateY();\n',
     b'        MR::startBck(this, "NonActive");\n        MR::validateClipping(this);\n    }\n\n'
     b'    if(mNativeG2&&mNativeG2->talk)MR::tryTalkNearPlayer(mNativeG2->talk);\n    addSwingSignRotateY();\n'),
    # Observation : état initial de chaque lanceur, pour le comparer aux interrupteurs du placement.
    (b'        initAppearState(rIter);\n        OSReport("[native-stage-spin-driver-init]',
     b'        initAppearState(rIter);\n'
     b'        if(' + DIAG + b'){s32 id=-1,sw=-1;rIter.getValue<s32>("l_id",&id);rIter.getValue<s32>("SW_APPEAR",&sw);std::fprintf(stderr,"[diag-lanceur] init id=%d SW_APPEAR=%d mort=%d\\n",id,sw,int(MR::isDead(this)));}\n'
     b'        OSReport("[native-stage-spin-driver-init]'),
    # Essai sans manette : PETARI_DIAG_LANCEUR simule le secouement ; le reste de la chaîne est le vrai code.
    (b'void SuperSpinDriver_FORCE_MATCH_SDATA2() {\n',
     b'static bool diagSwing(){static const bool on=std::getenv("PETARI_DIAG_LANCEUR")!=nullptr;return on||MR::isPadSwing(WPAD_CHAN0);}\n'
     b'void SuperSpinDriver_FORCE_MATCH_SDATA2() {\n'),
    (b'    bool isSwingOrPointed = MR::isPadSwing(WPAD_CHAN0) || MR::isPlayerPointedBy2POnTriggerButton();\n',
     b'    bool isSwingOrPointed = diagSwing() || MR::isPlayerPointedBy2POnTriggerButton();\n'),
    (b'        return MR::isPadSwing(WPAD_CHAN0);\n    }\n\n    return MR::isPadSwing(WPAD_CHAN0) || MR::isPlayerPointedBy2POnTriggerButton();\n',
     b'        return diagSwing();\n    }\n\n    return MR::isPadSwing(WPAD_CHAN0) || MR::isPlayerPointedBy2POnTriggerButton();\n'),
]
# 6. Plus de crédits ni de profil de ligne : tout vient de l'itérateur, comme dans le jeu. Les contrôles de ressources restent.
PATCHES["NativeSuperSpinDriverState"]["edits"] += [
    (b' NativeOriginalStageComposition::requirePlacement();\n'
     b' NativeOriginalStageComposition::SpinBindingFields fields;\n'
     b' NativeOriginalStageComposition::ScenarioSpinDriverProfile scenarioProfile;\n'
     b' if(NativeOriginalStageComposition::scenarioSpinDriverTupleIndex(row,scenarioProfile)>=0){\n'
     b'  NativeOriginalStageComposition::requireScenarioSpinDriverPlacement(row);\n'
     b'  nativeSpinRequire(NativeOriginalStageComposition::inspectScenarioSpin(row,fields)==NativeOriginalStageComposition::SpinBindingStatus::Qualified,"unqualified source Scenario row");\n'
     b' }else nativeSpinRequire(NativeOriginalStageComposition::inspectCommonSpin(row,fields)==NativeOriginalStageComposition::SpinBindingStatus::Qualified,"unqualified source row");\n'
     b' nativeSpinRequire(actor.mColor==0&&MR::getPlacedZoneId(row)==0,"source yellow/root placement owner");\n',
     b''),
    (b' const char* stage=MR::getCurrentStageName();nativeSpinRequire(stage&&!std::strcmp(stage,"IslandFleetGalaxy")&&MR::getCurrentScenarioNo()==1,"unsupported stage/scenario");\n',
     b' const char* stage=MR::getCurrentStageName();nativeSpinRequire(stage,"no current stage");\n'),
]

# --- SwitchArea ---
# Le port du banc est déjà intégré par patches.py (PATCHES["SwitchArea"], PortagesMac, en-têtes par extra_include) : ce patch
# n'y ajoute que la trace. Il doit donc s'exécuter après ce bloc.
PATCHES["SwitchArea"]["edits"].append((
    b"void SwitchArea::onSwitchA() {\n    AreaObj::onSwitchA();\n",
    b"void SwitchArea::onSwitchA() {\n"
    b'    if (' + DIAG + b' && !isOnSwitchA()) std::fprintf(stderr, "[diag-switcharea] A allume args=%d,%d,%d,%d,%d mario=%.0f,%.0f,%.0f\\n", int(mObjArg0), int(mObjArg1), int(mObjArg2), int(mObjArg4), int(mObjArg5), MR::getPlayerPos()->x, MR::getPlayerPos()->y, MR::getPlayerPos()->z);\n'
    b"    AreaObj::onSwitchA();\n"))

# --- Essai sans manette ---
# PETARI_DIAG_LANCEUR=1 appuie sur A 6 images sur 150 (joueur 1 ; Mario doit être au sol pour parler), pour les dialogues des Tico.
PATCHES["WPadButton"]["edits"].append((
    b"    mRepeat = mTrigger;\n",
    b"    if(mPad->mChannel==0&&std::getenv(\"PETARI_DIAG_LANCEUR\")){static unsigned frame=0;++frame;if(frame%150<6)mHold|=WPAD_BUTTON_A;else mHold&=~WPAD_BUTTON_A;if(frame%150==0)mTrigger|=WPAD_BUTTON_A;if(frame%150==6)mRelease|=WPAD_BUTTON_A;}\n"
    b"    mRepeat = mTrigger;\n"))
