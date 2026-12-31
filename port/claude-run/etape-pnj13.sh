#!/bin/zsh
# Étape de parcours V1 « pnj13 » : les 13 personnages du vaisseau, scénario 2 (lot C, claude-transfo/personnages.patch.py).
# Usage : etape-pnj13.sh BUILD [DOSSIER_RUN] ; un jeu sous jeton (environ 360 s de jeu). Le vaisseau commence vers l'image DECALAGE (1920).
# Mario est posé devant chaque personnage pendant une fenêtre de 1500 images du vaisseau (reposé toutes les 150 images), A toutes les
# 45 images jusqu'à 1200 images dans la fenêtre, puis rien pendant 300 images pour laisser finir le dialogue. Le pointeur reste sur le bouton
# de gauche des choix (-0.35,0.56) : réponse « non », sans course de Pichan ni achat. À la fin, Mario est reposé au départ et doit sauter.
# Critères par personnage : aucun dialogue laissé ouvert (chaque ouverture suivie d'une fermeture ou d'un choix fait), Mario au sol à un
# moment de la fenêtre (pas figé en l'air). Un dialogue attendu est noté s'il s'ouvre ; un voisin qui parle à sa place est noté.
# Un flux fait d'un seul événement (StarListBoard000) se termine sans message : il compte s'il a été évalué.
# KinopioPostman : sans dialogue à l'init dans le DOL (et absent sous 13 étoiles avec claude-pnj/pnj.patch.py).
B=$1; G="$HOME/Library/Application Support/galaxy2-lab"; R="${2:-$G/claude-pnj}"; cd "$R" || exit 1
E="etape-$B-pnj13"; [ -n "$ANALYSE_SEULE" ] || rm -rf "$E"; O=${DECALAGE:-1920}; W=1500
# nom:préfixe de dialogue attendu:position de Mario (position du personnage, z décalé de 150, y relevé de 50)
P=(
  "StarListBoard:StarListBoard:470,2150,1181"
  "TicoFatStarPiece:TicoFat_:-700,2170,700"
  "LuigiTalkNpc-41:LuigiTalkNpc:150,1760,-1010"
  "LuigiTalkNpc-127:LuigiTalkNpc:-745,1530,-1095"
  "KinopioPostman:KinopioPostman:950,2190,170"
  "BombHeiRed:BombHeiRed:-845,415,-1155"
  "CareTakerHunter-66:CareTakerHunter:-261,-315,-1299"
  "CareTakerHunter-67:CareTakerHunter:-660,-40,-1405"
  "Moc:Moc:1164,366,-826"
  "Pichan:Pichan:1232,1078,1919"
  "TicoShopDice-277:TicoShopDice:98724,112,-73535"
  "TicoShopDice-285:TicoShopDice:97753,112,-73600"
  "KinopioBank:KinopioBank:461,2170,130"
)
N=${#P}; PL=""; A=""
for ((k=1;k<=N;k++)); do d=$((300+(k-1)*W)); pos=${P[$k]##*:}
  for ((i=0;i<=1200;i+=150)); do PL="$PL;$((d+i)):$pos"; done
  for ((i=d+60;i<=d+1200;i+=45)); do (( (i-d) % 150 == 0 )) || A="$A;$((O+i)):A"; done; done
FIN=$((300+N*W)); PL="$PL;$FIN:0,2147,-559"; for ((i=FIN+200;i<=FIN+800;i+=45)); do A="$A;$((O+i)):A"; done; PL=${PL#;}; A=${A#;}
[ -n "$ANALYSE_SEULE" ] || /bin/zsh jeton.sh /bin/zsh run.sh "$E" "$R/build/$B/Petari.app" ${LIMITE:-420} PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU=600 \
  PETARI_V1_VAISSEAU_SCENARIO=2 "PETARI_V1_PLACER=$PL" "PETARI_V1_TOUCHES=$A" "PETARI_V1_POINTEUR=$O:-0.35,0.56" > /dev/null 2>&1
L="$E/stderr.log"; ko=0; ok() { print -r -- "PASS pnj13 $1"; }; ko() { print -r -- "FAIL pnj13 $1"; ko=1; }; note() { print -r -- "NOTE pnj13 $1"; }
T="$E/trace.txt"; awk '/^\[v1-vaisseau\] image=/{split($2,x,"=");img=x[2]+0} /^\[(msg-open|msg-clos|msg-event|v1-banque|v1-pnj|v1-vaisseau)\]/{print img" "$0}' "$L" > "$T"
grep -a -q -E 'last panic|^signal:|message manquant' "$L" && ko "plantage : $(grep -a -m1 -E 'last panic|^signal:|message manquant' "$L" | cut -c1-120)" || ok "aucun plantage"
for ((k=1;k<=N;k++)); do d=$((300+(k-1)*W)); f=$((d+W)); nom=${P[$k]%%:*}; r=${P[$k]#*:}; pre=${r%%:*}
  ouv=$(awk -v a=$d -v b=$f '$1>=a && $1<b && / \[msg-open\]/' "$T" | sed -E 's/.*label=([^ ]*) index=(-?[0-9]+).*/\1:\2/')
  clos=$(awk -v a=$d -v b=$((f+W)) '$1>=a && $1<b && / \[msg-clos\]/' "$T" | wc -l | tr -d ' ')
  # Un choix (exeSlct) se referme sans [msg-clos] : il compte s'il est suivi d'un événement ou d'une autre ouverture du même dialogue.
  slct=$(awk -v a=$d -v b=$((f+W)) '$1>=a && $1<b' "$T" | awk '/\[msg-open\]/{if(o) n++; o=1} /\[msg-clos\]/{o=0} END{print n+0}')
  no=$(print -r -- "$ouv" | grep -c . ); labs=$(print -r -- "$ouv" | cut -d: -f1 | sort -u | tr '\n' ' ')
  sol=$(awk -v a=$d -v b=$f '$1>=a && $1<b && /\[v1-vaisseau\] .* sol=1/' "$T" | wc -l | tr -d ' ')
  ev=$(awk -v a=$d -v b=$f '$1>=a && $1<b && / \[msg-event\] label=/' "$T" | sed -E 's/.*label=([^ ]*).*/\1/' | grep "^$pre" | head -1)
  if [ -n "$ev" ] && ! print -r -- "$ouv" | grep -q "^$pre"; then
    (( clos + slct >= no )) && ok "$nom : flux sans message ($ev, evenement seul) termine sans message, comme dans le DOL${labs:+ ; dialogues voisins fermes : $labs}" || ko "$nom : voisin ($labs) laisse ouvert"
  elif (( no == 0 )); then
    if [ "$nom" = KinopioPostman ]; then ok "$nom : aucun dialogue (DOL : aucun a l'init)"; else note "$nom : aucun dialogue ouvert (pose ou distance a revoir)"; fi
  elif print -r -- "$ouv" | grep -q "^$pre"; then
    (( clos + slct >= no )) && ok "$nom : $no ouvert(s) ($labs), $clos ferme(s), $slct choix" || ko "$nom : $no ouvert(s) ($labs), $clos ferme(s), $slct choix : dialogue laisse ouvert"
  else
    (( clos + slct >= no )) && note "$nom : un voisin parle a sa place ($labs), ferme" || ko "$nom : voisin ($labs) laisse ouvert"
  fi
  (( sol > 0 )) && ok "$nom : Mario au sol dans la fenetre" || note "$nom : Mario jamais au sol dans la fenetre (pose en l'air ou hors du sol)"
done
d=$(awk -v a=$FIN '$1>=a && / \[msg-open\]/' "$T" | wc -l | tr -d ' '); c=$(awk -v a=$FIN '$1>=a && / \[msg-clos\]/' "$T" | wc -l | tr -d ' ')
(( c >= d )) && ok "aucun dialogue laisse ouvert a la fin ($d ouvert(s) apres l'image $FIN, $c ferme(s))" || ko "$d dialogues ouverts apres l'image $FIN, $c fermes"
awk -v a=$((FIN+200)) -v b=$((FIN+900)) '$1>=a && $1<=b && /\[v1-vaisseau\] .*mario=-?[0-9]+,([0-9]+),/' "$T" | sed -E 's/.*mario=-?[0-9]+,([0-9]+),.*/\1/' | awk '$1>2180{f=1} END{exit !f}' && ok "Mario repart : saute au depart a la fin" || ko "Mario ne saute pas a la fin"
last=$(grep -a '\[v1-vaisseau\] image=' "$L" | tail -1 | sed -E 's/.*image=([0-9]+).*/\1/'); (( ${last:-0} >= FIN+900 )) && ok "le jeu avance (image $last)" || ko "le jeu s'arrete a l'image ${last:-?} (attendu $((FIN+900)))"
grep -a '^\[msg-open\] label=' "$L" | sed -E 's/.*label=([^ ]*).*/\1/' | sort | uniq -c > "$E/dialogues.txt"
exit $ko
