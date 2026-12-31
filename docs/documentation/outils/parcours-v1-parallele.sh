#!/bin/zsh
# parcours-v1-parallele.sh [--sec|--fabriquer] BUILD : même parcours V1 que parcours-v1-groupes.sh, en chaînes parallèles après le socle.
# 9 novembre (écrit, jamais joué) ; repris le 11 novembre (session « publication parallèle ») :
# - Les chaînes jouent une copie GÉNÉRÉE de parcours-v1-groupes.sh (fabriquer ci-dessous), jamais une copie à la main :
#   l'ancienne copie parcours-v1-groupes2.sh avait perdu etape-passage-v1.sh (ajoutée le 10 novembre) sans que rien ne le dise.
# - garde() d'une chaîne ne supprime que les dossiers de run de SES groupes (MOTIFS). L'ancienne règle « immobile depuis 3 min »
#   supprimait des runs voisins finis mais pas encore jugés (etape-carte.sh joue trois jeux puis juge ; l'attente d'un jeton peut
#   dépasser 3 min) : faux FAIL. Les dossiers sans chaîne sont signalés et nettoyés à la fin, chaînes finies.
# - Surveillance : sous 25 Go libres pendant les chaînes, toutes les chaînes sont arrêtées avec leurs jeux (ligne ARRET, code 2).
#   Un signal INT/TERM arrête aussi toutes les chaînes et leurs jeux (descendants entiers : run.sh ne tue pas son Petari).
# - Une chaîne terminée sans code (tuée) donne une ligne ARRET, jamais un succès.
# Série (parcours-v1-groupes.sh, comme avant) si : PARCOURS_SERIE=1, moins de 30 Go libres au départ (PARCOURS_SEUIL_GO), ou la
# copie ne se fabrique pas (lignes d'ancrage changées dans parcours-v1-groupes.sh).
# Nicolas qui joue (jeton.sh n'a alors que 2 places) ne fixe plus la série pour toute la route (c205, 11 novembre : un film Dolphin
# de cap-v1 de 96 s, pris pour Nicolas, a mis toute la route en série). Le mode est réévalué avant de lancer chaque chaîne :
# Nicolas joue ou moins de 30 Go => une chaîne à la fois ; sinon toutes les chaînes restantes partent ensemble.
# Dolphin compté comme Nicolas seulement s'il n'a ni -u ni --user sous ~/Library/Application Support/galaxy2-lab/ (même règle que
# jeton.sh corrigé par la session boss), ni « dolphin-user » (ancienne règle, gardée).
# PARCOURS_V1_GROUPES vide = tous les groupes. PARCOURS_CHAINES : chaînes séparées par « | » (défaut CHAINES ci-dessous).
# Sortie : lignes PASS/FAIL/ARRET/NOTE (socle, puis chaîne par chaîne, chacune précédée de « -- chaine X ») ;
# code 0 si tout passe, 2 sur arrêt disque, 143 sur signal, 1 sinon.
# --sec : affiche le plan (mode, chaînes, durées estimées) sans lancer aucun jeu. --fabriquer : réécrit parcours-v1-groupes2.sh.
# Essais sans jeu : PARCOURS_RUN_DIR (dossier de run jetable), PARCOURS_V1_COPIE (faux parcours joué à la place de la copie),
# PARCOURS_PLANCHER_GO (plancher de la surveillance). Jamais en publication.
R0="$HOME/Library/Application Support/galaxy2-lab/claude-run"; SRC="$R0/parcours-v1-groupes.sh"; R="${PARCOURS_RUN_DIR:-$R0}"; cd "$R" || exit 1
MODE=jouer; [[ $1 == --sec ]] && { MODE=sec; shift; }; [[ $1 == --fabriquer ]] && { MODE=fabriquer; shift; }
B=$1
[[ $MODE == fabriquer || "$B" == c<-> ]] || { echo "usage : parcours-v1-parallele.sh [--sec|--fabriquer] cNNN" >&2; exit 2; }
SEUIL_PARALLELE=${PARCOURS_SEUIL_GO:-30}; PLANCHER=${PARCOURS_PLANCHER_GO:-25}
# Équilibrage (11 novembre) sur les limites run.sh de chaque étape (DUREE) : 4 chaînes de 29 à 36 min au lieu de 3 (la 3e en
# faisait 54). Avec le parcours normal de publier-rapide2.sh : 5 jeux au plus, les 5 places de jeton.sh.
CHAINES=${PARCOURS_CHAINES:-"boucle messages|vaisseau scenario|prologue|carte fichiers sons information"}
# Somme des limites run.sh (secondes de jeu à 60 images/s) et nombre de jeux par groupe, lues dans les étapes le 11 novembre.
typeset -A DUREE JEUX MOTIFS
DUREE=(socle 615 fichiers 130 vaisseau 1390 carte 920 scenario 280 messages 230 information 130 prologue 1670 sons 780 boucle 1500)
JEUX=(socle 4 fichiers 2 vaisseau 11 carte 5 scenario 3 messages 2 information 1 prologue 5 sons 6 boucle 1)
# Dossiers de run de chaque groupe (motifs zsh, @ = BUILD) : seuls ceux-là sont nettoyés par la chaîne qui joue le groupe.
MOTIFS=(
  socle       "p-titre p-etoile p-diag"
  fichiers    "p-relu etape-@-fichiers"
  vaisseau    "p-vaisseau p-vaisseau2 p-transfo p-temoin etape-@-panneau-* etape-@-vaisseau-s2 etape-@-pnjv1 etape-@-pnj13 etape-@-passages etape-@-passage-carte"
  carte       "etape-@-carte etape-@-carte-*"
  scenario    "p-saut etape-@-attente etape-@-choix"
  messages    "p-personnages p-dialogues"
  information "p-information"
  prologue    "p6-prologue p5-village p-koopa p-lanceur p-passage"
  sons        "p-sons-v1 p-micro-v1 p-mus-*"
  boucle      "etape-@-boucle"
)
LETTRES=(A B C D E F G H)

# Copie de parcours-v1-groupes.sh pour les chaînes : veut() saute le socle (PARCOURS_SANS_SOCLE=1), garde() ne supprime que les
# dossiers de PARCOURS_CHAINE_MOTIFS quand la variable est posée. Deux ancrages exacts ; s'il en manque un, refus (=> série).
fabriquer() { # SRC DST
  awk '
    /^veut\(\) \{/ && !v { v=1
      print "# Copie générée par parcours-v1-parallele.sh depuis parcours-v1-groupes.sh : NE PAS ÉDITER (refaire avec --fabriquer)."
      print "# PARCOURS_SANS_SOCLE=1 saute le socle ; PARCOURS_CHAINE_MOTIFS limite garde() aux dossiers de la chaîne."
      print "garde_ok() { [[ -z $PARCOURS_CHAINE_MOTIFS ]] && return 0; local m; for m in ${=PARCOURS_CHAINE_MOTIFS}; do [[ $1 == ${~m} ]] && return 0; done; return 1; }"
      sub(/^veut\(\) \{/, "veut0() {"); print
      print "veut() { [[ $1 == socle && $PARCOURS_SANS_SOCLE == 1 ]] && return 1; veut0 \"$@\"; }"
      next }
    /^  for d in \$R\/p-\*\(N\/\) \$R\/etape-\*\(N\/\); do/ && !g { g=1; print
      print "    garde_ok \"${d:t}\" || continue"; next }
    { print }
    END { exit !(v && g) }' "$1" > "$2"
}
motifs_de() { local g m o=""; for g in ${=1}; do m=${MOTIFS[$g]}; o="$o ${m//@/$B}"; done; echo "${o# }"; }
veut() { [[ -z "$PARCOURS_V1_GROUPES" || " $PARCOURS_V1_GROUPES " == *" $1 "* ]]; }
garder() { local g o=""; for g in ${=1}; do veut $g && o="$o $g"; done; echo "${o# }"; }
estime() { local g s=0; for g in ${=1}; do (( s += ${DUREE[$g]:-0} + 20 * ${JEUX[$g]:-0} )); done; echo $s; }
# Essais : NICOLAS_PS_FICHIER (fichier relu à chaque appel) remplace la sortie de ps.
nicolas_joue() { local c l G="$HOME/Library/Application Support/galaxy2-lab/"
  if [[ -n $NICOLAS_PS_FICHIER ]]; then c=$(<"$NICOLAS_PS_FICHIER"); else c=$(ps -axo command); fi
  for l in ${(f)c}; do
    [[ $l == *MacOS/Petari\ *"/claude-run/partie-"* ]] && return 0
    [[ $l == *MacOS/Dolphin* ]] || continue
    [[ $l == *dolphin-user* ]] && continue                    # profil d'agent (ancienne règle)
    [[ $l == *\ (-u|--user)(\ |=)"$G"* ]] && continue         # profil d'agent sous galaxy2-lab (film cap-v1, etc.)
    return 0
  done; return 1; }
descendants() { local p; for p in $(pgrep -P $1 2>/dev/null); do descendants $p; echo $p; done; }
tuer() { local l=() p; for p in "$@"; do l+=($(descendants $p) $p); done; (( $#l )) || return 0
  kill -TERM $l 2>/dev/null; sleep 5; kill -9 $l 2>/dev/null; true; }
nettoyer() { # comme garde() du parcours en série, une fois les chaînes finies : tout sauf p-creer
  local T=$R/preuves/parcours-$B d; mkdir -p $T
  for d in $R/p-*(N/) $R/etape-*(N/); do [[ ${d:t} == p-creer ]] && continue
    [ -f "$d/stderr.log" ] && gzip -c "$d/stderr.log" > $T/${d:t}-$RANDOM.log.gz; rm -rf "$d"; done; }

if [[ $MODE == fabriquer ]]; then
  if fabriquer "$SRC" "$R/parcours-v1-groupes2.sh.tmp"; then
    mv "$R/parcours-v1-groupes2.sh.tmp" "$R/parcours-v1-groupes2.sh"; echo "parcours-v1-groupes2.sh refait depuis parcours-v1-groupes.sh"; exit 0; fi
  rm -f "$R/parcours-v1-groupes2.sh.tmp"; echo "ancrage introuvable dans parcours-v1-groupes.sh : copie non faite" >&2; exit 1
fi

# --- Mode : parallèle ou série, et pourquoi ---
F=$(df -g / | tail -1 | awk '{print $4}'); POURQUOI=""
TMPD=$(mktemp -d -t parcours-v1-par); trap 'rm -rf "$TMPD"' EXIT; G2="$TMPD/groupes2.sh"
if [[ $PARCOURS_SERIE == 1 ]]; then POURQUOI="PARCOURS_SERIE=1"
elif (( F < SEUIL_PARALLELE )); then POURQUOI="$F Go libres, il en faut $SEUIL_PARALLELE pour les chaines"
elif ! fabriquer "$SRC" "$G2"; then POURQUOI="copie de parcours-v1-groupes.sh impossible (ancrage change)"; fi
if [[ -z $POURQUOI ]] && ! cmp -s "$G2" "$R/parcours-v1-groupes2.sh"; then
  echo "NOTE parcours-v1-groupes2.sh n'est plus la copie de parcours-v1-groupes.sh : la copie fraiche est jouee (refaire avec --fabriquer)"
fi
[[ -n $PARCOURS_V1_COPIE ]] && cp "$PARCOURS_V1_COPIE" "$G2"

# --- Plan ---
SOCLE=socle   # parcours-v1-groupes.sh joue toujours le socle
typeset -a NOMS LISTES
i=0; for c in "${(@s:|:)CHAINES}"; do c=$(garder "$c"); [[ -z $c ]] && continue; (( i++ )); NOMS+=($LETTRES[i]); LISTES+=("$c"); done
TOTAL_SERIE=$(estime "$SOCLE ${(j: :)LISTES}")
CRIT=0; for c in "${LISTES[@]}"; do d=$(estime "$c"); (( d > CRIT )) && CRIT=$d; done
plan() {
  echo "plan V1 $B : $F Go libres ; groupes ${PARCOURS_V1_GROUPES:-tous} ; serie estimee $TOTAL_SERIE s"
  if [[ -n $POURQUOI ]]; then echo "  mode SERIE ($POURQUOI) : parcours-v1-groupes.sh"; [[ $MODE == sec ]] || return 0
    echo "  (plan parallele qui serait joue sans cette raison :)"; fi
  local k; echo "  socle seul d'abord : $(estime socle) s"
  for k in {1..$#LISTES}; do echo "  chaine $NOMS[k] : $LISTES[k] ($(estime "$LISTES[k]") s ; nettoie $(motifs_de "$LISTES[k]"))"; done
  if nicolas_joue; then echo "  Nicolas joue en ce moment : tant qu'il joue, une chaine a la fois (reevalue avant chaque chaine)"; fi
  echo "  ${POURQUOI:+(}mode PARALLELE${POURQUOI:+)} : $#LISTES chaines ; estime $(( $(estime socle) + CRIT )) s a 60 images/s (run.sh etire un jeu jusqu'a 3x sous charge)"
  [[ " ${LISTES[*]} " == *" information "* ]] && echo "  attention : parcours-information.sh attend qu'aucun jeton ne soit tenu, donc la fin des autres chaines"
  true
}
if [[ $MODE == sec ]]; then plan; echo "a sec : aucun jeu lance"; exit 0; fi
plan

if [[ -n $POURQUOI ]]; then echo "NOTE parcours V1 en serie : $POURQUOI"; rm -rf "$TMPD"; exec /bin/zsh "${PARCOURS_V1_COPIE:-$SRC}" "$B"; fi

# --- Socle, seul (la création de fichier p-creer sert aux chaînes) ---
typeset -a P T
trap 'tuer $P $SP; echo "ARRET signal : parcours V1 arrete avec ses jeux"; rm -rf "$TMPD"; exit 143' INT TERM
PARCOURS_V1_GROUPES=socle /bin/zsh "$G2" "$B" & SP=$!; wait $SP; S=$?; SP=""
(( S == 2 )) && exit 2   # arrêt disque dans le socle (ligne ARRET déjà écrite)
(( S != 0 )) && S=1

# --- Chaînes : lancées selon l'état du Mac, réévalué toutes les 5 s avant chaque nouvelle chaîne ---
lancer() { local k=$1 t="$TMPD/chaine-$NOMS[$1]" m; m=$(motifs_de "$LISTES[$1]"); : > "$t"
  ( PARCOURS_SANS_SOCLE=1 PARCOURS_V1_GROUPES="$LISTES[k]" PARCOURS_CHAINE_MOTIFS="$m" /bin/zsh "$G2" "$B" > "$t" 2>&1; echo "code=$?" >> "$t" ) &
  P+=$!; }
ATTENTE=({1..$#LISTES}); T0=$SECONDS; ARRET=""; ETAT=""
while :; do
  f=$(df -g / | tail -1 | awk '{print $4}')
  if (( f < PLANCHER )); then ARRET="ARRET disque : $f Go libres pendant les chaines, toutes arretees avec leurs jeux"; tuer $P; break; fi
  vivants=0; for p in $P; do kill -0 $p 2>/dev/null && (( vivants++ )); done
  if (( $#ATTENTE )); then
    if (( f < SEUIL_PARALLELE )); then e="une a la fois ($f Go libres)"; elif nicolas_joue; then e="une a la fois (Nicolas joue)"; else e="toutes ensemble"; fi
    [[ $e != $ETAT ]] && { echo "NOTE chaines V1 a $(( SECONDS - T0 )) s : $e"; ETAT=$e; }
    if [[ $e == toutes* ]]; then for k in $ATTENTE; do lancer $k; done; ATTENTE=()
    elif (( vivants == 0 )); then lancer $ATTENTE[1]; ATTENTE=(${ATTENTE[2,-1]}); fi
  elif (( vivants == 0 )); then break; fi
  sleep 5
done
for p in $P; do wait $p 2>/dev/null; done
DISQUE=0
for k in {1..$#LISTES}; do
  t="$TMPD/chaine-$NOMS[k]"; echo "-- chaine $NOMS[k] : $LISTES[k]"
  [[ -f $t ]] || { echo "ARRET chaine $NOMS[k] : non lancee"; S=1; continue; }
  grep -v '^code=' "$t" 2>/dev/null
  c=$(sed -n 's/^code=//p' "$t" 2>/dev/null | tail -1)
  if [[ -z $c ]]; then echo "ARRET chaine $NOMS[k] : terminee sans code (arretee)"; S=1
  elif [[ $c == 2 ]]; then DISQUE=1
  elif [[ $c == 1 ]]; then S=1
  elif [[ $c != 0 ]]; then echo "ARRET chaine $NOMS[k] : code $c"; S=1; fi
done
[[ -n $ARRET ]] && { echo "$ARRET"; DISQUE=1; }
# Dossiers qu'aucune chaîne n'a reconnus (étape nouvelle ou renommée) : signalés, puis nettoyés avec le reste.
reste=(); for d in $R/p-*(N/) $R/etape-*(N/); do [[ ${d:t} == p-creer ]] || reste+=(${d:t}); done
(( $#reste )) && echo "NOTE dossiers nettoyes en fin de parcours : ${(j: :)reste}"
nettoyer
echo "NOTE chaines V1 : $(( SECONDS - T0 )) s apres le socle"
(( DISQUE )) && exit 2
exit $S
