#!/bin/zsh
# Publie un build dans le lanceur seulement si le parcours est entièrement PASS.
# Usage : publier.sh BUILD
# - Une seule publication à la fois (verrou claude-run/.publier.lock, pid vérifié) ; un second appel attend sa fin puis reprend.
# - Refus si BUILD est plus ancien que le build déjà dans le lanceur (comparaison des numéros cNNN), au départ et juste avant l'écriture.
# - Lance parcours.sh BUILD (en série). Si tout est PASS, remplace UNIQUEMENT le nom du build dans jouer-niveau-diagnostic.command
#   (la chaîne build/cNNN/Petari.app) ; le reste du lanceur n'est pas touché. FAIL ou NON TESTÉ bloque la publication.
BASE="$HOME/Library/Application Support/galaxy2-lab"; RUN="$BASE/claude-run"
LANCEUR="/Users/nico/Documents/Github/galaxy2-lab/jouer-niveau-diagnostic.command"
VERROU="$RUN/.publier.lock"
BUILD="$1"; [ -n "$BUILD" ] || { echo "usage : publier.sh BUILD" >&2; exit 2; }
[[ "$BUILD" == c<-> ]] || { echo "BUILD doit être de la forme cNNN : $BUILD" >&2; exit 2; }
# Le minuteur de place de jeu doit marcher avant tout parcours (un jeton orphelin a bloqué c171 le 3 novembre).
/bin/zsh "$RUN/test_parcours_jeton.sh" "$BUILD" || { echo "test_parcours_jeton.sh en échec : publication refusée" >&2; exit 1; }
# Sons des objets placés et générés (pièces, Star Bits, éclat de glace), étape livrée par la session audio le 4 novembre.
/bin/zsh "$BASE/claude-audio/etape-sons.sh" "$BUILD" || { echo "etape-sons.sh en échec : publication refusée" >&2; exit 1; }
# Fenêtre d'information du premier 1-Up (« valider avec A »), étape livrée par claude-transfo le 4 novembre au soir.
/bin/zsh "$BASE/claude-transfo/tools/parcours-information.sh" "$BUILD" "$RUN" || { echo "parcours-information.sh en échec : publication refusée" >&2; exit 1; }
numero() { echo "${1#c}"; }
courant() { grep -o 'build/c[0-9]*/Petari.app' "$LANCEUR" | head -1 | sed -E 's#build/c([0-9]+)/Petari.app#\1#'; }
refuse_si_ancien() {
  local cur; cur=$(courant); [ -n "$cur" ] || return 0
  if [ "$(numero $BUILD)" -lt "$cur" ]; then echo "PUBLICATION REFUSÉE : $BUILD est plus ancien que le build du lanceur (c$cur)."; exit 1; fi
}
refuse_si_ancien
# verrou : mkdir atomique ; un verrou dont le pid est mort est repris
while ! mkdir "$VERROU" 2>/dev/null; do
  p=$(cat "$VERROU/pid" 2>/dev/null)
  if [ -n "$p" ] && ! kill -0 "$p" 2>/dev/null; then rm -rf "$VERROU"; continue; fi
  echo "publication en cours (pid ${p:-?}), attente..."; sleep 10
done
echo $$ > "$VERROU/pid"; trap 'rm -rf "$VERROU"' EXIT INT TERM
refuse_si_ancien      # le lanceur a pu avancer pendant l'attente
BILAN=$(/bin/zsh "$RUN/parcours.sh" "$BUILD"); CODE=$?; echo "$BILAN"
# double contrôle : code de retour ET dernière ligne du bilan (jamais de publication sur la seule foi d'un code)
if [ $CODE -ne 0 ] || ! echo "$BILAN" | tail -1 | grep -q 'TOUT PASS' || echo "$BILAN" | grep -q -E ' (FAIL|NON TESTÉ) '; then
  echo "PUBLICATION REFUSÉE : le parcours de $BUILD n'est pas entièrement PASS. Lanceur inchangé (build/c$(courant)/Petari.app)."
  exit 1
fi
refuse_si_ancien      # un build plus récent a pu être publié pendant le parcours
ANCIEN=$(grep -o 'build/[^/]*/Petari.app' "$LANCEUR" | head -1)
[ -n "$ANCIEN" ] || { echo "le lanceur ne contient pas build/.../Petari.app : rien changé" >&2; exit 1; }
/usr/bin/sed -i '' "s#build/[^/]*/Petari.app#build/$BUILD/Petari.app#" "$LANCEUR"
echo "PUBLIÉ : $ANCIEN -> build/$BUILD/Petari.app dans jouer-niveau-diagnostic.command"
