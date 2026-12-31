#!/bin/zsh
# Étape de parcours V1 8c : boucle vaisseau -> panneau -> carte -> IslandFleetGalaxy -> ScenarioSelect -> niveau -> étoile -> vaisseau,
# deux tours dans une même partie, la sauvegarde copiée et relue après chaque étoile. Usage : etape-boucle.sh BUILD [DOSSIER_BUILDS]
# Un jeu par jeton. Base : v9m ou plus récente, avec boucle.patch.py (panneau réarmé à chaque retour au vaisseau).
# Départ : création d'un fichier (comme l'étape 5), niveau, boss en coups simulés, étoile, vaisseau ; puis deux tours par le panneau.
# Plantage, délai ou critère absent = FAIL.
BASE="$HOME/Library/Application Support/galaxy2-lab"; R="${BOUCLE_RUN:-$BASE/claude-v1/run}"; B=$1; D="${2:-$R/build}"; cd "$R" || exit 1
# 12 nov. (carte-route) : P1 fait rouler le vaisseau jusqu'a IslandFleetGalaxy ; P1 sur place = gros plan ; A = Fly to This Galaxy.
# 11 nov. : la boucle garde un pointeur scripte a l ecran (POINTEUR 6200:0,0.1, sur le vaisseau) ; A vise ce qui est sous le pointeur, d ou P1 (A pointe sur IslandFleetGalaxy).
LA=""; for f in {60..1500..60}; do LA="${LA}${f}:a;"; done  # 11 nov. : A de manette toutes les 60 images de carte, ferment le dialogue de Lubba (premiere ouverture ; fini vers 1140 sur e7) ; ignores ensuite
E="etape-$B-boucle"; rm -rf "$E"; mkdir -p "$E/sauves"
TC='PETARI_V1_TOUCHES=1500:AB;2400:A;3000:A;3600:A;4200:A;5200:A;6700:A;7200:A'
QC='PETARI_V1_POINTEUR=1900:-0.47,0.3;2700:0.28,0.6;3300:-0.56,-0.39;3900:0.28,0.6;4900:0.515,0.77;6200:0,0.1'
/bin/zsh jeton.sh /bin/zsh run.sh "$E" "$D/$B/Petari.app" 1560 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico "$TC" "$QC" \
  PETARI_DIAG_BOSS_AUTO=1 "PETARI_DIAG_TP=400:-14755,-6337,-39110" "PETARI_DIAG_TP_LOOP=4300:-14711,-4993,-40176" \
  PETARI_V1_PANNEAU_TP=600 "PETARI_V1_CARTE=${LA}1700:-0.6,-0.8;1800:P1;1900:P1;1940:A" PETARI_V1_SCENARIO_AUTO=60 > "$E.out" 2>&1 &
J=$!
L="$E/stderr.log"; G="$E/user/NAND/title/00010000/53423445/data/GameData.bin"; vu=0
# Copie de GameData.bin 10 s après chaque sauvegarde annoncée, pour la relire entre les tours.
while kill -0 $J 2>/dev/null; do
  n=$(grep -a -c '\[v1\] sauvegarde de la partie en cours' "$L" 2>/dev/null); n=${n:-0}
  if (( n > vu )); then /bin/sleep 10; vu=$n; [ -s "$G" ] && cp "$G" "$E/sauves/apres-etoile-$vu.bin"; fi
  /bin/sleep 2
done
ko=0; ok() { print -r -- "PASS boucle $1"; }; ko() { print -r -- "FAIL boucle $1"; ko=1; }
c() { local n; n=$(grep -a -c "$1" "$L" 2>/dev/null); print -r -- "${n:-0}"; }
grep -a -q -E 'last panic|^signal:' "$L" && ko "plantage : $(grep -a -m1 -E 'last panic|^signal:' "$L" | cut -c1-120)" || ok "aucun plantage"
(( $(c 'milestone\] PowerStar.Get') >= 3 )) && ok "trois etoiles prises (depart + deux tours)" || ko "etoiles prises : $(c 'milestone\] PowerStar.Get') sur 3"
(( $(c '\[v1\] sauvegarde de la partie en cours') >= 3 )) && ok "trois sauvegardes" || ko "sauvegardes : $(c '\[v1\] sauvegarde de la partie en cours') sur 3"
(( $(c '\[v1\] scene MarioFaceShipGalaxy demarre') >= 3 )) && ok "trois arrivees au vaisseau" || ko "arrivees au vaisseau : $(c '\[v1\] scene MarioFaceShipGalaxy demarre') sur 3"
S=$(grep -a -A1 '\[v1\] scene MarioFaceShipGalaxy demarre' "$L" | grep -a -o 'scenario [0-9]' | tr '\n' ' ')
print -r -- "$S" | grep -q 'scenario 2' && ok "vaisseau en scenario 2 apres une etoile ($S)" || ko "jamais en scenario 2 ($S)"
(( $(c '\[v1-panneau\] demo vers la carte') >= 2 )) && ok "panneau pris deux fois" || ko "panneau pris $(c '\[v1-panneau\] demo vers la carte') fois sur 2"
(( $(c '\[v1-carte\] galaxie choisie IslandFleetGalaxy') >= 2 )) && ok "IslandFleetGalaxy choisie deux fois" || ko "IslandFleetGalaxy choisie $(c '\[v1-carte\] galaxie choisie IslandFleetGalaxy') fois sur 2"
(( $(c '\[scenario\] init reprise, scenario=1') >= 3 )) && ok "ScenarioSelect puis scenario 1, trois fois" || ko "ScenarioSelect : $(c '\[scenario\] init reprise, scenario=1') sur 3"
# Sauvegarde relue : chaque copie a l'étoile d'IslandFleetGalaxy scénario 1 (verifier.py, comme l'étape 5).
for f in "$E"/sauves/apres-etoile-*.bin(N); do
  if arch -arm64 /usr/bin/python3 -I "$BASE/claude-sauve/tools/verifier.py" etoile "$f" user1 IslandFleetGalaxy 1 >/dev/null 2>&1; then ok "sauvegarde relue : ${f:t} a l'etoile"; else ko "sauvegarde relue : ${f:t} sans l'etoile"; fi
done
F=("$E"/sauves/*.bin(N)); (( ${#F} >= 3 )) && ok "trois copies de GameData.bin" || ko "copies de GameData.bin : ${#F} sur 3"
rm -f "$E/audio.raw"; rm -rf "$E/cache"
exit $ko
