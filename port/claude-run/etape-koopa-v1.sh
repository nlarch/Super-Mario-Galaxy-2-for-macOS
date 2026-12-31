#!/bin/zsh
# parcours-koopa.sh BUILD [DOSSIER_RUN] : lot P4, démo « ピーチ誘拐 » (claude-transfo/prologue-koopa.patch.py, avec le village de
# prologue-village). Un jeu sous jeton : saut au prologue, A toutes les 40 images ; Mario posé (PETARI_V1_DEMO_POSER) dans la
# SwitchArea du bébé Tico (interrupteur 0, image 3000), puis au village : SwitchArea 14 (44, image 7000), 32 (30, 7300),
# 16 (77, démo, 8200).
# Critères (traces) : MeetKoopaDemoObj créé, assaut lancé, au moins 3 cristaux tombés, démo démarrée (action 4), textes
# StoryBook_MeetKoopa000 à 005 ouverts, objet tué en fin (action 2), démo terminée (demo=0 ensuite), aucun plantage.
# Version b (8 nov., c190) : si le jeu s'arrête avant le dépôt de l'image 8200 (jeu suspendu ou arrêté de l'extérieur), le verdict
# le dit (« jeu interrompu ») au lieu de lister les critères de la démo.
# Non vérifiés ici : l'image (Dolphin), l'attente du joueur (WaitUserInputFlag), la position de Mario après la démo.
B=$1; G="$HOME/Library/Application Support/galaxy2-lab"; R="${2:-$G/claude-run}"; L=${LIMITE:-300}; D=p-koopa
cd "$R" || exit 1
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "FAIL koopa : $libre Go libres"; exit 1; }
[ -x "build/$B/Petari.app/Contents/MacOS/Petari" ] || { echo "FAIL koopa : build $B absent"; exit 1; }
rm -rf "$D"
/bin/zsh jeton.sh /bin/zsh run.sh "$D" "$R/build/$B/Petari.app" $L PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_V1_PROLOGUE=600 PETARI_DIAG_A=40:30000 \
  "PETARI_V1_DEMO_POSER=3000:21999,-1400,99640;7000:165035,11280,100997;7300:165405,10977,102137;8200:173235,10380,103568" > /dev/null 2>&1
F="$R/$D/stderr.log"; M=""
[ -s "$F" ] || { echo "FAIL koopa : jeu non lance"; exit 1; }
der=$(grep -a '\[v1-prologue\] image=' "$F" | tail -1 | sed -E 's/.*image=([0-9]+).*/\1/')
if [ -z "$der" ] || [ "$der" -lt 8300 ]; then grep -aqE '^signal:|last panic' "$F" || { echo "FAIL koopa : jeu interrompu a l'image ${der:-0} du prologue, avant le depot de l'image 8200 (a relancer ; journal $F)"; exit 1; }; fi
grep -aqE '^signal:|last panic' "$F" && M="plantage: $(grep -aE -m1 '^signal:|last panic' "$F" | cut -c1-110)"
grep -aq '\[v1-koopa\] MeetKoopaDemoObj cree' "$F" || M="$M objet non cree"
grep -aq '\[v1-koopa\] assaut du chateau' "$F" || M="$M assaut absent"
n=$(grep -ac '\[v1-koopa\] cristal .* tombe' "$F"); [ "$n" -ge 3 ] || M="$M cristaux tombes $n/3"
grep -aq '\[v1-koopa\] demo : Bowser, Peach et Tico' "$F" || M="$M demo non demarree"
for i in 000 001 002 003 004 005; do grep -aq "texte de demo StoryBook_MeetKoopa$i" "$F" || M="$M texte MeetKoopa$i absent"; done
fin=$(grep -an '\[v1-demo\] action 2 sur' "$F" | tail -1 | cut -d: -f1); [ -n "$fin" ] || M="$M fin de demo absente"
[ -n "$fin" ] && { tail -n +"$fin" "$F" | grep -a '\[v1-prologue\] image' | tail -1 | grep -q 'demo=0' || M="$M demo encore active a la fin"; }
if [ -z "$M" ]; then echo "PASS koopa (assaut, $n cristaux, textes 000-005, fin de demo ; journal $F)"; else echo "FAIL koopa :$M"; exit 1; fi
