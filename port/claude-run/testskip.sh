#!/bin/zsh
# Retire un type de skip.txt et lance 45 s en arriere-plan. Usage : testskip.sh BUILD TYPE
RUNROOT="$HOME/Library/Application Support/galaxy2-lab/claude-run"; cd "$RUNROOT" || exit 1
B="$1"; T="$2"; R="skip-$T-run"; [ -d "$R" ] && R="skip-$T-$(date +%H%M%S)-run"
SKIP=$(tr ',' '\n' < skip.txt | grep -v -x "$T" | paste -sd, -)
/bin/zsh bgrun.sh "$B" "$R" "PETARI_DIAG_SKIP=$SKIP"
for i in $(seq 1 45); do /bin/sleep 1; pgrep -f "build/$B/Petari.app/Contents/MacOS/Petari" >/dev/null || break; done
pkill -f "build/$B/Petari.app/Contents/MacOS/Petari"; /bin/sleep 1
print -r -- "$T: $i s, crees=$(grep -a -c '\[diag-done\]' $R/stderr.log), tick=$(grep -a 'diag-stat' $R/stderr.log | tail -1 | sed -E 's/.*tick=([0-9]+).*/\1/'), panic=$(grep -a -m1 'last panic' $R/stderr.log | cut -c1-130)"
grep -a -m1 '^signal:' "$R/stderr.log" | cut -c1-70
grep -a '\[diag-init\]' "$R/stderr.log" | tail -1 | cut -c1-70
