#!/bin/zsh
# Étape V1 « rosetta-banque » (session pnj, 11 novembre) : deux notes de etape-pnj13.sh au vaisseau, scénario 2.
# Usage : etape-rosetta-banque-v1.sh BUILD [DOSSIER_RUN] ; un jeu sous jeton (environ 120 s de jeu). Vaisseau vers l'image DECALAGE (1920).
# 1) TicoFatStarPiece (-792,2248,801) : Rosetta (-776,2124,788) a SW_AWAKE = 1018 dans MarioFaceShipZoneMap (seul objet du
#    vaisseau sur cet interrupteur) : endormie tant qu'il est éteint dans le DOL. Le port la crée active ([diag-sw] awake=1018) :
#    depuis l'ancienne pose (entre les deux), c'est elle qui parlait (p3). Mario posé devant le Luma, côté opposé à Rosetta
#    (-800,2250,950), A toutes les 45 images de 300 à 1500. Critères : le Luma parle (TicoFat_* ouvert et fermé), Rosetta ne
#    parle pas depuis ce côté. Ce critère ne prouve PAS que SW_AWAKE est respecté (Rosetta peut être simplement trop loin) :
#    écart non corrigé, il relève de l'initialisation commune des PNJ (NPCActor, DOL 0x80373840).
# 2) KinopioBank (461,2123,-26) : Mario posé au sol devant le comptoir (461,2125,130), pas 47 unités au-dessus comme dans
#    etape-pnj13.sh (il y restait figé en l'air dès l'ouverture du dialogue). A de 1860 à 3300, pointeur sur le bouton de gauche.
#    Critères : Mario au sol au moins une fois avant le dialogue, dialogues KinopioBank tous refermés, Mario saute ensuite.
B=$1; G="$HOME/Library/Application Support/galaxy2-lab"; R="${2:-$G/claude-dlg3}"; cd "$R" || exit 1
E="etape-$B-rosban"; rm -rf "$E"; O=${DECALAGE:-1920}
PL=""; for ((i=0;i<=1200;i+=150)); do PL="$PL;$((300+i)):-800,2250,950"; done; PL="$PL;1800:461,2125,130;3600:0,2147,-559"; PL=${PL#;}
A=""; for ((i=360;i<=1500;i+=45)); do (( i % 150 == 0 )) || A="$A;$((O+i)):A"; done
for ((i=1980;i<=3300;i+=45)); do A="$A;$((O+i)):A"; done; for ((i=3800;i<=4300;i+=45)); do A="$A;$((O+i)):A"; done; A=${A#;}
/bin/zsh "$G/claude-run/jeton.sh" /bin/zsh run.sh "$E" "$R/build/$B/Petari.app" ${LIMITE:-150} PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico \
  PETARI_V1_VAISSEAU=600 PETARI_V1_VAISSEAU_SCENARIO=2 "PETARI_V1_PLACER=$PL" "PETARI_V1_TOUCHES=$A" "PETARI_V1_POINTEUR=$O:-0.35,0.56" > /dev/null 2>&1
L="$E/stderr.log"; ko=0; ok() { print -r -- "PASS rosban $1"; }; ko() { print -r -- "FAIL rosban $1"; ko=1; }
T="$E/trace.txt"; awk '/^\[v1-vaisseau\] image=/{split($2,x,"=");img=x[2]+0} /^\[(msg-open|msg-clos|msg-event|v1-banque|v1-pnj|v1-vaisseau)\]/{print img" "$0}' "$L" > "$T"
grep -a -q -E 'last panic|^signal:|message manquant' "$L" && ko "plantage : $(grep -a -m1 -E 'last panic|^signal:|message manquant' "$L" | cut -c1-120)" || ok "aucun plantage"
r=$(awk '$1>=300 && $1<1800 && / \[msg-open\] label=Rosetta/' "$T" | wc -l | tr -d ' ')
(( r == 0 )) && ok "Rosetta ne parle pas depuis le cote du Luma (SW_AWAKE 1018 non verifie)" || ko "Rosetta parle $r fois depuis le cote du Luma (DOL : endormie, SW_AWAKE 1018)"
t=$(awk '$1>=300 && $1<1800 && / \[msg-open\] label=TicoFat_/' "$T" | wc -l | tr -d ' '); tc=$(awk '$1>=300 && $1<3300 && / \[msg-clos\] label=TicoFat_/' "$T" | wc -l | tr -d ' ')
(( t > 0 && tc >= 1 )) && ok "TicoFatStarPiece parle ($t ouverture(s), $tc fermeture(s))" || ko "TicoFatStarPiece : $t ouverture(s), $tc fermeture(s)"
s=$(awk '$1>=1800 && $1<3600 && /\[v1-vaisseau\] .*mario=4[0-9][0-9],.* sol=1/' "$T" | wc -l | tr -d ' ')
(( s > 0 )) && ok "banque : Mario au sol devant le comptoir" || ko "banque : Mario jamais au sol"
o=$(awk '$1>=1800 && $1<3600 && / \[msg-open\] label=KinopioBank /' "$T" | grep -v -c 'index=3 '); c=$(awk '$1>=1800 && / \[msg-clos\] label=KinopioBank /' "$T" | wc -l | tr -d ' ')
(( o > 0 && c >= o )) && ok "banque : $o dialogue(s) ouvert(s), $c ferme(s) (choix exclu)" || ko "banque : $o ouvert(s), $c ferme(s)"
awk '$1>=3800 && $1<=4500 && /\[v1-vaisseau\] .*mario=-?[0-9]+,([0-9]+),/' "$T" | sed -E 's/.*mario=-?[0-9]+,([0-9]+),.*/\1/' | awk '$1>2180{f=1} END{exit !f}' && ok "Mario repart : saute au depart" || ko "Mario ne saute pas au depart"
exit $ko
