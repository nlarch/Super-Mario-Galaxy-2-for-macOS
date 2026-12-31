#!/bin/zsh
# parcours-lanceur.sh BUILD [DOSSIER_RUN] : lot P4, démo « スピンドライバ初出 » (lecteur de prologue-demos.patch.py ;
# chaîne complète avec prologue-koopa et le village de prologue-village). Un jeu sous jeton : saut au prologue, A toutes les 40 images ; Mario posé (PETARI_V1_DEMO_POSER) dans la
# SwitchArea du bébé Tico (interrupteur 0, image 3000), puis au village : SwitchArea 14 (44, image 7000), 32 (30, 7300),
# 16 (77, démo de Bowser, 8200), puis 29 (55, démo du lanceur, 11000).
# Critères (traces), après le dépôt sur l'interrupteur 55 (image 11000) : textes StoryBook_RideSpinDriver000 à 003, apparition
# de la spin driver (action 1), au moins 8 actions de démo, démo terminée, aucun plantage. Écart connu : « デモ用ベビチコ » non créée.
# Non vérifiés ici : l'image (Dolphin), l'attente du joueur (WaitUserInputFlag), la position de Mario après la démo.
B=$1; G="$HOME/Library/Application Support/galaxy2-lab"; R="${2:-$G/claude-run}"; L=${LIMITE:-380}; D=p-lanceur
cd "$R" || exit 1
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "FAIL koopa : $libre Go libres"; exit 1; }
[ -x "build/$B/Petari.app/Contents/MacOS/Petari" ] || { echo "FAIL koopa : build $B absent"; exit 1; }
rm -rf "$D"
/bin/zsh jeton.sh /bin/zsh run.sh "$D" "$R/build/$B/Petari.app" $L PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_V1_PROLOGUE=600 PETARI_DIAG_A=40:30000 \
  "PETARI_V1_DEMO_POSER=3000:21999,-1400,99640;7000:165035,11280,100997;7300:165405,10977,102137;8200:173235,10380,103568;11000:173940,10600,95483" > /dev/null 2>&1
F="$R/$D/stderr.log"; M=""
[ -s "$F" ] || { echo "FAIL koopa : jeu non lance"; exit 1; }
grep -aqE '^signal:|last panic' "$F" && M="plantage: $(grep -aE -m1 '^signal:|last panic' "$F" | cut -c1-110)"
k=$(grep -an 'aide : Mario pose en 173940' "$F" | head -1 | cut -d: -f1); [ -n "$k" ] || { echo "FAIL lanceur : Mario non pose sur l'interrupteur 55"; exit 1; }
A=$(tail -n +"$k" "$F")
for i in 000 001 002 003; do echo "$A" | grep -aq "texte de demo StoryBook_RideSpinDriver$i" || M="$M texte RideSpinDriver$i absent"; done
echo "$A" | grep -aq '\[v1-demo\] action 1 sur .*(partie' || M="$M aucune apparition (spin driver)"
n=$(echo "$A" | grep -ac '\[v1-demo\] action'); [ "$n" -ge 8 ] || M="$M actions de demo $n/8"
echo "$A" | grep -a '\[v1-prologue\] image' | tail -1 | grep -q 'demo=0' || M="$M demo encore active a la fin"
if [ -z "$M" ]; then echo "PASS lanceur (textes RideSpinDriver000-003, $n actions, fin de demo ; journal $F)"; else echo "FAIL lanceur :$M"; exit 1; fi
