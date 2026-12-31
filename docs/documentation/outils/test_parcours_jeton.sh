#!/bin/zsh
# Test du minuteur de place de jeu (jeton) de parcours.sh et de jeton.sh, sans lancer de jeu :
# dossier de jetons privé, place unique tenue par un sleep. Usage : test_parcours_jeton.sh [BUILD]
RUN="$HOME/Library/Application Support/galaxy2-lab/claude-run"; B=${1:-c171}; ko=0
T=$(mktemp -d "${TMPDIR:-/tmp}/test-jeton.XXXXXX"); export JETON_DIR="$T/jetons" JETON_MAX=1
ok() { print -r -- "PASS $1"; }; ko() { print -r -- "FAIL $1"; ko=1; }
# 1. jeton.sh tué pendant la commande : la commande meurt aussi
/bin/zsh "$RUN/jeton.sh" /bin/sleep 4711 & J=$!; sleep 2
kill $J; sleep 1
pgrep -f "sleep 4711" >/dev/null && { ko "jeton tué : la commande survit"; pkill -f "sleep 4711"; } || ok "jeton tué : la commande meurt avec lui"
[ -d "$JETON_DIR/1" ] && ko "place non rendue" || ok "place rendue"
# 2. place occupée : l'étape échoue après PARCOURS_ATTENTE_JETON, et aucun jeu ne part ensuite
mkdir -p "$JETON_DIR/1"; /bin/sleep 300 & H=$!; echo $H > "$JETON_DIR/1/pid"
OUT="$T/out"; mkdir -p "$OUT"; D=$SECONDS
PARCOURS_ATTENTE_JETON=4 /bin/zsh "$RUN/parcours.sh" --groupe tir $B "$OUT"
DUREE=$((SECONDS-D))
grep -q "FAIL|pas de place de jeu (jeton) après 4 s" "$OUT/tir.res" 2>/dev/null && ok "étape en échec après 4 s ($DUREE s) : $(cat "$OUT/tir.res")" || ko "résultat inattendu : $(cat "$OUT/tir.res" 2>/dev/null)"
[ $DUREE -lt 30 ] && ok "le minuteur a coupé à temps" || ko "attente de $DUREE s"
kill $H; sleep 6   # la place se libère : un jeton orphelin lancerait le jeu ici
pgrep -f -- "--user $OUT/tir/user" >/dev/null && { ko "jeu orphelin lancé"; for p in $(pgrep -f -- "--user $OUT/tir/user"); do kill -9 $p; done; } || ok "aucun jeu orphelin"
pgrep -f "jeton.sh.*$OUT" >/dev/null && ko "jeton.sh orphelin" || ok "aucun jeton.sh orphelin"
rm -rf "$T"; exit $ko
