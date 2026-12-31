# Ajoute RestartObj (x3) et Patakuri (x6) au mode diagnostic. À exécuter depuis patches.py, juste avant `def main():` :
#   exec(open(str(BASE/"claude-fidelite/objets.patch.py"), encoding="utf-8").read())
# Utilise les noms déjà définis par patches.py : BASE, PATCHES, DIAG. Les sources vivent dans claude-fidelite/objets/.
# Prérequis : le patch de CrystalCageOpa (ancre « StarPieceCluster » dans NameObjFactory) est déjà appliqué ou absent.
_OBJETS = BASE / "claude-fidelite/objets"
for _name in ("RestartObj", "Patakuri"):
    PATCHES[_name] = {
        "source": _OBJETS / f"{_name}.src.cpp",
        "object": "",
        "add": True,
        "edits": [],
    }
PATCHES["NameObjFactory"]["prefix"] = (
    b"class NameObj;\nNameObj* createDiagRestartObj(const char*);\nNameObj* createDiagPatakuri(const char*);\n"
    + PATCHES["NameObjFactory"]["prefix"])
PATCHES["NameObjFactory"]["edits"].append((
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "StarPieceCluster")) {\n',
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "RestartObj")) {\n'
    b'                static const Name2CreateFunc sourceRestart = {"RestartObj", createDiagRestartObj, "RestartObj"};\n'
    b'                return &sourceRestart;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "Patakuri")) {\n'
    b'                static const Name2CreateFunc sourcePatakuri = {"Patakuri", createDiagPatakuri, "Kuribo"};\n'
    b'                return &sourcePatakuri;\n'
    b'            }\n'
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "StarPieceCluster")) {\n'))

# Le Kuribo intérieur du Patakuri naît sans ligne de placement (itérateur invalide) : le profil G2 de la composition
# (bindKuribo) lit la zone de la ligne et plante. On ne le lie que pour une vraie ligne ; sinon, init G1 de Kuribo.
PATCHES["Kuribo"] = {
    "source": COMP / "native-generated-multi-host-v1/src/Kuribo.sjis.cpp",
    "object": "Kuribo.o",
    "recipe": "compile-kuribo.json",
    "edits": [
        (b"    if(NativeOriginalStageComposition::requested())NativeCompositionGenerated::bindKuribo(*this,rIter);\n",
         b"    if(NativeOriginalStageComposition::requested()&&MR::isValidInfo(rIter))NativeCompositionGenerated::bindKuribo(*this,rIter);\n"),
    ],
}
