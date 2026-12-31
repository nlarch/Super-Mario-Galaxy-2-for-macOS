#!/bin/zsh
# sonde-arrivee.sh BUILD ETIQUETTE [VAR=VALEUR ...] : vrai chemin V1 (fichier, boss, étoile, retour au vaisseau) comme p-etoile de
# parcours-v1.sh, trace caméra, captures toutes les 4 s pendant 40 s dès « MarioFaceShipGalaxy demarre ». 8 novembre.
G="$HOME/Library/Application Support/galaxy2-lab"; R="$G/claude-run"; cd "$R" || exit 1
B=$1; E=$2; shift 2; C="$R/captures"; mkdir -p "$C"
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "refus : $libre Go libres"; exit 1; }
JD="$R/.jetons"; while :; do o=0; for s in "$JD"/*(N); do p=$(cat "$s/pid" 2>/dev/null); [ -n "$p" ] && kill -0 "$p" 2>/dev/null && o=1; done; [ $o = 0 ] && break; /bin/sleep 5; done
TC='PETARI_V1_TOUCHES=1500:AB;2400:A;3000:A;3600:A;4200:A;5200:A;6700:A;7200:A'; QC='PETARI_V1_POINTEUR=1900:-0.47,0.3;2700:0.28,0.6;3300:-0.56,-0.39;3900:0.28,0.6;4900:0.515,0.77;6200:0,0.1'
rm -rf "$E"
/bin/zsh jeton.sh /bin/zsh run.sh "$E" "$R/build/$B/Petari.app" 330 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico "$TC" "$QC" PETARI_DIAG_BOSS_AUTO=1 "PETARI_DIAG_TP=400:-14755,-6337,-39110" "PETARI_DIAG_TP_LOOP=4300:-14711,-4993,-40176" PETARI_TRACE_CAMERA=1 "$@" > "$R/$E.out" 2>&1 &
J=$!; BIN="$R/build/$B/Petari.app/Contents/MacOS/Petari"; T=$SECONDS
while kill -0 $J 2>/dev/null && ! grep -aq 'scene MarioFaceShipGalaxy demarre' "$E/stderr.log" 2>/dev/null; do /bin/sleep 1; [ $((SECONDS-T)) -gt 400 ] && break; done
P=$(/usr/bin/pgrep -f "^$BIN" | head -1); echo "vaisseau a $((SECONDS-T)) s, jeu $P"
for k in 0 1 2 3 4 5 6 7 8 9 10; do kill -0 $J 2>/dev/null || break; W=$("$G/claude-audio/tools/win" $P); [ -n "$W" ] && /usr/sbin/screencapture -x -o -l "$W" "$C/$E-a$((k*4)).png"; /bin/sleep 4; done
wait $J; tail -1 "$R/$E.out"
