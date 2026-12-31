#!/bin/zsh
# etape-passage-v1.sh BUILD [DOSSIER_RUN] : prologue, fin de la rencontre du Luma et passage du livre au village
# (claude-transfo/prologue-attente.patch.py, 10 novembre 2026). Un jeu sous jeton, saut au prologue, A toutes les 40 images.
#  - image 3000 du prologue : Mario posé dans la SwitchArea du bébé Tico (PETARI_V1_DEMO_POSER) -> démo ベビチコ出会い ;
#    sa dernière partie porte un texte du livre : la démo se met en pause et attend le livre (DOL 0x80137A70) ; A valide le
#    texte, le livre tourne la page (TurnPageCharge), puis la démo finit (0x80137860).
#  - image 6000 : Mario posé sur la page 2 après la pente et la 3e cage (27000), stick à droite (PETARI_V1_STICK) : zone de
#    passage 25 (point 002, derrière le mur de fin de page), puis zone de passage 1 (argument 0 = 1) -> « 絵本移動ポイント001 »
#    de PeachCastleTown3DZone = arrivée du village 164845,12201,100978.
# Pas de trajet automatique dans la pente : la pente et la marche se jouent à la main (Nicolas, partie-prologue-20261110-004602).
# Le village jusqu'au niveau 1 : étape village de prologue-village (etape-village-v1.sh).
# FAIL sur plantage ou critère absent ; « jeu interrompu » si le jeu s'arrête avant le passage sans plantage.
B=$1; G="$HOME/Library/Application Support/galaxy2-lab"; R="${2:-$G/claude-run}"; L=${LIMITE:-240}; D=p-passage
cd "$R" || exit 1
libre=$(df -g / | tail -1 | awk '{print $4}'); [ "$libre" -lt 25 ] && { echo "FAIL passage : $libre Go libres"; exit 1; }
[ -x "build/$B/Petari.app/Contents/MacOS/Petari" ] || { echo "FAIL passage : build $B absent"; exit 1; }
rm -rf "$D"
/bin/zsh jeton.sh /bin/zsh run.sh "$D" "$R/build/$B/Petari.app" $L PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_V1_PROLOGUE=600 \
  PETARI_DIAG_A=40:60000 "PETARI_V1_DEMO_POSER=3000:21999,-1400,99640;6000:27000,-200,99640" "PETARI_V1_STICK=7300:1,0" > /dev/null 2>&1
F="$R/$D/stderr.log"; M=""
[ -s "$F" ] || { echo "FAIL passage : jeu non lance"; exit 1; }
if grep -aqE '^signal:|last panic' "$F"; then M="plantage: $(grep -aE -m1 '^signal:|last panic' "$F" | cut -c1-110)"
elif ! grep -aq '\[v1-livre\] Mario au point 1 : 16' "$F"; then
  der=$(grep -a '\[v1-prologue\] image=' "$F" | tail -1 | sed -E 's/.*image=([0-9]+).*/\1/')
  [ -n "$der" ] && [ "$der" -lt 6500 ] && { echo "FAIL passage : jeu interrompu a l'image $der du prologue (a relancer ; journal $F)"; exit 1; }
fi
for i in 000 001 002 003; do grep -aq "texte de demo StoryBook_MeetTicoBaby$i" "$F" || M="$M texte MeetTicoBaby$i absent"; done
grep -aq '\[v1-attente\] MeetTicoBaby : fin du temps' "$F" || M="$M pause de fin de demo absente"
grep -aq '\[v1-livre\] demo : texte valide' "$F" || M="$M texte final non valide par A"
grep -aq '\[v1-attente\] MeetTicoBaby : livre occupe' "$F" || M="$M livre jamais occupe"
grep -aq '\[v1-livre\] page tournee par la demo : TurnPageCharge' "$F" || M="$M page de la demo non tournee"
grep -aq '\[v1-attente\] MeetTicoBaby : livre libre, fin de la demo' "$F" || M="$M demo du Luma jamais finie"
grep -aq '\[v1-livre\] Mario au point 2 : ' "$F" || M="$M zone de passage 25 (point 2) non prise"
grep -aq '\[v1-livre\] Mario au point 1 : 16' "$F" || M="$M passage au village (point 1) absent"
grep -a '\[v1-prologue\] image=' "$F" | awk -F'mario=' '{split($2,c,","); if(c[1]>160000) f=1} END{exit !f}' || M="$M Mario jamais au village"
if [ -z "$M" ]; then echo "PASS passage (Luma : pause, texte valide, page tournee, fin ; zones 25 puis 1 ; Mario au village ; journal $F)"; else echo "FAIL passage :$M"; exit 1; fi
