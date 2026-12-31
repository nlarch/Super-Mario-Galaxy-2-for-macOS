#!/bin/zsh
# compare-sons-v1.sh BUILD : mêmes trajets (grand bloc de glace, téléporteur, boss) en mode normal puis en V1 (saut direct au niveau),
# son enregistré, pour comparer par identifiant de son. Un jeu à la fois, sous jeton. Dossiers p-cmp-*.
R="$HOME/Library/Application Support/galaxy2-lab/claude-run"; cd "$R"; B=$1
COM=(PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico PETARI_AUDIO_TRACE=1 PETARI_AUDIO_NO_BGM=1)
run() { local e=$1 l=$2; shift 2; rm -rf "$R/$e"; GARDER_AUDIO=1 /bin/zsh jeton.sh /bin/zsh run.sh "$e" "$R/build/$B/Petari.app" $l "$@" >/dev/null 2>&1; echo "$e fait"; }
for m in n v; do
  V=(); [ $m = v ] && V=(PETARI_V1=1 PETARI_V1_SAUT=600)
  run p-cmp-$m-cristal 120 $COM $V PETARI_DIAG_TOUPIE=150 "PETARI_DIAG_TP=900:-25490,-7480,-20340"
  run p-cmp-$m-porteur 160 $COM $V PETARI_DIAG_PORTER=1 "PETARI_DIAG_TP=900:4986,-5900,-22871"
done
