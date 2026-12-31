#!/bin/zsh
# Limite les jeux ouverts sur le Mac : jeton.sh COMMANDE... attend une place libre.
# Tuer jeton.sh (TERM ou INT) tue aussi la commande lancée : aucun jeu ne survit sans surveillance.
# 8 novembre (accord de Nicolas) : 3 places pour les tests quand Nicolas ne joue pas, 1 seule quand il joue
# 10 novembre (Nicolas : « beaucoup plus que 3 », le but est que ça aille vite) : 5 places, 2 quand il joue. Le plancher de 25 Go libres reste la limite.
# (partie lancée par jouer-*.command : dossier claude-run/partie-*, ou Dolphin sans le profil dolphin-user des agents).
# JETON_MAX force un nombre fixe (tests du jeton).
D="${JETON_DIR:-$HOME/Library/Application Support/galaxy2-lab/claude-run/.jetons}"
mkdir -p "$D"
# 11 nov. (pilote) : un Dolphin compte comme Nicolas seulement s'il n'a pas de -u/--user pointant sous galaxy2-lab/,
# où vivent tous les profils d'agents (dolphin-user, claude-v1/profil-v1, ...). Avant, tout Dolphin sans « dolphin-user » comptait.
nicolas_dolphin() { echo "$1" | grep 'MacOS/Dolphin' | grep -v -F -e "-u $HOME/Library/Application Support/galaxy2-lab/" \
  -e "--user $HOME/Library/Application Support/galaxy2-lab/" -e "--user=$HOME/Library/Application Support/galaxy2-lab/" | grep -q .; }
places() {
  [[ -n $JETON_MAX ]] && { echo $JETON_MAX; return; }
  local cmds; cmds=$(ps -axo command)
  if echo "$cmds" | grep -q -E 'MacOS/Petari .*/claude-run/partie-' \
     || nicolas_dolphin "$cmds"; then echo 2; else echo 5; fi; }
while :; do
  MAX=$(places)
  i=1
  while (( i <= MAX )); do
    s="$D/$i"
    if mkdir "$s" 2>/dev/null; then
      echo $$ > "$s/pid"
      nice -n 15 "$@" &
      C=$!
      trap 'kill $C 2>/dev/null; rm -rf "$s"; exit 143' INT TERM
      trap 'rm -rf "$s"' EXIT
      wait $C
      exit $?
    fi
    p=$(cat "$s/pid" 2>/dev/null)
    [[ -n $p ]] && ! kill -0 "$p" 2>/dev/null && rm -rf "$s"
    (( i++ ))
  done
  sleep 3
done
