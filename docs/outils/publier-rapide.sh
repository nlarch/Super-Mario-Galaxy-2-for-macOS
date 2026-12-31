#!/bin/zsh
# Publie un build sur LES DEUX lanceurs en ne rejouant que les étapes touchées par ses changements (8 novembre).
# Usage : publier-rapide.sh BUILD        (journal : claude-run/publier-rapide-BUILD.log)
# - Référence : le build de jouer-v1.command, qui a passé les deux parcours.
# - choix-etapes.py compare le code des deux builds fonction par fonction et donne les groupes à rejouer.
#   Une fonction changée qu'aucune règle ne classe impose le parcours COMPLET.
# - Parcours COMPLET aussi si le dernier complet réussi date de plus de 24 h (fichier .complet), ou si PUBLIER_COMPLET=1.
# - Le complet ne rejoue rien en double : parcours normal une fois, parcours V1 une fois, fenêtre d'information une fois.
# - Publication seulement si tout ce qui a été joué est PASS. Refus si BUILD est plus ancien qu'un des lanceurs.
# publier.sh et publier-v1.sh restent utilisables tels quels.
BASE="$HOME/Library/Application Support/galaxy2-lab"; RUN="$BASE/claude-run"
L_NORMAL="/Users/nico/Documents/Github/galaxy2-lab/jouer-niveau-diagnostic.command"
L_V1="/Users/nico/Documents/Github/galaxy2-lab/jouer-v1.command"
VERROU="$RUN/.publier.lock"; STAMP="$RUN/.complet"
BUILD="$1"; [[ "$BUILD" == c<-> ]] || { echo "usage : publier-rapide.sh cNNN" >&2; exit 2; }
[ -d "$RUN/build/$BUILD/Petari.app" ] || { echo "build $BUILD absent" >&2; exit 2; }
exec > >(tee -a "$RUN/publier-rapide-$BUILD.log") 2>&1
echo "== publier-rapide $BUILD $(date '+%F %T')"
num() { grep -o 'build/c[0-9]*/Petari.app' "$1" | head -1 | sed -E 's#build/c([0-9]+)/Petari.app#\1#'; }
refuse_si_ancien() {
  local l; for l in "$L_NORMAL" "$L_V1"; do
    if [ "${BUILD#c}" -lt "$(num $l)" ]; then echo "PUBLICATION REFUSÉE : $BUILD est plus ancien que c$(num $l) (${l:t})."; exit 1; fi
  done; }
refuse_si_ancien
while ! mkdir "$VERROU" 2>/dev/null; do
  p=$(cat "$VERROU/pid" 2>/dev/null)
  if [ -n "$p" ] && ! kill -0 "$p" 2>/dev/null; then rm -rf "$VERROU"; continue; fi
  echo "publication en cours (pid ${p:-?}), attente..."; sleep 10
done
echo $$ > "$VERROU/pid"; trap 'rm -rf "$VERROU"' EXIT; trap 'pkill -TERM -P $$; rm -rf "$VERROU"; echo "ARRÊTÉ (signal) : rien publié"; exit 143' INT TERM
refuse_si_ancien
REF="c$(num $L_V1)"; T0=$SECONDS
/bin/zsh "$RUN/test_parcours_jeton.sh" "$BUILD" >/dev/null || { echo "PUBLICATION REFUSÉE : test_parcours_jeton.sh en échec."; exit 1; }

CHOIX=$(arch -arm64 /usr/bin/python3 -I "$RUN/choix-etapes.py" "$REF" "$BUILD") || { echo "PUBLICATION REFUSÉE : choix-etapes.py en échec."; exit 1; }
G_V1=$(echo "$CHOIX" | sed -n 's/^V1 //p'); G_N=$(echo "$CHOIX" | sed -n 's/^NORMAL //p'); echo "$CHOIX" | sed -n 's/^RAISON /raison : /p'
AGE=$(( $(date +%s) - $(stat -f %m "$STAMP" 2>/dev/null || echo 0) ))
if [[ $PUBLIER_COMPLET == 1 ]]; then G_V1=COMPLET; G_N=COMPLET; echo "complet demandé (PUBLIER_COMPLET=1)"
elif (( AGE > 86400 )); then G_V1=COMPLET; G_N=COMPLET; echo "complet : dernier parcours complet réussi il y a plus de 24 h"; fi
echo "référence $REF ; V1 : $G_V1 ; normal : $G_N"
[[ $PUBLIER_SEC == 1 ]] && { echo "à sec (PUBLIER_SEC=1) : rien joué, rien publié"; exit 0; }

KO=0
joue() { echo "-- $1"; shift; "$@" || KO=1; }
# Étapes hors parcours : sons des objets (session audio) et fenêtre d'information (claude-transfo), une seule fois chacune.
if [[ $G_N == COMPLET || " $G_V1 " == *" sons "* ]]; then joue "sons des objets" /bin/zsh "$BASE/claude-audio/etape-sons.sh" "$BUILD"; fi
if [[ $G_N == COMPLET || " $G_V1 " == *" information "* ]]; then joue "fenetre d'information" /bin/zsh "$BASE/claude-transfo/tools/parcours-information.sh" "$BUILD" "$RUN"; fi
# Parcours normal et parcours V1 en même temps (8 novembre) : chacun prend ses places par jeton.sh (3, ou 1 quand Nicolas joue).
# PUBLIER_NORMAL_PASSE=1 : le parcours normal COMPLET de ce même build est déjà TOUT PASS dans ce journal (essai arrêté plus loin) ; on le reprend.
TN=$(mktemp -t parcours-normal); PG=""; [[ $G_N != COMPLET ]] && PG="$G_N"
if [[ $PUBLIER_NORMAL_PASSE == 1 && $G_N == COMPLET ]] && grep -q "^parcours $BUILD .*" "$RUN/publier-rapide-$BUILD.log" && grep -q 'durée [0-9]* s — TOUT PASS' "$RUN/publier-rapide-$BUILD.log"; then
  echo "parcours normal $BUILD repris du journal (déjà TOUT PASS)"; { grep -A40 "^parcours $BUILD " "$RUN/publier-rapide-$BUILD.log" | sed '/TOUT PASS/q'; echo "code=0"; } > "$TN"; PN=""
else
  ( PARCOURS_GROUPES="$PG" /bin/zsh "$RUN/parcours.sh" "$BUILD" > "$TN"; echo "code=$?" >> "$TN" ) &
  PN=$!
fi
# Parcours V1 (l'information est déjà jouée plus haut).
if [[ $G_V1 == COMPLET ]]; then GV="socle fichiers vaisseau carte scenario messages prologue sons boucle"; else GV="${G_V1//information/}"; fi
BV=$(PARCOURS_V1_GROUPES="$GV" /bin/zsh "$RUN/parcours-v1-groupes.sh" "$BUILD"); CV=$?
[ -n "$PN" ] && wait $PN
CN=$(sed -n 's/^code=//p' "$TN" | tail -1); BN=$(grep -v '^code=' "$TN"); rm -f "$TN"
echo "$BN"
if [[ $CN != 0 ]] || ! echo "$BN" | tail -1 | grep -q 'TOUT PASS' || echo "$BN" | grep -q -E ' (FAIL|NON TESTÉ) '; then KO=1; fi
echo "$BV"
if [ $CV -ne 0 ] || echo "$BV" | grep -q -E '^(FAIL|ARRET)'; then KO=1; fi

echo "durée $((SECONDS-T0)) s"
if [ $KO -ne 0 ]; then echo "PUBLICATION REFUSÉE : au moins une étape n'est pas PASS. Lanceurs inchangés (c$(num $L_NORMAL), c$(num $L_V1))."; exit 1; fi
refuse_si_ancien
[[ $G_V1 == COMPLET && $G_N == COMPLET ]] && touch "$STAMP"
/usr/bin/sed -i '' "s#build/[^/]*/Petari.app#build/$BUILD/Petari.app#" "$L_NORMAL"
/usr/bin/sed -i '' "s#build/[^/]*/Petari.app#build/$BUILD/Petari.app#" "$L_V1"
echo "PUBLIÉ : build/$BUILD/Petari.app dans les deux lanceurs ($([[ $G_V1 == COMPLET ]] && echo complet || echo "rapide depuis $REF"))"
/bin/zsh "$RUN/branche-prologue.sh" "$L_V1" "$G_V1"  # 10 nov. : vrai prologue au lanceur V1 si le groupe prologue est PASS
