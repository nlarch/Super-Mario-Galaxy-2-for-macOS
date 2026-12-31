#!/usr/bin/python3
"""Portages guidés par le banc : PowerStar, SwitchArea, GameStageClearSequence.

Copie les sources réécrites d'après le DOL et leurs en-têtes. Rien n'est écrit dans claude-run/
sans le demander par --dest. Le code Wii vit dans la branche sans PETARI_NATIVE ; le Mac garde
son initialisation G1. Sources privées : ni dépôt public, ni diffusion.

Usage : portages.patch.py [--dest DOSSIER] [--verifier]
Preuves : mission/portage-*.json, mission/verif-portages-mac.json, portages-avant-apres.md.
"""
import argparse
import hashlib
import pathlib
import shutil
import sys

BASE = pathlib.Path.home() / "Library/Application Support/galaxy2-lab"
ICI = BASE / "claude-matching/portages"
LEGACY = BASE / ("orchestrator/direct-team-20261015/work/macio-mario-source-move-v1/native/block-experiment/"
                 "offline/build-v2/legacy-sjis/include")
SOURCES = {
    "PowerStar.sjis.cpp": (BASE / "claude-run/src/PowerStar.sjis.cpp", "c70d608bf9a8aa90bfba5bc4916cee0094ebede9052df809e0bb2994af2fb4f1"),
    "SwitchArea.sjis.cpp": (BASE / "claude-run/src/SwitchArea.sjis.cpp", "fc37c997b8fd2709a2ee2f3341055d4022872cef2ed13690dec9c64e9ca08278"),
    "GameStageClearSequence.sjis.cpp": (BASE / "claude-run/src/GameStageClearSequence.sjis.cpp", "25a56daf4b0b7258bb83be8bb9789d595e284ecaa6738523aaa06571d5f6a3ea"),
}
ENTETES = {
    "Game/MapObj/PowerStar.hpp": "a233d49d90f96ef34a3c0ed9ad2e4384a43b0bf338b56f514e75311ae4556aab",
    "Game/AreaObj/SwitchArea.hpp": "e2984eef8ca036917b3667d33b86ca8184a9499a765973470418aae982156a99",
    "Game/Screen/GameStageClearSequence.hpp": "ee5abca6b6d2541d8df7094c312527f5c3e913a1328fb5b140c41af9ee211e37",
}
# Fermeture transitive des #include (mission/fermeture.py) : PowerStar et SwitchArea changent de taille.
RECOMPILER = ["BigBubbleCameraArea", "BreakableCage", "DinoPackunBaby", "DummyDisplayModel", "EventDirector", "GameStageClearSequence", "GrandStarReturnDemoStarter", "NameObjFactory", "NativeMarioFixture", "ObjUtil", "PlanetMapCreator", "PowerStar", "PowerStarEventKeeper", "PowerStarHolder", "ScenarioSelectStar", "StarPiece", "StarReturnDemoStarter", "SwitchArea"]
NOUVEAU = ["PortagesMac.sjis.cpp"]


def empreinte(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dest", default=str(BASE / "claude-matching/portages-sortie"))
    parser.add_argument("--verifier", action="store_true")
    args = parser.parse_args()
    for name, (path, attendu) in SOURCES.items():
        if empreinte(path) not in (attendu, empreinte(ICI / name)):  # déjà appliqué : même contenu que le portage
            sys.exit(f"{path.name} a changé depuis le portage : à fusionner à la main")
    for rel, attendu in ENTETES.items():
        if empreinte(LEGACY / rel) != attendu:
            sys.exit(f"{rel} a changé depuis le portage")
    if args.verifier:
        print(f"{len(SOURCES)} sources et {len(ENTETES)} en-têtes conformes")
        return
    dest = pathlib.Path(args.dest); dest.mkdir(parents=True, exist_ok=True)
    for name in list(SOURCES) + NOUVEAU:
        shutil.copy(ICI / name, dest / name)
    for rel in ENTETES:
        target = dest / "include" / rel
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy(ICI / "include" / rel, target)
    print(f"{len(SOURCES) + len(NOUVEAU)} sources et {len(ENTETES)} en-têtes écrits dans {dest}")
    print("Ajouter", dest / "include", "en tête des includes, et recompiler :", ", ".join(RECOMPILER))


if __name__ == "__main__":
    main()
