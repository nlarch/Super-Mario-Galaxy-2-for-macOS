# V1 étape 9, lot P3 : caméra hors composition (prologue). Sous PETARI_V1 seulement, et seulement quand la composition
# native du niveau ne tourne pas : dans le niveau 1, la composition garde ses propres zones de caméra, contrôlées une à une.
# À charger après v1-mode2d.patch.py. Trois pièces : l'unité V1CameraArea.src.cpp, son créateur, sa qualification par
# la seule forme dans AreaObj. Le gestionnaire « CubeCamera » existe déjà dans AreaObjContainer.
PATCHES["V1CameraArea"] = {"source": BASE / "claude-v1/V1CameraArea.src.cpp", "object": "", "add": True,
                           "recipe": "compile-lms.json", "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"NameObj* createV1CameraArea(const char*);\n"
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n',
    b'            if (std::getenv("PETARI_V1") && !NativeOriginalStageComposition::requested() && MR::isEqualString(pName, "CameraArea")) {\n'
    b'                static const Name2CreateFunc v1CameraArea = {"CameraArea", createV1CameraArea, nullptr};\n'
    b'                return &v1CameraArea;\n'
    b'            }\n'
    b'            if (std::getenv("PETARI_V1") && MR::isEqualString(pName, "BeyondTitleSky")) {\n'))
# Qualification : CameraArea passe par la forme seule hors composition ; dans la composition, sa branche d'origine reste.
_DEB = b'static bool v1ZoneG2SurForme(const char* n){if(!std::getenv("PETARI_V1"))return false;'
if _DEB not in PATCHES["AreaObj"]["prefix"]:
    sys.exit("v1-camera : v1ZoneG2SurForme introuvable (prologue-livre.patch.py)")
PATCHES["AreaObj"]["prefix"] = PATCHES["AreaObj"]["prefix"].replace(_DEB,
    b'#include <cstring>\nnamespace NativeOriginalStageComposition { bool requested(); }\n' + _DEB +
    b'if(n&&!std::strcmp(n,"CameraArea"))return !NativeOriginalStageComposition::requested();')
