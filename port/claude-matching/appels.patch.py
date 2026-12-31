#!/usr/bin/python3
"""Appels du code lancé sur Mac corrigés d'après le DOL.

Même forme que native/tools/diag/patches.py : chaque source d'origine est copiée, jamais
modifiée sur place. Rien n'est écrit dans claude-run/ sans le demander par --dest.

Usage : appels.patch.py [--dest DOSSIER] [--verifier]
  --dest      dossier de sortie (défaut : claude-matching/appels-sortie/)
  --verifier  contrôle empreintes et motifs, sans rien écrire

Preuves : mission/preuve_appels.py et mission/preuve-appels.json.
"""
import argparse
import hashlib
import pathlib
import sys

BASE = pathlib.Path.home() / "Library/Application Support/galaxy2-lab"
LEGACY = ("orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/"
          "offline/build-v2/legacy-sjis/src/")
SORTIE = BASE / "claude-matching/appels-sortie"

PATCHES = {
    "ScenarioStarter": {
        "source": LEGACY + "Game/Demo/ScenarioStarter.cpp",
        "object": "ScenarioStarter.cpp.o",
        "edits": [
            # turnBindHead 0x801438A0 : appel de 0x8003D8A0, flottant lu en r2-0x5458 = 1.0.
            (b"MR::turnQuatYDirRad(&_A8, _A8, _90, PI);",
             b"MR::turnQuatYDirRate(&_A8, _A8, _90, 1.0f);"),
        ],
    },
    "ActorMovementUtil": {
        "source": LEGACY + "Game/Util/ActorMovementUtil.cpp",
        "object": "ActorMovementUtil.cpp.o",
        "edits": [
            # addVelocityAwayFromTarget 0x80011100 : appel de la version Horizon, 0x80010970.
            (b"calcVelocityMoveToDirection(&accel, pActor, fromTarget, a3);",
             b"calcVelocityMoveToDirectionHorizon(&accel, pActor, fromTarget, a3);"),
        ],
    },
    "Tico": {
        "source": "claude-run/src/Tico.sjis.cpp",
        "object": "Tico.cpp.o",
        "edits": [
            # exeAppear 0x80366A40 : isActionEnd 0x80008CD0, pas isBckStopped.
            (b'void Tico::exeAppear() {\n    if (MR::isFirstStep(this)) {\n        MR::startAction(this, "Appear");\n'
             b'    }\n\n    if (MR::isBckStopped(this)) {',
             b'void Tico::exeAppear() {\n    if (MR::isFirstStep(this)) {\n        MR::startAction(this, "Appear");\n'
             b'    }\n\n    if (MR::isActionEnd(this)) {'),
        ],
    },
    "SmallStone": {
        "source": LEGACY + "Game/MapObj/SmallStone.cpp",
        "object": "SmallStone.cpp.o",
        "edits": [
            # receiveMsgPlayerAttack 0x80301120 : un Tico d'assistance casse aussi la pierre.
            (b"bool SmallStone::receiveMsgPlayerAttack(",
             b"namespace MR { bool isMsgPlayerSpinAttackOrSupportTico(u32); }\n"
             b"bool SmallStone::receiveMsgPlayerAttack("),
            (b"if (!MR::isMsgPlayerSpinAttack(msg)) {", b"if (!MR::isMsgPlayerSpinAttackOrSupportTico(msg)) {"),
        ],
        "requires": ["AppelsMac"],
    },
    "GlobalGravityObj": {
        "source": LEGACY + "Game/Gravity/GlobalGravityObj.cpp",
        "object": "GlobalGravityObj.cpp.o",
        "edits": [
            # init 0x80224D00. Même comportement : ces fonctions sautent vers useStageSwitchRead.
            (b"void GlobalGravityObj::init(const JMapInfoIter& rIter) {",
             b"namespace MR {\n    bool initUseStageSwitchReadA(LiveActor*, const JMapInfoIter&);\n"
             b"    bool initUseStageSwitchReadB(LiveActor*, const JMapInfoIter&);\n}\n"
             b"void GlobalGravityObj::init(const JMapInfoIter& rIter) {"),
            (b"MR::useStageSwitchReadA(this, rIter);", b"MR::initUseStageSwitchReadA(this, rIter);"),
            (b"MR::useStageSwitchReadB(this, rIter);", b"MR::initUseStageSwitchReadB(this, rIter);"),
        ],
        "requires": ["AppelsMac"],
    },
}

# Fonctions G2 absentes du Mac. Chacune est comparée aux octets du DOL par preuve_appels.py.
NOUVEAU = {
    "AppelsMac": b"""// Fonctions G2 absentes du code G1 lance sur Mac.
#include "Game/LiveActor/LiveActor.hpp"
#include "Game/Util/ActorSwitchUtil.hpp"

namespace MR {
    // 0x80016B10
    bool isMsgPlayerSpinAttackOrSupportTico(u32 msg) {
#ifdef PETARI_NATIVE
        return msg == 1;  // Enumeration G1 : 0x13 y vaut ACTMES_STAR_PIECE_GIFT_4, pas le Tico d'assistance
#else
        return msg == 1 || msg == 0x13;
#endif
    }

    // 0x8001A540
    bool initUseStageSwitchReadA(LiveActor* pActor, const JMapInfoIter& rIter) {
        return useStageSwitchReadA(pActor, rIter);
    }

    // 0x8001A550
    bool initUseStageSwitchReadB(LiveActor* pActor, const JMapInfoIter& rIter) {
        return useStageSwitchReadB(pActor, rIter);
    }
}
""",
}

# Empreintes des sources lues pour écrire ce patch.
EMPREINTES = {
    "ScenarioStarter": "8cad2f3ebb9b6b3d3e07b1ee75c52ee2882f7ffc9690ba0a922c42ccc35196f7",
    "ActorMovementUtil": "71ce56aa0317ad9872fc9cc7e67dd101cac50ae836e8f9c66fa336512f5c29a8",
    "Tico": "ec51676b8d437ad2e61027142195f89807f0cfc43a54425018e366f6cbd588a1",
    "SmallStone": "46056b3caa0bd469c7f0306eae2440206e016bdadf2ead223709ef6083de0063",
    "GlobalGravityObj": "a7677e70606ebbe902ad535badb70d55bb510976edca32c71549f3de9810305f",
}


def patched(name):
    entry = PATCHES[name]
    raw = (BASE / entry["source"]).read_bytes()
    empreinte = hashlib.sha256(raw).hexdigest()
    if empreinte != EMPREINTES[name]:
        sys.exit(f"{name} : source changée ({empreinte}), le patch doit être relu")
    for old, new in entry["edits"]:
        if raw.count(old) != 1:
            sys.exit(f"{name} : motif trouvé {raw.count(old)} fois : {old[:50]!r}")
        raw = raw.replace(old, new)
    return raw


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dest", default=str(SORTIE))
    parser.add_argument("--verifier", action="store_true")
    args = parser.parse_args()
    results = {name: patched(name) for name in PATCHES}
    if args.verifier:
        print(f"{len(results)} sources conformes")
        return
    dest = pathlib.Path(args.dest)
    dest.mkdir(parents=True, exist_ok=True)
    for name, raw in results.items():
        (dest / f"{name}.sjis.cpp").write_bytes(raw)
    for name, raw in NOUVEAU.items():
        (dest / f"{name}.sjis.cpp").write_bytes(raw)
    print(f"{len(results)} sources et {len(NOUVEAU)} unité nouvelle écrites dans {dest}")


if __name__ == "__main__":
    main()
