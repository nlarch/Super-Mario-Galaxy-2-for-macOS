#!/bin/zsh
# Étape de parcours V1 7 : carte WorldMap01Galaxy. Usage : etape-carte.sh BUILD [DOSSIER_BUILDS]
# 11 nov. (carte-entrees) : Lubba parle a la premiere ouverture, les A de manette (IMAGE:a) le font taire, puis les entrees
# d'origine decalees de 1500 images ; le vaisseau demande deux A (zoom puis To Starship Mario).
# 12 nov. (carte-route) : le stick fait rouler le vaisseau jusqu'a IslandFleetGalaxy (Dolphin ref/h6) ; A = gros plan, A = Fly to This Galaxy.
# Trois jeux en série par jeton, entrées de carte simulées (PETARI_V1_CARTE, en images de carte) :
#  galaxie : vers IslandFleetGalaxy, A -> ScenarioSelect -> niveau ; ferme : vers YosshiHomeGalaxy, refusée ; vaisseau : A au départ -> vaisseau.
BASE="$HOME/Library/Application Support/galaxy2-lab"; R="${CARTE_RUN:-$BASE/claude-v1/run}"; B=$1; D="${2:-$R/build}"; cd "$R" || exit 1
ENVS=(PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU=600 PETARI_V1_PANNEAU_TP=600)
LA=""; for f in {60..1500..60}; do LA="${LA}${f}:a;"; done  # 11 nov. : A de manette toutes les 60 images de carte, ferment le dialogue de Lubba (premiere ouverture ; fini vers 1140 sur e7) ; ignores ensuite
# 12 nov. : jeu ferme porte a 190 s comme le jeu galaxie (sur c208 charge, 130 s s arretaient a l image de carte 660, avant le stick).
E1="etape-$B-carte-galaxie"; E2="etape-$B-carte-fermee"; E3="etape-$B-carte-vaisseau"; rm -rf "$E1" "$E2" "$E3"
/bin/zsh jeton.sh /bin/zsh run.sh "$E1" "$D/$B/Petari.app" 190 $ENVS "PETARI_V1_CARTE=${LA}1700:-0.6,-0.8;1800:A;1840:A" PETARI_V1_SCENARIO_AUTO=60 > /dev/null 2>&1
/bin/zsh jeton.sh /bin/zsh run.sh "$E2" "$D/$B/Petari.app" 190 $ENVS "PETARI_V1_CARTE=${LA}1700:1,0;1800:A" > /dev/null 2>&1
/bin/zsh jeton.sh /bin/zsh run.sh "$E3" "$D/$B/Petari.app" 140 $ENVS "PETARI_V1_CARTE=${LA}1800:A;1840:A" > /dev/null 2>&1
ko=0; ok() { print -r -- "PASS carte $1"; }; ko() { print -r -- "FAIL carte $1"; ko=1; }
for e in $E1 $E2 $E3; do grep -a -q -E 'last panic|^signal:' "$e/stderr.log" && ko "plantage $e : $(grep -a -m1 -E 'last panic|^signal:' "$e/stderr.log" | cut -c1-100)"; done
(( ko )) || ok "aucun plantage"
grep -a -q '\[v1-carte\] galaxies ouvertes lues dans .*disc/galaxies-v1.txt' "$E1/stderr.log" && ok "galaxies-v1.txt lu" || ko "galaxies-v1.txt non lu"
grep -a -q '\[v1-carte\] galaxie YosshiHomeGalaxy point=2 fermee' "$E1/stderr.log" && grep -a -q '\[v1-carte\] galaxie IslandFleetGalaxy point=1 ouverte' "$E1/stderr.log" && ok "IslandFleetGalaxy ouverte, YosshiHomeGalaxy fermee" || ko "etats des galaxies"
grep -a -q '\[v1-carte\] curseur point=1 IslandFleetGalaxy' "$E1/stderr.log" && ok "curseur sur IslandFleetGalaxy" || ko "curseur non deplace"
grep -a -q '\[v1-carte\] galaxie choisie IslandFleetGalaxy' "$E1/stderr.log" && ok "IslandFleetGalaxy choisie" || ko "choix absent"
# 12 nov. : trajet visible (DOL 0x804F7920) : depart, au moins 20 images de route, positions qui avancent, arrivee, puis zoom, puis choix.
L1="$E1/stderr.log"
d=$(grep -a -m1 -o 'troncon 1/1 vers le point 1 IslandFleetGalaxy (image de carte [0-9]*' "$L1" | grep -o '[0-9]*$'); a=$(grep -a -m1 -o 'curseur point=1 IslandFleetGalaxy (arrivee du vaisseau, image de carte [0-9]*' "$L1" | grep -o '[0-9]*$')
[ -n "$d" ] && [ -n "$a" ] && (( a - d >= 20 && a - d <= 40 )) && ok "le vaisseau roule jusqu'a IslandFleetGalaxy ($(( a - d )) images, depart $d, arrivee $a)" || ko "trajet absent ou instantane (depart '$d', arrivee '$a')"
np=$(grep -a -c '\[v1-carte\] vaisseau image ' "$L1"); x0=$(grep -a -m1 '\[v1-carte\] vaisseau image 0 :' "$L1" | sed 's/.*: \([-0-9]*\),.*/\1/'); x1=$(grep -a '\[v1-carte\] vaisseau image ' "$L1" | tail -1 | sed 's/.*: \([-0-9]*\),.*/\1/')
(( np >= 20 )) && [ -n "$x0" ] && [ -n "$x1" ] && [ "$x0" != "$x1" ] && ok "positions du vaisseau image par image ($np, x de $x0 a $x1)" || ko "positions du trajet absentes ($np)"
awk '/curseur point=1 IslandFleetGalaxy \(arrivee/{a=NR} /galaxie IslandFleetGalaxy visee : zoom/{if(a)z=NR} /galaxie choisie IslandFleetGalaxy/{if(z)c=NR} END{exit !(a&&z&&c)}' "$L1" && ok "arrivee, puis gros plan, puis Fly to This Galaxy (Dolphin ref/h6 m-*, a-*)" || ko "ordre arrivee / zoom / choix"
grep -a -q '\[scenario\] apparition' "$E1/stderr.log" && grep -a -q '\[scenario\] init reprise, scenario=1' "$E1/stderr.log" && ok "ScenarioSelect puis scenario 1" || ko "ScenarioSelect absent"
awk '/\[scenario\] init reprise/{r=1} r&&/\[diag-stat\] tick=600 /{f=1} END{exit !f}' "$E1/stderr.log" && ok "niveau atteint, tick 600" || ko "niveau non atteint"
grep -a -q '\[v1-carte\] route fermee vers le point 2 YosshiHomeGalaxy' "$E2/stderr.log" && ok "route vers YosshiHomeGalaxy refusee" || ko "route fermee non refusee"
grep -a -q -E '\[v1-carte\] (curseur point=2|galaxie choisie YosshiHomeGalaxy)' "$E2/stderr.log" && ko "YosshiHomeGalaxy atteinte" || ok "YosshiHomeGalaxy jamais atteinte"
grep -a -q '\[v1-carte\] To Starship Mario' "$E3/stderr.log" && grep -a -q '\[v1\] retour de la carte au vaisseau' "$E3/stderr.log" && ok "To Starship Mario demande le vaisseau" || ko "retour absent"
awk '/retour de la carte au vaisseau/{r=1} r&&/\[v1\] scene MarioFaceShipGalaxy demarre/{f=1} END{exit !f}' "$E3/stderr.log" && ok "vaisseau redemarre" || ko "vaisseau non redemarre"
exit $ko
