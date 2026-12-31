#!/bin/zsh
# etape-prologue-v1.sh BUILD (copie de claude-v1/tools/etape-prologue.sh, sur claude-run) : V1 étape 9, lot P6. Un jeu : fichier neuf -> prologue (PeachCastleGalaxy 1, drapeau « ouverture
# jouée » posé au début) -> Mario posé dans SceneChangeArea du village -> sélection d'étoile IslandFleetGalaxy -> niveau.
# Le dépôt remplace le chemin du livre et de l'étoile du village, non portés (P2, P4). FAIL sur plantage ou critère absent.
R="$HOME/Library/Application Support/galaxy2-lab/claude-run"; B=$1; E=p6-prologue; S=0; cd "$R"
SK="PETARI_DIAG_SKIP=$(cat skip.txt)"
TC='PETARI_V1_TOUCHES=1500:AB;2400:A;3000:A;3600:A;4200:A;5200:A;6700:A;7200:A'; QC='PETARI_V1_POINTEUR=1900:-0.47,0.3;2700:0.28,0.6;3300:-0.56,-0.39;3900:0.28,0.6;4900:0.515,0.77;6200:0,0.1'
# Démo d'ouverture réelle (prologue-demos, port-messages, 8 novembre) : A toutes les 40 images pendant ~65 s après les menus,
# dépôt à l'image 2400 du prologue (copie de la mise à jour de cap-v1, claude-v1/tools/etape-prologue.sh 10:19).
TD="$TC;7400:A;7440:A;7480:A;7520:A;7560:A;7600:A;7640:A;7680:A;7720:A;7760:A;7800:A;7840:A;7880:A;7920:A;7960:A;8000:A;8040:A;8080:A;8120:A;8160:A;8200:A;8240:A;8280:A;8320:A;8360:A;8400:A;8440:A;8480:A;8520:A;8560:A;8600:A;8640:A;8680:A;8720:A;8760:A;8800:A;8840:A;8880:A;8920:A;8960:A;9000:A;9040:A;9080:A;9120:A;9160:A;9200:A;9240:A;9280:A;9320:A;9360:A;9400:A;9440:A;9480:A;9520:A;9560:A;9600:A;9640:A;9680:A;9720:A;9760:A;9800:A;9840:A;9880:A;9920:A;9960:A;10000:A;10040:A;10080:A;10120:A;10160:A;10200:A;10240:A;10280:A;10320:A;10360:A;10400:A;10440:A;10480:A;10520:A;10560:A;10600:A;10640:A;10680:A;10720:A;10760:A;10800:A;10840:A;10880:A;10920:A;10960:A;11000:A;11040:A;11080:A;11120:A;11160:A;11200:A;11240:A;11280:A;11320:A;11360:A"
rm -rf "$R/$E"; /bin/zsh jeton.sh /bin/zsh run.sh $E "$R/build/$B/Petari.app" 300 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 "$SK" "$TD" "$QC" PETARI_V1_PROLOGUE_REEL=1 'PETARI_V1_POSER_PROLOGUE=2400:173961,49310,98956' PETARI_V1_SCENARIO_AUTO=1 >/dev/null 2>&1
L=$R/$E/stderr.log; ok() { print -r -- "PASS prologue $1"; }; ko() { print -r -- "FAIL prologue $1"; S=1; }
grep -a -q -E 'last panic|^signal:' $L && ko "plantage : $(grep -a -m1 -E 'last panic|^signal:' $L | cut -c1-100)" || ok "aucun plantage"
grep -a -q 'v1-sequence\] ouverture non jouee : prologue' $L && ok "fichier neuf -> prologue" || ko "fichier neuf sans prologue"
grep -a -q '\[v1\] scene PeachCastleGalaxy demarre' $L && ok "scene du prologue demarree" || ko "scene du prologue non demarree"
grep -a -q 'v1-sequence\] ouverture jouee : drapeau pose' $L && ok "drapeau ouverture pose au debut" || ko "drapeau ouverture non pose"
grep -a -q 'v1-sequence\] zone SceneChangeArea creee' $L && ok "zone de fin creee" || ko "zone de fin absente"
grep -a -q "v1-sequence\] fin du prologue : selection d'etoile IslandFleetGalaxy" $L && ok "fin du prologue par SceneChangeArea" || ko "fin du prologue absente"
grep -a -q 'scenario\] choix scenario=1' $L && ok "selection d'etoile, scenario 1" || ko "selection d'etoile absente"
grep -a -E -q 'diag-stat\] tick=[0-9]{4}' $L && ok "niveau 1 atteint, tick $(grep -a 'diag-stat\] tick=' $L | tail -1 | sed -E 's/.*tick=([0-9]+).*/\1/')" || ko "niveau 1 non atteint"
grep -a 'v1-sequence\|\[v1\] scene\|scenario\]' $L > "$R/$B-prologue.log"
exit $S
