# Prologue, page du château (PeachCastle2DZone) : tuyau du livre et sons de la sortie de Mario (11 novembre 2026).
# A charger après claude-v1/v1-koopa-ciel.patch.py (ancre : son entrée KoopaBackEffect de NameObjFactory) et après
# claude-audio/prologue-son_patch.py (ancre : sa liste cAllow d'AudG2Action).
# Ne modifie aucun fichier livré : n'ajoute que des edits à PATCHES["NameObjFactory"] et PATCHES["AudG2Action"].
#
# 1. EarthenPipePictureBook (l_id 90, local 2640,400,0, sans interrupteur ni démo) : [diag-nocreator] dans le port.
#    Le nom n'est pas dans le DOL : c'est ObjectData/ProductMapObjDataTable.arc qui le donne, classe « SimpleMapObj »
#    (ligne 99 de la table). Archive EarthenPipePictureBook.arc : .bdl et .kcl seulement. -> SimpleMapObj du port.
# 2. Sons de la démo LetterFromPeach, partie « マリオ出現 » : le tuyau « 土管 » (modèle EarthenPipe, enfant d'OpeningDemoObj)
#    joue l'action DemoFromEarthenPipe. ActionSound (AudioRes/Info/ActionSound.arc), ObjName EarthenPipe, déclencheur bck
#    DemoFromEarthenPipe : SE_SY_ITEM_APPEAR (image 4) et SE_DM_DOKAN_WARP (image 81). Le port ne lit les lignes ActionSound
#    que des noms de cAllow : on y ajoute EarthenPipe. Les autres lignes EarthenPipe (OjLvPipe*, DmDokanWarp, SyItemAppear)
#    ne partent que par appel explicite, que le port ne fait pas : rien ne change pour les tuyaux des niveaux.
_N = PATCHES["NameObjFactory"]
_N["edits"] += [
    (b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "KoopaBackEffect")) {\n',
     b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "EarthenPipePictureBook")) {\n'
     b'                static const Name2CreateFunc v1EarthenPipePictureBook = {"EarthenPipePictureBook", createNameObj< SimpleMapObj >, "EarthenPipePictureBook"};\n'
     b'                return &v1EarthenPipePictureBook;\n'
     b'            }\n'
     b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "KoopaBackEffect")) {\n'),
]
# 3. Couleur du tuyau de démo : orange dans le port, vert dans Dolphin (preuves/dolphin-r062.jpg). EarthenPipe.brk, registre
#    de couleur : image 0 = (88,155,20) vert, image 1 = (208,107,0) orange. OpeningDemoObj (DOL 0x80141060) appelle
#    setBrkFrameAndStop(tuyau, 0) sans startBrk ; setBrkFrameAndStop (0x80009BB0) ne démarre rien, comme au G1. C'est le
#    constructeur ModelObj du G2 (0x8023C540) qui démarre le brk : MR::initActor (0x8000C200 -> 0x8000C340) finit par
#    tryStartAllAnim(acteur, nom du modèle) (0x8000CDAC). Le ModelObj du port (G1) ne le fait pas : on démarre ici le brk
#    « EarthenPipe » du seul tuyau de démo (supposé : registre r25 = nom du modèle, suivi sur deux appels, pas plus).
_O = PATCHES["OpeningDemoObj"]
_O["edits"] = _O.get("edits", []) + [
    (b'    MR::setBrkFrameAndStop(mTuyau, 0.0f);\n',
     b'    MR::tryStartAllAnim(mTuyau, "EarthenPipe");  // tuyau.patch.py : G2 initActor 0x8000CDAC\n'
     b'    MR::setBrkFrameAndStop(mTuyau, 0.0f);\n'),
]
_A = PATCHES["AudG2Action"]
_A["edits"] += [
    (b'"MeetTicoBaby", "MeetKoopa", "RideSpinDriver"};',
     b'"MeetTicoBaby", "MeetKoopa", "RideSpinDriver", "EarthenPipe"};'),
]
# 4. Sons de Mario pendant son bck de démo (feuille Player, colonne bck) : ActionSound ObjName « Mario », déclencheur bck
#    DemoFromEarthenPipe : SE_PV_JUMP_L (image 200) et SE_PM_LAND (image 275). « Mario » n'est pas ajouté à cAllow (ses
#    autres lignes doubleraient les sons natifs de Mario) : seules les lignes dont le déclencheur est le bck de démo en cours
#    sont jouées, à l'image du bck comptée par le pas de la partie de démo (le bck part au premier pas de la partie, vitesse 1).
#    Approximation : joué en son système (startSystemSE), pas sur l'objet son de Mario (non lu dans le DOL).
_A["edits"] += [
    (b'bool AudG2ActionSound(const LiveActor* a, const char* trigger) {\n',
     b'void AudG2PlayerDemoBck(const char* bck, int frame) {\n'
     b'    static DiagVec<Row> rows; static bool lu = false;\n'
     b'    if (!lu) { lu = true; unsigned size; unsigned char* a = AudG2::readAll("/AudioRes/Info/ActionSound.arc", &size); AudG2::Table t;\n'
     b'        if (a && AudG2::findTable(a, "ActionSound.bcsv", &t))\n'
     b'            for (unsigned r = 0; r < t.rows; r++) if (DiagStr(AudG2::getS(t, r, "ObjName")) == "Mario")\n'
     b'                rows.push_back({AudG2::getS(t, r, "TriggerName"), AudG2::getS(t, r, "SoundLabel"), byteAt(t, r, "TriggerType"),\n'
     b'                                byteAt(t, r, "SoundType"), shortAt(t, r, "StartFrame"), shortAt(t, r, "EndFrame")});\n'
     b'        std::fprintf(stderr, "[v1-tuyau] lignes ActionSound Mario : %d\\n", (int)rows.size()); }\n'
     b'    if (!bck) return;\n'
     b'    for (const Row& r : rows) if (r.tt == 0 && r.trigger == bck && r.start == frame) {\n'
     b'        std::fprintf(stderr, "[v1-tuyau] Mario %s image %d : %s\\n", bck, frame, r.label.c_str());\n'
     b'        MR::startSystemSE(r.label.c_str(), -1, -1); }\n'
     b'}\n'
     b'bool AudG2ActionSound(const LiveActor* a, const char* trigger) {\n'),
]
_P = PATCHES["DemoPlayerKeeper"]
_P["prefix"] = _P.get("prefix", b"") + b"void AudG2PlayerDemoBck(const char*, int);\n"
_P["edits"] = _P.get("edits", []) + [
    (b'        if (MR::isDemoPartFirstStep(playerinfo->mPartName)) {\n            executePlayer(playerinfo);\n        }\n',
     b'        if (MR::isDemoPartFirstStep(playerinfo->mPartName)) {\n            executePlayer(playerinfo);\n        }\n'
     b'        if (playerinfo->mBckName != nullptr && MR::isDemoPartActive(playerinfo->mPartName))\n'
     b'            AudG2PlayerDemoBck(playerinfo->mBckName, MR::getDemoPartStep(playerinfo->mPartName));\n'),
]
