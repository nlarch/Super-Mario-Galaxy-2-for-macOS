# Prologue, Mario « téléporté » quand le jeu le place (12 novembre 2026, débrief de Nicolas sur c208, partie
# claude-run/partie-v1-20261111-233453 : petite téléportation quand le bébé Luma entre dans la casquette ; sur le banc, quand la
# page tourne, Mario sort du banc en se téléportant ; devant le château, Mario à moitié dans le sol devant la porte pendant
# l'attente du livre, capture claude-run/captures/nicolas/teleport-luma-c208.webp).
# A charger après le dernier fichier qui fixe PATCHES["StoryBookDemo"]["source"] (claude-village/cadre/bandes.patch.py dans c208)
# et après claude-village/tuyau/tuyau.patch.py (unité DemoPlayerKeeper). Ne modifie aucun fichier livré ; edits actifs seulement
# sous PETARI_V1.
#
# DOL (G2) :
#  - MR::setPlayerPosOnGroundAndWait 0x8004FD80 : findNamePosOnGround, MarioAccess::setBaseMtx, MarioActor::resetCondition,
#    MarioAccess::setStateWait, puis MR::startBckPlayer("Wait", 0) (0x8004F5A0, chaîne « Wait » lue à 0x80669084).
#  - MR::setPlayerPosAndWait 0x8004FC50 : setPlayerPos, resetCondition, setStateWait, puis startBckPlayer("Wait", 0).
#  - DemoPlayerKeeper, exécution 0x80139800 : setPlayerPosOnGroundAndWait, puis BckName de la feuille, puis Visible.
#  - Livre, N4 0x801468A0 (zone de passage) : setPlayerPosAndWait(nom, 0), requestSupportTicoHide, puis GoThrough si l'argument 1
#    vaut 0.
# Port : setPlayerPosOnGroundAndWait et setPlayerPosAndWait s'arrêtent à setStateWait, sans animation « Wait » ; le livre
# (StoryBookDemo, exeMove) n'appelle que setPlayerPos, sans remise à zéro de l'état. Mario arrive donc au point avec l'animation
# et l'état qu'il avait (marche, saut, pose de démo) : il glisse ou se redresse au nouvel endroit, ce qui se voit comme un saut.
# Correctif :
#  - démos (DemoPlayerKeeper::executePlayer) : « Wait » lancé juste après setPlayerPosOnGroundAndWait, avant le BckName de la
#    feuille, comme dans le G2 ;
#  - zone de passage du livre : setPlayerPosAndWait puis « Wait », avant GoThrough, comme dans le G2.
# Non porté : requestSupportTicoHide (Luma de soutien du G2, absent du port).
assert "DemoPlayerKeeper" in PATCHES and "StoryBookDemo" in PATCHES, "v1-placement-attente : unites absentes"
PATCHES["DemoPlayerKeeper"]["edits"].append((
    b'        MR::setPlayerPosOnGroundAndWait(pPlayerInfo->mPosName);\n',
    b'        MR::setPlayerPosOnGroundAndWait(pPlayerInfo->mPosName);\n'
    b'        if (std::getenv("PETARI_V1")) MR::startBckPlayer("Wait", nullptr);  // fin de 0x8004FD80\n'))
PATCHES["StoryBookDemo"]["edits"] = PATCHES["StoryBookDemo"].get("edits", []) + [
    (b'    MR::setPlayerPos(name);\n',
     b'    if (std::getenv("PETARI_V1")) {\n'
     b'        MR::setPlayerPosAndWait(name);  // 0x801468A0 -> 0x8004FC50\n'
     b'        MR::startBckPlayer("Wait", nullptr);  // fin de 0x8004FC50\n'
     b'    } else {\n'
     b'        MR::setPlayerPos(name);\n'
     b'    }\n'),
]
