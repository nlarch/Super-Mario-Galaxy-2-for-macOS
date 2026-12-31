# V1 étape 8, lot B : passages du vaisseau. Sous PETARI_V1 seulement. À exécuter depuis patches.py après scenario2.patch.py.
# ChangeRoom porte le plancher sous le départ de Mario au scénario 2 (ChangeRoom.kcl, y=2120, relevé par cap-v1) : porté d'après le
# comportement de G2 (créateur 0x8033EDB0, ChangeRoom.src.cpp). ChimneyEntryObj, ItemRoomDoor, WorldWarpPointEntrance/Exit : à suivre.
PATCHES["ChangeRoom"] = {"source": BASE / "claude-v1/etape8/ChangeRoom.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1ChangeRoom(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "ChangeRoom")) {\n'
    b'                static const Name2CreateFunc v1ChangeRoom = {"ChangeRoom", createV1ChangeRoom, "ChangeRoom"};\n'
    b'                return &v1ChangeRoom;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
# ItemRoomDoor (créateur G2 0x80340D90) : porte fermée avec collision, ouverture à l'approche (ItemRoomDoor.src.cpp).
# WorldWarpPointEntrance / Exit (créateur G2 0x8033F1B0) : morts dans l'état de la V1, sans passage de monde (WorldWarpPoint.src.cpp).
# ChimneyEntryObj (0x80340DD0) : entrée vers l'intérieur du vaisseau, hors boucle V1, reste journalisé [diag-nocreator].
PATCHES["ItemRoomDoor"] = {"source": BASE / "claude-v1/etape8/arrete/ItemRoomDoor.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["WorldWarpPoint"] = {"source": BASE / "claude-v1/etape8/arrete/WorldWarpPoint.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1ItemRoomDoor(const char*);\nNameObj* createV1WorldWarpPoint(const char*);\n"
_bloc = b''
for _n, _f in ((b"ItemRoomDoor", b"createV1ItemRoomDoor"), (b"WorldWarpPointEntrance", b"createV1WorldWarpPoint"),
               (b"WorldWarpPointExit", b"createV1WorldWarpPoint")):
    _bloc += (b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "' + _n + b'")) {\n'
              b'                static const Name2CreateFunc v1' + _n + b' = {"' + _n + b'", ' + _f + b', "' + _n + b'"};\n'
              b'                return &v1' + _n + b';\n'
              b'            }\n')
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    _bloc + b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
