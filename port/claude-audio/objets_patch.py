# Objets manquants du niveau : un .src.cpp par objet, enregistres dans le NameObjFactory (voir claude-audio/objets/RAPPORT.md).
OBJETS = ["CoinAppearSpot", "TicoCoin", "WireCoverCage", "CylinderRotateLift", "Dreamer", "SuperDreamer",
          "GhostAttackGhost", "ExterminationSwitch", "LuigiIntrusively", "PetitPorter"]
_EXTRA = ["PetitPorterWarpPoint"]   # classe dans PetitPorter.src.cpp
for _n in OBJETS:
    PATCHES[_n] = {"source": RUN / f"{_n}.src.cpp", "object": "", "add": True, "edits": []}
PATCHES["NameObjFactory"]["prefix"] += b"".join(b"NameObj* createDiag%s(const char*);\n" % n.encode() for n in OBJETS + _EXTRA)
_ARC = {"SuperDreamer": b'"HelperWitch"', "LuigiIntrusively": b'"LuigiNPC"', "CoinAppearSpot": b"nullptr",
        "ExterminationSwitch": b"nullptr", "PetitPorterWarpPoint": b"nullptr"}
_body = b"".join(
    b'            if (' + DIAG + b' && MR::isEqualString(pName, "%s")) {\n'
    b'                static const Name2CreateFunc sourceObj = {"%s", createDiag%s, %s};\n'
    b'                return &sourceObj;\n            }\n'
    % (n.encode(), n.encode(), n.encode(), _ARC.get(n, b'"' + n.encode() + b'"')) for n in OBJETS + _EXTRA)
_a = b'            if (NativeOriginalStageComposition::requested() && MR::isEqualString(pName, "KickStone")) {\n'
PATCHES["NameObjFactory"]["edits"].append((_a, _body + _a))
