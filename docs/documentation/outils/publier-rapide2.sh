#!/bin/zsh
# publier-rapide2.sh [--sec] BUILD : publier-rapide.sh avec le parcours V1 en chaînes parallèles (11 novembre, session « publication parallèle »).
# Même règle que publier-rapide.sh, qui reste en place et inchangé : publication seulement si tout ce qui a été joué est PASS.
# Écarts avec publier-rapide.sh :
# - parcours V1 par parcours-v1-parallele.sh (socle, puis 4 chaînes ; série d'elle-même sous 30 Go, si Nicolas joue, ou PARCOURS_SERIE=1) ;
# - refus de partir sous PUBLIER_MIN_GO (27 Go par défaut : plancher de 25 Go + environ 2 Go consommés par une publication) ;
# - arrêt (INT/TERM) : tous les descendants sont tués, jeux compris (pkill -P ne tuait que les enfants directs, run.sh laissait vivre Petari) ;
# - --sec (ou PUBLIER_SEC=1) : affiche le plan sans prendre le verrou, sans test du jeton et sans lancer aucun jeu.
# - --essai (ou PUBLIER_ESSAI=1) : tout est joué comme une vraie publication (verrou compris), mais les lanceurs, .complet et le
#   branchement du prologue ne sont pas touchés ; journal à part (publier-rapide2-essai-BUILD.log) pour ne pas nourrir PUBLIER_NORMAL_PASSE.
# Même verrou (.publier.lock) et même journal (publier-rapide-BUILD.log) que publier-rapide.sh : les deux ne tournent jamais ensemble,
# et PUBLIER_NORMAL_PASSE=1 reprend un parcours normal passé par l'un ou l'autre.
BASE="$HOME/Library/Application Support/galaxy2-lab"; RUN="$BASE/claude-run"
L_NORMAL="/Users/nico/Documents/Github/galaxy2-lab/jouer-niveau-diagnostic.command"
L_V1="/Users/nico/Documents/Github/galaxy2-lab/jouer-v1.command"
VERROU="$RUN/.publier.lock"; STAMP="$RUN/.complet"; MIN_GO=${PUBLIER_MIN_GO:-27}
SEC=0; ESSAI=0
while [[ $1 == --* ]]; do case $1 in --sec) SEC=1;; --essai) ESSAI=1;; *) echo "option inconnue $1" >&2; exit 2;; esac; shift; done
[[ $PUBLIER_SEC == 1 ]] && SEC=1; [[ $PUBLIER_ESSAI == 1 ]] && ESSAI=1
BUILD="$1"; [[ "$BUILD" == c<-> ]] || { echo "usage : publier-rapide2.sh [--sec|--essai] cNNN" >&2; exit 2; }
JOURNAL="$RUN/publier-rapide-$BUILD.log"; (( ESSAI )) && JOURNAL="$RUN/publier-rapide2-essai-$BUILD.log"
[ -d "$RUN/build/$BUILD/Petari.app" ] || { echo "build $BUILD absent" >&2; exit 2; }
(( SEC )) || exec > >(tee -a "$JOURNAL") 2>&1
echo "== publier-rapide2 $BUILD $(date '+%F %T')$( (( SEC )) && echo ' (a sec)')$( (( ESSAI )) && echo ' (essai : lanceurs non modifies)')"
num() { grep -o 'build/c[0-9]*/Petari.app' "$1" | head -1 | sed -E 's#build/c([0-9]+)/Petari.app#\1#'; }
refuse_si_ancien() {
  local l; for l in "$L_NORMAL" "$L_V1"; do
    if [ "${BUILD#c}" -lt "$(num $l)" ]; then echo "PUBLICATION REFUSÉE : $BUILD est plus ancien que c$(num $l) (${l:t})."; exit 1; fi
  done; }
descendants() { local p; for p in $(pgrep -P $1 2>/dev/null); do descendants $p; echo $p; done; }
tuer_tout() { local l; l=($(descendants $$)); (( $#l )) || return 0; kill -TERM $l 2>/dev/null; sleep 5; kill -9 $l 2>/dev/null; true; }
refuse_si_ancien
LIBRE=$(df -g / | tail -1 | awk '{print $4}')
if (( LIBRE < MIN_GO )); then echo "PUBLICATION REFUSÉE : $LIBRE Go libres, il en faut $MIN_GO (plancher 25 + environ 2 pour la route)."; (( SEC )) || exit 1; fi
if (( ! SEC )); then
  while ! mkdir "$VERROU" 2>/dev/null; do
    p=$(cat "$VERROU/pid" 2>/dev/null)
    if [ -n "$p" ] && ! kill -0 "$p" 2>/dev/null; then rm -rf "$VERROU"; continue; fi
    echo "publication en cours (pid ${p:-?}), attente..."; sleep 10
  done
  echo $$ > "$VERROU/pid"; trap 'rm -rf "$VERROU"' EXIT
  trap 'echo "ARRÊTÉ (signal) : rien publié, jeux arrêtés"; tuer_tout; rm -rf "$VERROU"; exit 143' INT TERM
  refuse_si_ancien
fi
REF="c$(num $L_V1)"; T0=$SECONDS
if (( ! SEC )); then
  /bin/zsh "$RUN/test_parcours_jeton.sh" "$BUILD" >/dev/null || { echo "PUBLICATION REFUSÉE : test_parcours_jeton.sh en échec."; exit 1; }
fi

CHOIX=$(arch -arm64 /usr/bin/python3 -I "$RUN/choix-etapes.py" "$REF" "$BUILD") || { echo "PUBLICATION REFUSÉE : choix-etapes.py en échec."; exit 1; }
G_V1=$(echo "$CHOIX" | sed -n 's/^V1 //p'); G_N=$(echo "$CHOIX" | sed -n 's/^NORMAL //p'); echo "$CHOIX" | sed -n 's/^RAISON /raison : /p'
AGE=$(( $(date +%s) - $(stat -f %m "$STAMP" 2>/dev/null || echo 0) ))
if [[ $PUBLIER_COMPLET == 1 ]]; then G_V1=COMPLET; G_N=COMPLET; echo "complet demandé (PUBLIER_COMPLET=1)"
elif (( AGE > 86400 )); then G_V1=COMPLET; G_N=COMPLET; echo "complet : dernier parcours complet réussi il y a plus de 24 h"; fi
echo "référence $REF ; V1 : $G_V1 ; normal : $G_N"
# Parcours V1 (l'information est jouée à part, plus bas, une seule fois).
if [[ $G_V1 == COMPLET ]]; then GV="socle fichiers vaisseau carte scenario messages prologue sons boucle"; else GV="${G_V1//information/}"; fi
GV=${${GV## #}%% #}

if (( SEC )); then
  [[ $G_N == COMPLET || " $G_V1 " == *" sons "* ]] && echo "étape à part, avant : sons des objets (claude-audio/etape-sons.sh, 1 jeu, ~220 s)"
  [[ $G_N == COMPLET || " $G_V1 " == *" information "* ]] && echo "étape à part, avant : fenêtre d'information (parcours-information.sh, 1 jeu, ~150 s, seule sur le Mac)"
  echo "en même temps que le V1 : parcours normal ${${G_N:#COMPLET}:-complet} (parcours.sh, en série, 1 jeu à la fois)"
  PARCOURS_V1_GROUPES="$GV" /bin/zsh "$RUN/parcours-v1-parallele.sh" --sec "$BUILD"
  echo "à sec : rien joué, rien publié (verrou non pris)"; exit 0
fi

KO=0
joue() { echo "-- $1"; shift; "$@" || KO=1; }
# Étapes hors parcours : sons des objets (session audio) et fenêtre d'information (claude-transfo), une seule fois chacune.
if [[ $G_N == COMPLET || " $G_V1 " == *" sons "* ]]; then joue "sons des objets" /bin/zsh "$BASE/claude-audio/etape-sons.sh" "$BUILD"; fi
if [[ $G_N == COMPLET || " $G_V1 " == *" information "* ]]; then joue "fenetre d'information" /bin/zsh "$BASE/claude-transfo/tools/parcours-information.sh" "$BUILD" "$RUN"; fi
# Parcours normal et parcours V1 en même temps : chacun prend ses places par jeton.sh.
# PUBLIER_NORMAL_PASSE=1 : le parcours normal COMPLET de ce même build est déjà TOUT PASS dans ce journal (essai arrêté plus loin) ; on le reprend.
TN=$(mktemp -t parcours-normal); PG=""; [[ $G_N != COMPLET ]] && PG="$G_N"
if [[ $PUBLIER_NORMAL_PASSE == 1 && $G_N == COMPLET ]] && grep -q "^parcours $BUILD .*" "$RUN/publier-rapide-$BUILD.log" && grep -q 'durée [0-9]* s — TOUT PASS' "$RUN/publier-rapide-$BUILD.log"; then
  echo "parcours normal $BUILD repris du journal (déjà TOUT PASS)"; { grep -A40 "^parcours $BUILD " "$RUN/publier-rapide-$BUILD.log" | sed '/TOUT PASS/q'; echo "code=0"; } > "$TN"; PN=""
else
  ( PARCOURS_GROUPES="$PG" /bin/zsh "$RUN/parcours.sh" "$BUILD" > "$TN"; echo "code=$?" >> "$TN" ) &
  PN=$!
fi
BV=$(PARCOURS_V1_GROUPES="$GV" /bin/zsh "$RUN/parcours-v1-parallele.sh" "$BUILD"); CV=$?
[ -n "$PN" ] && wait $PN
CN=$(sed -n 's/^code=//p' "$TN" | tail -1); BN=$(grep -v '^code=' "$TN"); rm -f "$TN"
echo "$BN"
if [[ $CN != 0 ]] || ! echo "$BN" | tail -1 | grep -q 'TOUT PASS' || echo "$BN" | grep -q -E ' (FAIL|NON TESTÉ) '; then KO=1; fi
echo "$BV"
# Le V1 doit avoir un code nul, aucune ligne FAIL/ARRET, et au moins une ligne PASS (une sortie vide n'est pas un succès).
if [ $CV -ne 0 ] || echo "$BV" | grep -q -E '^(FAIL|ARRET)' || ! echo "$BV" | grep -q '^PASS'; then KO=1; fi

echo "durée $((SECONDS-T0)) s"
if [ $KO -ne 0 ]; then (( ESSAI )) && echo "(essai)"; echo "PUBLICATION REFUSÉE : au moins une étape n'est pas PASS. Lanceurs inchangés (c$(num $L_NORMAL), c$(num $L_V1))."; exit 1; fi
if (( ESSAI )); then echo "ESSAI TOUT PASS : $BUILD aurait été publié ; lanceurs, .complet et prologue non touchés (c$(num $L_NORMAL), c$(num $L_V1))"; exit 0; fi
refuse_si_ancien
[[ $G_V1 == COMPLET && $G_N == COMPLET ]] && touch "$STAMP"
/usr/bin/sed -i '' "s#build/[^/]*/Petari.app#build/$BUILD/Petari.app#" "$L_NORMAL"
/usr/bin/sed -i '' "s#build/[^/]*/Petari.app#build/$BUILD/Petari.app#" "$L_V1"
echo "PUBLIÉ : build/$BUILD/Petari.app dans les deux lanceurs ($([[ $G_V1 == COMPLET ]] && echo complet || echo "rapide depuis $REF"), V1 en parallèle)"
/bin/zsh "$RUN/branche-prologue.sh" "$L_V1" "$G_V1"  # 10 nov. : vrai prologue au lanceur V1 si le groupe prologue est PASS
