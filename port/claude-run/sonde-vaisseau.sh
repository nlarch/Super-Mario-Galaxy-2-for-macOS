#!/bin/zsh
# sonde-vaisseau.sh : copie de sonde-2d.sh (copie claude-run, 8 nov.), saut au vaisseau (PETARI_V1_VAISSEAU=600).
# BUILD ETIQUETTE LIMITE "s1 s2 ..." [VAR=VALEUR ...] : saut au prologue (PETARI_V1_VAISSEAU=600), un seul jeu à la fois.
G="$HOME/Library/Application Support/galaxy2-lab"; R="$G/claude-run"; cd "$R" || exit 1
B=$1; E=$2; L=$3; S=(${=4}); shift 4
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "refus : $libre Go libres"; exit 1; }
BIN="$R/build/$B/Petari.app/Contents/MacOS/Petari"; C="$G/claude-run/captures"; mkdir -p "$C"
rm -rf "$E"
# Règle commune (cap-v1, 7 novembre) : un seul jeu de vérification à la fois sur le Mac ; on attend qu'aucun jeton ne soit tenu.
JD="$HOME/Library/Application Support/galaxy2-lab/claude-run/.jetons"
while :; do occupe=0; for s in "$JD"/*(N); do p=$(cat "$s/pid" 2>/dev/null); [ -n "$p" ] && kill -0 "$p" 2>/dev/null && occupe=1; done; [ $occupe = 0 ] && break; /bin/sleep 5; done
/bin/zsh jeton.sh /bin/zsh run.sh "$E" "$R/build/$B/Petari.app" "$L" PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_V1_VAISSEAU=600 "$@" > "$R/$E.out" 2>&1 &
# 11 nov. (carte-monde) : le jeu de CE lancement (descendant de jeton.sh), pas le premier Petari du meme build : une
# publication fait tourner plusieurs jeux du meme build a la fois, et pgrep prenait parfois la fenetre d'un autre.
desc() { local c; for c in $(/usr/bin/pgrep -P $1); do print $c; desc $c; done; }
J=$!; T=$SECONDS; P=""
while [ -z "$P" ] && [ $((SECONDS-T)) -lt 3600 ] && kill -0 $J 2>/dev/null; do P=$(desc $J | while read q; do [[ "$(/bin/ps -o command= -p $q)" == "$BIN"* ]] && { print $q; break; }; done); /bin/sleep 1; done
[ -z "$P" ] && { wait $J; echo "jeu non lance ou arrete au demarrage"; tail -2 "$R/$E.out"; exit 1; }
T0=$SECONDS
for s in $S; do
  while [ $((SECONDS-T0)) -lt $s ] && kill -0 $P 2>/dev/null; do /bin/sleep 0.5; done
  W=$("$G/claude-audio/tools/win" $P); [ -n "$W" ] && /usr/sbin/screencapture -x -o -l "$W" "$C/$E-$s.png"
  /usr/bin/wc -l < "$R/$E/stderr.log" 2>/dev/null | tr -d ' ' > "$C/$E-$s.lignes"  # 12 nov. : repere de la capture dans le journal
done
wait $J; tail -1 "$R/$E.out"
