# V1 : ciel de la carte du monde 1 (12 novembre 2026, écart G3 de compare-dolphin sur c208 : « grandes lignes blanches en grille
# traversent le ciel de la carte », docs/ecarts-dolphin.md, c04-fond-carte.jpg). À charger après carte-route.patch.py.
# Données : la zone GrandGalaxyMapZone (StageData/GrandGalaxyMapZone/GrandGalaxyMapZoneMap.arc, ObjInfo) place VR_GrandGalaxy ;
# WorldMap01GalaxyUseResource.arc (scenario_1) charge /ObjectData/VR_GrandGalaxy.arc. Le port n'avait pas de créateur pour ce nom
# (journal : « [diag-nocreator] VR_GrandGalaxy ») ; WorldMapV1 le posait à la place comme simple ModelObj, fixe à l'origine.
# La caméra de la carte est à environ 45 000 de l'origine : on voyait la sphère du ciel de biais, et ses textures de traînées
# d'étoiles (StarMove01_32) formaient la grille. Un ciel (classe Sky, comme les autres VR_ et *Sky du port) se recentre sur la
# caméra à chaque image (Sky::calcAnim) et lance ses animations (btk).
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "WorldMapSyncSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "VR_GrandGalaxy")) {  // carte du monde 1 : zone GrandGalaxyMapZone\n'
    b'                static const Name2CreateFunc v1GrandGalaxySky = {"VR_GrandGalaxy", createNameObj< Sky >, "VR_GrandGalaxy"};\n'
    b'                return &v1GrandGalaxySky;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "WorldMapSyncSky")) {\n'))
PATCHES["WorldMapV1"]["edits"].append((
    b'    MR::createModelObjMapObj("VR_GrandGalaxy", "VR_GrandGalaxy", nullptr)->makeActorAppeared();\n',
    b'    // Ciel : VR_GrandGalaxy est place par la zone GrandGalaxyMapZone et cree comme Sky (carte-ciel.patch.py).\n'))
