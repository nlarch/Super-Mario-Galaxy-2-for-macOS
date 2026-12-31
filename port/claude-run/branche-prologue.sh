#!/bin/zsh
# branche-prologue.sh LANCEUR GROUPES_V1 (10 novembre, intégration, demande du pilotage) : appelé par publier-rapide.sh après
# « PUBLIÉ ». Ajoute PETARI_V1_PROLOGUE_REEL=1 à jouer-v1.command (fichier neuf -> vrai prologue) seulement si le groupe
# prologue du parcours V1 a été joué dans cette publication : publier-rapide.sh n'arrive ici que si tout est PASS, et
# etape-prologue-v1.sh joue lui-même avec PETARI_V1_PROLOGUE_REEL=1. Ne retire jamais le réglage. Idempotent.
L=$1; G=$2
grep -q 'PETARI_V1_PROLOGUE_REEL=1' "$L" && { echo "prologue réel : déjà branché dans ${L:t}"; exit 0; }
[[ $G == COMPLET || " $G " == *" prologue "* ]] || { echo "prologue réel : groupe prologue non joué, ${L:t} inchangé"; exit 0; }
grep -q '^  PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 ' "$L" || { echo "prologue réel : ligne des réglages introuvable dans ${L:t}, inchangé"; exit 1; }
/usr/bin/sed -i '' 's#^  PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 #  PETARI_V1=1 PETARI_V1_PROLOGUE_REEL=1 PETARI_DIAG_PLACEMENT=1 #' "$L"
grep -q 'PETARI_V1_PROLOGUE_REEL=1' "$L" && echo "prologue réel : branché dans ${L:t} (groupe prologue PASS)" || { echo "prologue réel : échec du branchement"; exit 1; }
