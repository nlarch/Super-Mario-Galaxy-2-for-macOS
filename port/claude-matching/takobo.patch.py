#!/usr/bin/python3
"""Retire de Takobo les contournements de cycle de vie, sans test PETARI_DIAG_PLACEMENT.

Trois causes, toutes dans le code Mac :
- les placements précèdent Mario dans la scène : Mario est relu à l'usage, plus figé à la création ;
- la qualification ne valait que pour le placement n° 4 : le test porte sur le nom de l'objet ;
- la clé de ressource porte toujours « .arc ».
Le contrôle du root, retiré par le diagnostic, est rétabli.

Usage : takobo.patch.py [--dest DOSSIER] [--verifier]   (défaut : claude-matching/takobo-sortie/)
"""
import argparse
import hashlib
import pathlib
import sys

BASE = pathlib.Path.home() / "Library/Application Support/galaxy2-lab"
RUN = BASE / "claude-run/src"
D = b'std::getenv("PETARI_DIAG_PLACEMENT")'
EDITS = {
    "NativeTakoboComponents.sjis.cpp": [
        (b'auto life=NativeMarioFixture::observeLifecycle();require(' + D + b'||(life.stable&&life.generation&&life.init2Returned&&life.actorPresent),"actual Mario lifecycle not adopted before native Takobo");generation=life.generation;',
         b'auto life=NativeMarioFixture::observeLifecycle();generation=life.generation; // Les placements precedent Mario : il est relu a chaque usage.'),
        (b'&&(' + D + b'||(mario&&MR::isPlayerElementModeNormal())),"actual root/normal Mario required before Takobo init");',
         b',"actual root required before Takobo init");'),
        (b' if(' + D + b'){auto* mh=MR::getMarioHolder();const_cast<Profile*>(this)->mario=mh?mh->getMarioActor():nullptr;}\n',
         b' {auto* mh=MR::getMarioHolder();const_cast<Profile*>(this)->mario=mh?mh->getMarioActor():nullptr;}\n'),
        (b' require(' + D + b'||(MR::getStageDataHolder()==root&&MR::getMarioHolder()&&MR::getMarioHolder()->getMarioActor()==mario&&MR::isPlayerElementModeNormal()),"normal avatar/root identity changed");\n',
         b' require(MR::getStageDataHolder()==root,"root identity changed");\n'),
        (b' const bool diag=' + D + b'!=nullptr;\n if(!diag&&NativeOriginalStageComposition::sourceScenarioTakoboPlacement(row)){initScenario(actor,row);return;}\n',
         b''),
        (b' require(diag||NativeOriginalStageComposition::inspectCommonTakobo(row,fields)==NativeOriginalStageComposition::TakoboBindingStatus::Qualified,"unqualified original Takobo placement");\n',
         b' require(MR::isEqualObjectName(row,"Takobo"),"unqualified original Takobo placement");\n'),
        (b' require(diag||(MR::getPlacedZoneId(row)==0&&row.mIndex==4),"late native placement owner differs");\n', b''),
        (b'MR::createAndAddResourceHolder(' + D + b'?diagArc:model)', b'MR::createAndAddResourceHolder(diagArc)'),
        (b'require(' + D + b'||(receiver&&receiver->mHost==p.mario&&receiver->mType==ATYPE_PLAYER&&(receiver==p.mario->getSensor("body")||receiver==p.mario->getSensor("dummy"))),',
         b'require(receiver&&receiver->mHost==p.mario&&receiver->mType==ATYPE_PLAYER,'),
    ],
    "NativeTakoboBehavior.sjis.cpp": [
        (b'require(' + D + b'||receiver->mHost==p.mario,"unadopted player contact");',
         b'require(receiver->mHost==p.mario,"unadopted player contact");'),
    ],
}
EMPREINTES = {"NativeTakoboComponents.sjis.cpp": "a8aaaf15b1cb4bfcb483629dca53492c689e426fe4cc1d67d1c8a10e628a42d6", "NativeTakoboBehavior.sjis.cpp": "6a1990c990ebbd681aa10f5eec7b2ef35d6b323daa1a89a5798e38f42370ad93"}


def patched(name):
    raw = (RUN / name).read_bytes()
    actual = hashlib.sha256(raw).hexdigest()
    if actual != EMPREINTES[name]:
        sys.exit(f"{name} a changé ({actual}) : patch à relire")
    for old, new in EDITS[name]:
        if raw.count(old) != 1:
            sys.exit(f"{name} : motif trouvé {raw.count(old)} fois : {old[:60]!r}")
        raw = raw.replace(old, new)
    return raw


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--dest", default=str(BASE / "claude-matching/takobo-sortie"))
    parser.add_argument("--verifier", action="store_true")
    args = parser.parse_args()
    results = {name: patched(name) for name in EDITS}
    if args.verifier:
        print(f"{len(results)} sources conformes")
        return
    dest = pathlib.Path(args.dest); dest.mkdir(parents=True, exist_ok=True)
    for name, raw in results.items():
        (dest / name).write_bytes(raw)
    print(f"{len(results)} sources écrites dans {dest}")


if __name__ == "__main__":
    main()
