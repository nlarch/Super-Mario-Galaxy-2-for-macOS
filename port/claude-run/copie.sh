#!/bin/zsh
# Copie légère de claude-run : copie.sh DOSSIER [BUILD]. Sans les runs, avec le seul build demandé.
# 11 nov. : les scripts de la copie travaillent dans la copie (run.sh, bg.sh, build.py, patches.py, étapes) : chaque chemin
# « galaxy2-lab/claude-run » y est réécrit vers DOSSIER, sauf les jetons partagés (claude-run/.jetons) et le repérage des
# parties de Nicolas (claude-run/partie-). Les scripts de publication (publier*, branche-prologue) ne sont pas copiés.
SRC="$HOME/Library/Application Support/galaxy2-lab/claude-run"; DEST="${1:A}"; B="${2:-$(ls -t "$SRC/build" | head -1)}"
LIBRE=$(df -g / | tail -1 | awk '{print $4}'); [ "$LIBRE" -lt 20 ] && { echo "disque : ${LIBRE} Go libres, copie refusée sous 20 Go" >&2; exit 3; }
[ -e "$DEST" ] && { echo "existe déjà : $DEST" >&2; exit 1; }
[[ "$DEST" == "$SRC" || "$DEST" == "$SRC"/* ]] && { echo "la copie doit être hors de claude-run : $DEST" >&2; exit 1; }
mkdir -p "$DEST/build"
for f in "$SRC"/*(.); do case ${f:t} in publier*|branche-prologue.sh) continue;; esac; cp -c "$f" "$DEST/"; done
cp -c -R "$SRC/src" "$SRC/disc" "$SRC/vaisseau" "$SRC/tico" "$DEST/"  # vaisseau, tico : sources lues par patches.py
cp -c -R "$SRC/build/$B" "$DEST/build/"
cp -c -R "$SRC/c94g-run" "$DEST/" 2>/dev/null
for f in "$DEST"/*.(sh|py)(.N); do
  COPIE="$DEST" /usr/bin/perl -pi -e '
    s#claude-run/\.jetons#\x01J#g; s#/claude-run/partie-#\x01P#g;
    s#\$HOME/Library/Application Support/galaxy2-lab/claude-run#$ENV{COPIE}#g;
    s#\$(BASE|G|\{BASE\}|\{G\})/claude-run(?![-\w])#$ENV{COPIE}#g;
    s#BASE / "claude-run"#pathlib.Path(__file__).resolve().parent#g;
    s#pathlib\.Path\.home\(\) / "Library/Application Support/galaxy2-lab/claude-run"#pathlib.Path(__file__).resolve().parent#g;
    s#\x01J#claude-run/.jetons#g; s#\x01P#/claude-run/partie-#g;' "$f"
done
R=$(grep -l -E 'galaxy2-lab/claude-run[^-/]|/claude-run"|BASE / "claude-run"' "$DEST"/*.(sh|py)(.N) | grep -v -E '/jeton\.sh$')
[ -n "$R" ] && echo "à vérifier, chemin claude-run restant : ${R//$'\n'/ }" >&2
echo "$DEST : build $B"
