# V1 étape 8 : retour au premier niveau. Sous PETARI_V1 seulement. À exécuter depuis patches.py après scenario2.patch.py.
# Au deuxième passage par IslandFleetGalaxy, la composition native gardait l'initialiseur du premier passage, état Refused (4) au lieu
# d'Invalidated : begin() refusait le nouvel initialiseur (« refused at begin status=4 expected=1 »). Sous PETARI_V1, une composition
# d'une génération plus ancienne que la scène qui commence est celle d'une scène déjà quittée (l'initialiseur peut réutiliser la même
# adresse) : elle est tracée puis remplacée.
_sdi = RUN / "src/SceneDataInitializer.sjis.cpp"
_d = _sdi.read_bytes()
_a = b'    if(context.initializer&&context.state!=Status::Invalidated){Failure f;f.reason=Reason::OwnerMismatch;refuse(f);return Status::Refused;}\n'
if b'composition perimee' not in _d:
    if _d.count(_a) != 1: sys.exit("ancre begin de la composition introuvable")
    _sdi.write_bytes(_d.replace(_a,
        b'    if(context.initializer&&context.state!=Status::Invalidated&&std::getenv("PETARI_V1")&&generation>context.generation){\n'
        b'        std::fprintf(stderr,"[v1] composition perimee remplacee : etat %u, initialiseur %p, nouveau %p\\n",unsigned(context.state),(void*)context.initializer,(void*)&owner);\n'
        b'        context.state=Status::Invalidated;}\n' + _a))
# La sortie V1 du niveau ne partait qu'une fois : elle était gardée par l'adresse de la scène (« left!=this »), et la scène du deuxième
# passage réutilise l'adresse de la première. La garde se fait maintenant sur la génération de la scène.
PATCHES["NativeMarioFixture"]["edits"].append((
    b'if(diagExitPending){static NativeMarioGameScene* left=nullptr;if(left!=this){left=this;',
    b'if(diagExitPending){static unsigned long long left=0;if(left!=mGeneration){left=mGeneration;'))
# Scénario du vaisseau après une étoile, d'après fn_804D6670 et fn_804D6D10 du DOL : scénario 1 si le résultat de niveau signale une
# étoile nouvelle (drapeau +0x43, lu ici comme « pas encore acquise avant ce passage ») et que c'est l'étoile 1 d'IslandFleetGalaxy ;
# sinon scénario 2 (0x804D63F0 change -1 en 2). Le retour se faisait toujours en scénario 1.
PATCHES["NativeMarioFixture"]["edits"].append((
    b'    if(GameDataHolder* holder=system->mSequenceDirector->getGameDataHolder()){holder->setPowerStar(stageName,1,true);',
    b'    bool v1Nouvelle=true;\n'
    b'    if(GameDataHolder* holder=system->mSequenceDirector->getGameDataHolder()){v1Nouvelle=!holder->hasPowerStar(stageName,1);holder->setPowerStar(stageName,1,true);'))
PATCHES["NativeMarioFixture"]["edits"].append((
    b'    controller->mNextSceneControlInfo.mScenarioNo=1;controller->mNextSceneControlInfo.mSelectedScenarioNo=1;\n'
    b'    controller->requestChangeScene();\n'
    b'    std::fprintf(stderr,"[v1] depart vers le vaisseau, scenario 1\\n");',
    b'    const int v1Scenario=(v1Nouvelle&&!std::strcmp(stageName,"IslandFleetGalaxy"))?1:2;\n'
    b'    controller->mNextSceneControlInfo.mScenarioNo=v1Scenario;controller->mNextSceneControlInfo.mSelectedScenarioNo=v1Scenario;\n'
    b'    controller->requestChangeScene();\n'
    b'    std::fprintf(stderr,"[v1] depart vers le vaisseau, scenario %d (etoile %s)\\n",v1Scenario,v1Nouvelle?"nouvelle":"deja acquise");'))
