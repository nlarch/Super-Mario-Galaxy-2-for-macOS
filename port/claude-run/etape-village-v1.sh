#!/bin/zsh
# etape-village-v1.sh BUILD : V1 étape 9, lot P5 (version 3, 8 novembre au soir : avec MeetKoopaDemoObj et village-2).
# Un jeu : saut au prologue (PETARI_V1_PROLOGUE=600), village 3D (PeachCastleTown3DZone) joué jusqu'à l'anneau
# (SuperSpinDriver 47), lancement, zone de fin SceneChangeArea, niveau 1.
# A toutes les 40 images pendant tout le jeu (PETARI_DIAG_A, comme parcours-koopa.sh) : lettre de la démo d'ouverture et
# pages de texte des démos.
# Chemin de test (images de la scène PeachCastleGalaxy, PETARI_V1_POSER_PROLOGUE) ; mesuré sur k2 (c189 + village-2) :
#   2400 SwitchArea 14 (interrupteur 44) ; 2700 SwitchArea 32 (interrupteur 30) : MeetKoopaDemoObj lance l'assaut, ses
#        5 cristaux (village-2 : cible donnée par les 5 copies du placement) tombent sur le village et se brisent ;
#        l'assaut boucle jusqu'à la démo de Bowser et reprend les cristaux morts (DOL, port-messages) : plus de 5 chutes ;
#   3600 SwitchArea 16 (interrupteur 77) : démo de Bowser (textes StoryBook_MeetKoopa000-005), finie vers l'image 6900 ;
#   7000 SwitchArea 29 (interrupteur 55) : démo RideSpinDriver, l'anneau apparaît (capture comparée à Dolphin e12) ;
#   8500 Mario au centre de l'anneau, secousse simulée (PETARI_DIAG_LANCEUR) ; le vrai code du lanceur l'envoie à SceneChangeArea.
# Limite 450 s de jeu : 420 s mesurées jusqu'au chargement du niveau 1.
# Ne pas ajouter PETARI_DIAG_SPIN_TRACE : sa trace garde le lanceur du village après le changement de scène et plante (v2-village).
# 12 nov., prologue-village (lot P5) : poses 2400 et 2700 remontées au niveau du sol (y 12260 et 12050 ; le sol est vers 12000).
#   Avant : y 11280 et 10977, sous le sol ; Mario tombait hors du monde jusqu'à la pose 3600 et l'étape ne voyait jamais l'attaque.
#   Nouveau critère : Mario au sol dans le village pendant l'attaque (images 2400 à 3600). Version précédente : etape-village-v1.sh.v3.
# FAIL sur plantage ou critère absent. R : dossier de travail (claude-run par défaut ; VILLAGE_R pour une copie).
# Version précédente (sans MeetKoopa, aide PETARI_V1_VILLAGE_CHUTE) : etape-village-v1.sh.v2.
G="$HOME/Library/Application Support/galaxy2-lab"; R="${VILLAGE_R:-$G/claude-run}"; B=$1; E=p5-village; S=0; cd "$R" || exit 1
C="$R/captures"; mkdir -p "$C"; rm -rf "$R/$E"
BIN="$R/build/$B/Petari.app/Contents/MacOS/Petari"
AN=172208,11590,96367
/bin/zsh "$G/claude-run/jeton.sh" /bin/zsh run.sh $E "$R/build/$B/Petari.app" 450 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_V1_PROLOGUE=600 \
  PETARI_DIAG_A=40:30000 \
  "PETARI_V1_POSER_PROLOGUE=2400:164932,12260,100930;2700:165405,12050,102137;3600:173235,10380,103568;7000:173939,10700,95482;8500:$AN;8505:$AN;8510:$AN" \
  PETARI_DIAG_LANCEUR=1 > "$R/$E.out" 2>&1 &
J=$!; T=$SECONDS; P=""
while [ -z "$P" ] && [ $((SECONDS-T)) -lt 3600 ] && kill -0 $J 2>/dev/null; do P=$(/usr/bin/pgrep -f "^$BIN" | head -1); /bin/sleep 1; done
L=$R/$E/stderr.log
# Captures : pendant la démo de l'anneau (images 7150-7600 de la trace), deux captures de fenêtre.
if [ -n "$P" ]; then
  n=0; T0=$SECONDS
  while kill -0 $P 2>/dev/null && [ $n -lt 2 ] && [ $((SECONDS-T0)) -lt 900 ]; do
    I=$(grep -a '\[v1-prologue\] image=' $L 2>/dev/null | tail -1 | sed -E 's/.*image=([0-9]+).*/\1/')
    if [ -n "$I" ] && [ "$I" -ge 7150 ] && [ "$I" -le 7600 ]; then
      W=$("$G/claude-audio/tools/win" $P); [ -n "$W" ] && /usr/sbin/screencapture -x -o -l "$W" "$C/$B-village-anneau-$n.png" && n=$((n+1)); /bin/sleep 3
    fi
    /bin/sleep 0.5
  done
fi
wait $J
ok() { print -r -- "PASS village $1"; }; ko() { print -r -- "FAIL village $1"; S=1; }
[ -s "$L" ] || { ko "jeu non lance"; exit 1; }
grep -a -q -E 'last panic|^signal:' $L && ko "plantage : $(grep -a -m1 -E 'last panic|^signal:' $L | cut -c1-100)" || ok "aucun plantage"
grep -a -q '\[v1\] scene PeachCastleGalaxy demarre' $L && ok "scene du prologue demarree" || ko "scene du prologue non demarree"
if grep -a -q '\[v1-ouverture\] OpeningDemoObj cree' $L; then
  grep -a -q '\[v1-ouverture\] lettre fermee' $L && ok "demo d'ouverture jouee, lettre fermee par A" || ko "demo d'ouverture bloquee (lettre jamais fermee)"
fi
A=""; for t in KoopaAssaultFallObj PeachCastleMeteor PoleTreeA PeachCastlePlanet MeetKoopaDemoObj; do grep -a -q "\[diag-nocreator\] $t" $L && A="$A $t"; done
[ -z "$A" ] && ok "createurs du village presents" || ko "sans createur :$A"
# 5 cristaux exactement : ceux de MeetKoopaDemoObj ; les 5 copies du placement donnent leur cible puis restent mortes.
nm=$(grep -a -c '\[v1-village\] PeachCastleMeteor cree (effet oui)' $L); na=$(grep -a -c '\[v1-village\] PoleTreeA cree, hauteur 800' $L)
nc=$(grep -a -c '\[v1-village\] KoopaAssaultFallObj cree' $L); nd=$(grep -a -c '\[v1-village\] KoopaAssaultFallObj cree par MeetKoopaDemoObj' $L)
nt=$(grep -a -c '\[v1-village\] KoopaAssaultFallObj du placement : cible .* donnee au cristal [0-4] ' $L)
[ "$nm" = 4 ] && [ "$na" = 3 ] && [ "$nc" = 5 ] && [ "$nd" = 5 ] && [ "$nt" = 5 ] && ok "meteores 4 (effet), arbres 3 (800), cristaux 5 (demo), 5 cibles du placement" \
  || ko "objets crees : meteores $nm/4, arbres $na/3, cristaux $nc/5 dont demo $nd/5, cibles $nt/5"
# Chutes : chacune des 5 cibles tombe et se brise au moins une fois, aucune chute en 0,0,0, aucune avant l'assaut.
nz=$(grep -a -c "\[v1-village\] chute d'un cristal vers 0,0,0" $L)
nb=$(grep -a "\[v1-village\] cristal brise en" $L | sort -u | wc -l | tr -d ' ')
nf=$(grep -a "\[v1-village\] chute d'un cristal vers" $L | sort -u | wc -l | tr -d ' ')
av=$(awk '/\[v1-koopa\] assaut du chateau/{exit} /chute d.un cristal/{n++} END{print n+0}' $L)
[ "$nz" = 0 ] && [ "$nf" = 5 ] && [ "$nb" = 5 ] && [ "$av" = 0 ] && ok "5 cibles tombees et brisees ($(grep -a -c "chute d'un cristal" $L) chutes, assaut en boucle), aucune en 0,0,0" \
  || ko "chutes : cibles $nf/5, brisees $nb/5, en 0,0,0 $nz, avant l'assaut $av"
# 12 nov. : entre les poses 2400 et 3600, Mario reste dans le village (y > 11500) et l'assaut démarre avant la démo de Bowser.
ym=$(grep -a '\[v1-prologue\] image=' $L | awk -F'image=' '{split($2,a," "); split($0,m,"mario="); split(m[2],c,","); if(a[1]>2450 && a[1]<3600){if(n==0||c[2]<y)y=c[2]; n++}} END{printf "%d", (n?y:-99999)}')
aa=$(awk '/\[v1-koopa\] demo : Bowser/{exit} /\[v1-koopa\] assaut du chateau/{n++} END{print n+0}' $L)
[ "$ym" -gt 11500 ] && [ "$aa" -ge 1 ] && ok "Mario au sol dans le village pendant l'attaque (y min $ym, assaut $aa fois avant la demo)" || ko "Mario hors du village pendant l'attaque (y min $ym, assaut $aa fois avant la demo)"
M=""; for i in 000 001 002 003 004 005; do grep -a -q "texte de demo StoryBook_MeetKoopa$i" $L || M="$M $i"; done
[ -z "$M" ] && grep -a -q '\[v1-koopa\] demo : Bowser, Peach et Tico' $L && ok "demo de Bowser jouee (textes MeetKoopa 000-005)" || ko "demo de Bowser incomplete (textes absents :$M)"
# 11 nov., prologue-village : les textes doivent vraiment apparaître (animation Appear jouée), pas seulement s'ouvrir dans le journal.
nt=$(grep -a -c '\[v1-texte\] apparu' $L); [ "$nt" -ge 6 ] && ok "textes du livre apparus a l'ecran ($nt)" || ko "textes du livre ouverts mais invisibles ($nt apparus, au moins 6 attendus)"
# Capture prise pendant la démo de l'anneau : la scène doit être dessinée (couleur dominante < 60 %, page-unie.py de claude-v1) ;
# le couple capture Mac / Dolphin e12 est imprimé pour la comparaison à l'œil (PIL n'existe qu'en x86_64 sur ce Mac).
F="$C/$B-village-anneau-0.png"
if [ -s "$F" ]; then
  D=$(arch -arm64 /usr/bin/python3 -I "$G/claude-v1/tools/page-unie.py" "$F" 0.05 0.95 0.1 0.95 | cut -d' ' -f1)
  awk -v d="$D" 'BEGIN{exit !(d<0.6)}' && ok "scene dessinee devant l'anneau (dominante $D ; Dolphin e12 0.19)" || ko "capture devant l'anneau unie ($D)"
  print -r -- "comparaison : $F <-> $G/claude-v1/captures/etapes/e12-anneau-etoile.jpg"
else ko "capture devant l'anneau absente"; fi
grep -a '\[v1-prologue\] image=' $L | awk -F'image=' '{split($2,a," "); if(a[1]>7000 && a[1]<8500 && $0 ~ /demo=1/) d=1; if(d && a[1]>7000 && a[1]<8500 && $0 ~ /demo=0/) f=1} END{exit !f}' \
  && grep -a -q 'ouvert StoryBook_RideSpinDriver002' $L && ok "demo RideSpinDriver jouee jusqu'au bout (textes du livre)" || ko "demo RideSpinDriver absente ou bloquee"
grep -a '\[v1-prologue\] image=' $L | awk -F'image=' '{split($2,a," "); split($0,m,"mario="); split(m[2],c,","); if(a[1]>8510 && c[2]>30000) f=1} END{exit !f}' && ok "Mario pris par l'anneau et lance" || ko "Mario non lance par l'anneau"
grep -a -q "v1-sequence\] fin du prologue : selection d'etoile IslandFleetGalaxy" $L && ok "fin du prologue par SceneChangeArea" || ko "fin du prologue absente"
grep -a -q 'stage=IslandFleetGalaxy' $L && ok "niveau 1 en chargement" || ko "niveau 1 non charge"
mv "$R/$E.out" "$R/$E/" 2>/dev/null
exit $S
