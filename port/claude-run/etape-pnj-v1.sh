#!/bin/zsh
# Étape de parcours V1 « pnj » : KinopioPostman et KinopioBank au vaisseau, scénario 2 (claude-pnj/pnj.patch.py).
# Usage : etape-pnj-v1.sh BUILD [DOSSIER_RUN] ; un jeu sous jeton. Le vaisseau commence vers l'image DECALAGE (1920) depuis le lancement.
# Images du vaisseau :
#   300-1500  Mario posé à la place du facteur (950,2190,170, reposé toutes les 150 images), A toutes les 45 images.
#             DOL : sous 13 étoiles le facteur est retiré (makeActorDead, 0x8034F600) ; aucun dialogue, Mario doit rester libre.
#   1800      Mario posé devant la banque (461,2170,130) ; A toutes les 45 images jusqu'à 3300 ; pointeur sur le bouton de droite
#             du choix dépôt/retrait (0.35,0.56), comme dans le jeu (pointeur puis A).
#   4200      Mario reposé au départ (0,2147,-559) ; A toutes les 45 images de 4400 à 5000 : il doit sauter (repart sans gel).
# Critères : aucun plantage ; facteur absent, aucun dialogue ouvert près de lui, Mario au sol à un moment près de lui ;
# chaque dialogue KinopioBank ouvert est refermé (le choix, index 3, se referme sans ligne [msg-clos] : la suite du flux le prouve) ;
# dernier dialogue de la banque (index 5 à 11) fermé ; plus aucun dialogue ouvert après 4200 ; Mario saute au départ ; le jeu avance
# jusqu'à l'image 5400 du vaisseau.
B=$1; G="$HOME/Library/Application Support/galaxy2-lab"; R="${2:-$G/claude-pnj}"; cd "$R" || exit 1
E="etape-$B-pnjv1"; rm -rf "$E"; O=${DECALAGE:-1920}
PL=""; for ((i=0;i<=1200;i+=150)); do PL="$PL;$((300+i)):950,2190,170"; done; PL="$PL;1800:461,2170,130;4200:0,2147,-559"; PL=${PL#;}
A=""; for ((i=360;i<=1500;i+=45)); do (( i % 150 == 0 )) || A="$A;$((O+i)):A"; done
for ((i=1860;i<=3300;i+=45)); do A="$A;$((O+i)):A"; done
for ((i=4400;i<=5000;i+=45)); do A="$A;$((O+i)):A"; done; A=${A#;}
/bin/zsh jeton.sh /bin/zsh run.sh "$E" "$R/build/$B/Petari.app" ${LIMITE:-150} PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU=600 \
  PETARI_V1_VAISSEAU_SCENARIO=2 "PETARI_V1_PLACER=$PL" "PETARI_V1_TOUCHES=$A" "PETARI_V1_POINTEUR=$((O+1800)):0.35,0.56" > /dev/null 2>&1
L="$E/stderr.log"; ko=0; ok() { print -r -- "PASS pnj $1"; }; ko() { print -r -- "FAIL pnj $1"; ko=1; }
# Image du vaisseau devant chaque ligne (d'après la trace [v1-vaisseau] image=N, toutes les 120 images).
T="$E/trace.txt"; awk '/^\[v1-vaisseau\] image=/{split($2,x,"=");img=x[2]+0} /^\[(msg-open|msg-clos|msg-event|v1-banque|v1-pnj|v1-vaisseau)\]/{print img" "$0}' "$L" > "$T"
grep -a -q -E 'last panic|^signal:|message manquant' "$L" && ko "plantage : $(grep -a -m1 -E 'last panic|^signal:|message manquant' "$L" | cut -c1-120)" || ok "aucun plantage"
grep -a -q '\[v1-pnj\] KinopioPostman absent : ' "$L" && ok "facteur absent comme dans le DOL ($(grep -a -m1 '\[v1-pnj\] KinopioPostman absent' "$L" | sed -E 's/.*absent : ([0-9]+ etoiles).*/\1/'))" || ko "facteur present ou non trace"
f=$(awk '$1>=300 && $1<1800 && / \[msg-open\]/' "$T" | wc -l | tr -d ' '); (( f == 0 )) && ok "aucun dialogue pres du facteur" || ko "$f dialogues ouverts pres du facteur"
awk '$1>=300 && $1<1800 && /\[v1-vaisseau\] .*mario=9[0-9][0-9],.* sol=1/' "$T" | grep -q . && ok "Mario libre a la place du facteur (au sol entre deux sauts)" || ko "Mario jamais au sol pres du facteur"
nb_o=$(awk '$1>=1800 && $1<4200' "$T" | grep -c '\[msg-open\] label=KinopioBank ' ); nb_c=$(awk '$1>=1800' "$T" | grep -c '\[msg-clos\] label=KinopioBank ')
nb_q=$(awk '$1>=1800 && $1<4200' "$T" | grep -c '\[msg-open\] label=KinopioBank index=3 ')
(( nb_o > 0 && nb_o - nb_q == nb_c )) && ok "banque : $nb_o dialogues ouverts, $nb_c fermes + $nb_q choix" || ko "banque : $nb_o ouverts, $nb_c fermes, $nb_q choix"
awk '/\[msg-open\] label=KinopioBank index=3 /{f=1} f && /\[msg-event\] label=KinopioBank type=1 arg=1|\[msg-open\] label=KinopioBank index=4 /{print; exit}' "$T" | grep -q . && ok "banque : choix depot/retrait fait au pointeur, flux repris" || ko "banque : reste sur le choix"
grep -a -q '\[v1-banque\] evenement 0 : depot 100' "$L" && ok "banque : depot de 100 a la premiere visite (DOL 0x8034ECF0, valeur provisoire)" || ko "banque : depot de premiere visite absent"
fin=$(grep -a -E '^\[msg-clos\] label=KinopioBank index=([5-9]|1[01]) ' "$L" | head -1 | sed -E 's/.*index=([0-9]+).*/\1/'); [ -n "$fin" ] && ok "banque : dernier message (index $fin) ferme" || ko "banque : aucun message de fin (5 a 11) ferme"
d=$(awk '$1>=4200 && / \[msg-open\]/' "$T" | wc -l | tr -d ' '); (( d == 0 )) && ok "aucun dialogue ouvert apres la banque" || ko "$d dialogues ouverts apres la banque"
awk '$1>=4400 && $1<=5100 && /\[v1-vaisseau\] .*mario=-?[0-9]+,([0-9]+),/' "$T" | sed -E 's/.*mario=-?[0-9]+,([0-9]+),.*/\1/' | awk '$1>2180{f=1} END{exit !f}' && ok "Mario repart : saute au depart apres la banque" || ko "Mario ne saute pas apres la banque"
last=$(grep -a '\[v1-vaisseau\] image=' "$L" | tail -1 | sed -E 's/.*image=([0-9]+).*/\1/'); (( ${last:-0} >= 5400 )) && ok "le jeu avance (image $last du vaisseau)" || ko "le jeu s'arrete a l'image ${last:-?}"
exit $ko
