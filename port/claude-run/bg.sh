#!/bin/zsh
# Corrections, compilation et lien sans lancer le jeu. Usage : bg.sh NOM
RUN="$HOME/Library/Application Support/galaxy2-lab/claude-run"
cd "$RUN" || exit 1
/usr/bin/arch -arm64 /usr/bin/python3 -I patch_sdi.py "$HOME/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/takobo-family-expansion-v1/lms-consumer-v1/src-v2/SceneDataInitializer.sjis.cpp" "$RUN/src/SceneDataInitializer.sjis.cpp" > /dev/null || exit 1
UNITS=$(/usr/bin/arch -arm64 /usr/bin/python3 -I patches.py) || { print -r -- "$UNITS"; exit 1; }
/usr/bin/arch -arm64 /usr/bin/python3 -I build.py "$1" ${=UNITS} 2>&1 | grep -E "error|rc=[1-9]|lien|ancre" | cut -c1-175
