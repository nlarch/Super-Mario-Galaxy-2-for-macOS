# V1 étape 9, lot P3 (première pièce) : mode 2D du livre. Sous PETARI_V1 seulement. À charger après v1-prologue.patch.py.
# PlaneModeArea, placée dans les deux zones du livre, rejoint le gestionnaire « PlaneModeCube » que lit Mario::check2DMode
# (voir PlaneModeArea.src.cpp). Trois pièces, comme pour SceneChangeArea : l'unité, son créateur, sa qualification par la
# seule forme dans AreaObj. Pas de nouveau gestionnaire : « PlaneModeCube » existe déjà dans AreaObjContainer.
PATCHES["PlaneModeArea"] = {"source": BASE / "claude-v1/PlaneModeArea.src.cpp", "object": "", "add": True,
                            "recipe": "compile-lms.json", "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1PlaneModeArea(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "PlaneModeArea")) {\n'
    b'                static const Name2CreateFunc v1PlaneModeArea = {"PlaneModeArea", createV1PlaneModeArea, nullptr};\n'
    b'                return &v1PlaneModeArea;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
if b'"SceneChangeArea",' not in PATCHES["AreaObj"]["prefix"]:
    sys.exit("v1-mode2d : charger après v1-prologue.patch.py (liste v1ZoneG2SurForme)")
PATCHES["AreaObj"]["prefix"] = PATCHES["AreaObj"]["prefix"].replace(b'"SceneChangeArea",', b'"SceneChangeArea","PlaneModeArea",')
