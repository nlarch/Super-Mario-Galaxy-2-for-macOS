#!/bin/zsh
# Un tour complet : corrections, compilation, lien, essai, résumé du prochain arrêt.
# Usage : cycle.sh NOM [LIMITE_S]
RUN="$HOME/Library/Application Support/galaxy2-lab/claude-run"
cd "$RUN" || exit 1
NAME="$1"; LIMIT="${2:-90}"
/usr/bin/arch -arm64 /usr/bin/python3 -I patch_sdi.py "$HOME/Library/Application Support/galaxy2-lab/orchestrator/direct-team-20261015/work/takobo-family-expansion-v1/lms-consumer-v1/src-v2/SceneDataInitializer.sjis.cpp" "$RUN/src/SceneDataInitializer.sjis.cpp" > /dev/null || exit 1
UNITS=$(/usr/bin/arch -arm64 /usr/bin/python3 -I patches.py) || { print -r -- "$UNITS"; exit 1; }
/usr/bin/arch -arm64 /usr/bin/python3 -I build.py "$NAME" ${=UNITS} 2>&1 | grep -v -E '^   _core|\.a'"'"'|^/Users' | cut -c1-170
[ -x "build/$NAME/Petari.app/Contents/MacOS/Petari" ] || exit 1
rm -rf "$NAME-run"
/bin/zsh run.sh "$NAME-run" "$RUN/build/$NAME/Petari.app" "$LIMIT" PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP="$(cat skip.txt)" "PETARI_DIAG_TP=$DIAG_TP" ${=DIAG_ENV}
R="$NAME-run"
print -r -- "stdout $(wc -l < $R/stdout.log) lignes, admis: $(grep -a -c 'diag-admit' $R/stdout.log)"
grep -a -E 'source composition placement returned|native-stage-composition-player' "$R/stdout.log" | head -3 | cut -c1-120
print -r -- "crees $(grep -a -c '\[diag-done\]' $R/stderr.log), sautes $(grep -a -c '\[diag-skip\]' $R/stderr.log), sans createur $(grep -a -c '\[diag-nocreator\]' $R/stderr.log), gardes $(grep -a -c 'diag-guard' $R/stdout.log)"
print -r -- "dernier: $(grep -a '\[diag-init\]' $R/stderr.log | tail -1)"
[ -f "$R/sample.txt" ] && grep -a -E 'FunctionAsyncExecutorThread::run' -A18 "$R/sample.txt" | grep -a -o -E '[A-Za-z_:~]+\([^)]*\)' | tail -7 | cut -c1-80
grep -a -m1 'last panic' "$R/stderr.log" | cut -c1-260
grep -a -E '^signal:' "$R/stderr.log" | head -1 | cut -c1-90
grep -a -E '^[0-9]+ +Petari' "$R/stderr.log" | sed -n '2,10p' | sed -E 's/^([0-9]+) +Petari +0x[0-9a-f]+ /\1 /' | cut -c1-120
tail -n 4 "$R/stdout.log" | cut -c1-150
