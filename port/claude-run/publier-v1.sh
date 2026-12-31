#!/bin/zsh
# Publie un build dans jouer-v1.command seulement si le parcours V1 ET le parcours normal sont entièrement PASS.
# Usage : publier-v1.sh BUILD. Ne touche jamais jouer-niveau-diagnostic.command.
RUN="$HOME/Library/Application Support/galaxy2-lab/claude-run"
LANCEUR="/Users/nico/Documents/Github/galaxy2-lab/jouer-v1.command"
BUILD="$1"; [ -n "$BUILD" ] || { echo "usage : publier-v1.sh BUILD" >&2; exit 2; }
[ -d "$RUN/build/$BUILD/Petari.app" ] || { echo "build $BUILD absent" >&2; exit 2; }
/bin/zsh "$RUN/test_parcours_jeton.sh" "$BUILD" || { echo "test_parcours_jeton.sh en échec : publication refusée" >&2; exit 1; }
if ! /bin/zsh "$RUN/parcours-v1.sh" "$BUILD"; then echo "PUBLICATION V1 REFUSÉE : parcours V1 de $BUILD en échec."; exit 1; fi
if ! /bin/zsh "$RUN/parcours.sh" "$BUILD"; then echo "PUBLICATION V1 REFUSÉE : parcours normal de $BUILD en échec."; exit 1; fi
/usr/bin/sed -i '' "s#build/[^/]*/Petari.app#build/$BUILD/Petari.app#" "$LANCEUR"
echo "PUBLIÉ V1 : build/$BUILD/Petari.app dans jouer-v1.command"
