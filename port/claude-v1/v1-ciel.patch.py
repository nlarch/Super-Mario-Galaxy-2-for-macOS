# V1 : ciel du vaisseau. Sous PETARI_V1 seulement. À charger après v1-blocs2d.patch.py.
# WorldMapSyncSky -> WorldMapSky (DOL G2), ici un Sky au modèle WorldMap01Sky (voir WorldMapSky.src.cpp).
# Deux pièces : l'unité et son créateur ; l'archive préchargée est WorldMap01Sky.
PATCHES["WorldMapSky"] = {"source": BASE / "claude-v1/WorldMapSky.src.cpp", "object": "", "add": True,
                          "recipe": "compile-lms.json", "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1WorldMapSky(const char*);\n"
_ANCC = b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'
PATCHES["NameObjFactory"]["edits"].append((_ANCC,
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "WorldMapSyncSky")) {\n'
    b'                static const Name2CreateFunc v1WorldMapSyncSky = {"WorldMapSyncSky", createV1WorldMapSky, "WorldMap01Sky"};\n'
    b'                return &v1WorldMapSyncSky;\n'
    b'            }\n' + _ANCC))
