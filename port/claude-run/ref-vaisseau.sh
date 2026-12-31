#!/bin/zsh
# ref-vaisseau.sh ETIQUETTE : vrai jeu dans Dolphin (JeuV1.app de cap-v1, profil copié dans claude-run/dolphin-vaisseau, code UneEtoile),
# route de cap-v1 (tools/route.sh) jusqu'au vaisseau, puis captures et marche. Seul le pid lancé ici est fermé. 8 novembre.
G="$HOME/Library/Application Support/galaxy2-lab"; R="$G/claude-run"; U="$R/dolphin-vaisseau"; P="$U/Pipes/pipe1"
I=/Users/nico/Documents/Github/galaxy2-lab/native/tools/diag/dolphin_input.py; BIN="$G/claude-v1/JeuV1.app/Contents/MacOS/Dolphin"
E=$1; O="$R/captures/$E"; mkdir -p "$O"
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "refus : $libre Go libres"; exit 1; }
JD="$R/.jetons"; while :; do o=0; for s in "$JD"/*(N); do p=$(cat "$s/pid" 2>/dev/null); [ -n "$p" ] && kill -0 "$p" 2>/dev/null && o=1; done; [ $o = 0 ] && break; /bin/sleep 5; done
nohup /bin/zsh "$R/jeton.sh" "$BIN" -u "$U" -b -e "$G/discs/Galaxy2-USA.nkit.iso" > "$O/dolphin.log" 2>&1 &
S=$SECONDS; D=""; while [ -z "$D" ] && [ $((SECONDS-S)) -lt 600 ]; do D=$(/usr/bin/pgrep -f "^$BIN -u $U" | head -1); [ -n "$D" ] || /bin/sleep 2; done
[ -z "$D" ] && { echo "PAS DE PLACE"; exit 3; }
fin() { kill "$D" 2>/dev/null; /bin/sleep 3; kill -0 "$D" 2>/dev/null && kill -9 "$D"; echo "ferme $D"; }; trap fin EXIT INT TERM
in() { /usr/bin/python3 -I "$I" "$P" "$@"; }
cap() { W=$("$G/claude-v1/tools/fen" "$D"); [ -n "$W" ] && /usr/sbin/screencapture -x -o -l"$W" "$O/$1.png"; }
A() { in PRESS_A w0.7 RELEASE_A; }
/bin/sleep 45; cap boot
A; /bin/sleep 3; A; /bin/sleep 8; in PRESS_A PRESS_B w0.7 RELEASE_A RELEASE_B; /bin/sleep 7; cap fichiers
in SET_C_0.5_0.5 w0.8; A; /bin/sleep 4; in SET_C_0.683_0.08 w0.9; A; /bin/sleep 10; cap g1
for t in 1 2 3 4 5 6; do /bin/sleep 8; cap t$t; done
# Marche : ${MARCHE:-"SET_MAIN_0.5_0.0 w1.2 SET_MAIN_0.5_0.5"} puis captures
in ${=MARCHE:-SET_MAIN_0.5_0.0 w1.2 SET_MAIN_0.5_0.5}; /bin/sleep 2; cap m1
for t in 1 2 3; do /bin/sleep 6; cap n$t; done
