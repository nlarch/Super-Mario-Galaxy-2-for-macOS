# Vaisseau, sol noir (8 novembre) : MarioFaceShipPlanetCore passe de PlanetMap (v1-etape6) à un objet de décor (MapObj, comme
# l'InitActor.bcsv de son archive). Preuve : sans cet objet (PETARI_DIAG_SKIP), la place ChangeRoom s'affiche comme dans Dolphin.
# À charger après v1-etape6.patch.py.
PATCHES["V1PlanetCore"] = {"source": RUN / "vaisseau/MarioFaceShipPlanetCore.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1PlanetCore(const char*);\n"
_av = b'createNameObj< PlanetMap >, "MarioFaceShipPlanetCore"'
_n = 0
for _k, (_o, _v) in enumerate(PATCHES["NameObjFactory"]["edits"]):
    if _av in _v:
        PATCHES["NameObjFactory"]["edits"][_k] = (_o, _v.replace(_av, b'createV1PlanetCore, "MarioFaceShipPlanetCore"')); _n += 1
if _n != 1:
    sys.exit("noyau : créateur PlanetMap du noyau introuvable (%d)" % _n)
