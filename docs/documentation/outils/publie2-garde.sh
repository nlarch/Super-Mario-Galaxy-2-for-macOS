#!/bin/zsh
# publie2-garde.sh BUILD : attend > 35 Go et Nicolas sans jeu ni autre Petari, publie avec publier-rapide2.sh,
# et lui envoie TERM (il tue ses descendants) si l'écran s'éteint ou si un jeu reste > 100 ms par image pendant 2 min.
B=$1; cd "$HOME/Library/Application Support/galaxy2-lab/claude-run" || exit 1
# ATTENDRE_JEU=1 : attendre d'abord que Nicolas lance un jeu (ou le fichier feu-$B), puis 10 min sans aucun Petari.
if [ "$ATTENDRE_JEU" = 1 ]; then
  echo "ARMÉ $(date '+%T') : attend un jeu de Nicolas puis 10 min sans Petari (ou touch feu-$B)"
  until pgrep -f MacOS/Petari >/dev/null || [ -e feu-$B ]; do sleep 60; done
  echo "jeu vu ou feu $(date '+%T')"; calme=0
  while [ $calme -lt 10 ]; do
    if pgrep -f MacOS/Petari >/dev/null; then calme=0; else calme=$((calme+1)); fi; sleep 60
  done
  echo "10 min sans Petari $(date '+%T')"
fi
while :; do
  f=$(df -m / | awk 'NR==2{print $4}'); n=$(pgrep -f MacOS/Petari | wc -l | tr -d ' ')
  # 12 nov. (main) : session déverrouillée. screencapture -x réussit même verrouillé (seules les captures de fenêtre échouent) :
  # on lit CGSSessionScreenIsLocked ; clé absente ou <false/> = déverrouillé.
  e=1; /usr/sbin/ioreg -n Root -d1 -a | /usr/bin/plutil -extract IOConsoleUsers xml1 -o - - 2>/dev/null | /usr/bin/grep -A1 CGSSessionScreenIsLocked | /usr/bin/grep -q '<true/>' && e=0
  [ "$f" -ge 35840 ] && [ "$n" = 0 ] && [ "$e" = 1 ] && break
  sleep 60
done
echo "LANCEMENT $(date '+%T') : $f Mo libres, aucun Petari, session déverrouillée"
echo "== publication2 $B $(date '+%F %T')" >> publier-rapide-$B.log
PUBLIER_COMPLET=1 nice -n 15 /bin/zsh publier-rapide2.sh $B >> publier-rapide-$B.log 2>&1 &
P=$!; typeset -A lent
while kill -0 $P 2>/dev/null; do
  sleep 30
  if pmset -g log | grep -E 'Display is turned (on|off)' | tail -1 | grep -q off; then
    echo "COUPÉ : écran éteint $(date '+%T')" | tee -a publier-rapide-$B.log; kill -TERM $P; break; fi
  for l in $(find . -maxdepth 2 -name stderr.log -mmin -1); do
    v=$(grep -a 'drawable acquire' $l | tail -1 | sed -E 's/.*drawable acquire ([0-9.]+).*/\1/')
    gw=$(grep -a 'game thread: retrace wait' $l | tail -1 | sed -E 's/.*retrace wait ([0-9.]+), game work ([0-9.]+).*/\1 \2/')
    t=$(awk -v a="$v" -v g="$gw" 'BEGIN{split(g,x," "); print a+x[1]+x[2]}')
    if awk -v t="$t" 'BEGIN{exit !(t>100)}'; then (( lent[$l] += 30 )); else lent[$l]=0; fi
    if (( lent[$l] >= 120 )); then
      echo "COUPÉ : gel ${l:h:t} (${t} ms par image depuis 2 min) $(date '+%T')" | tee -a publier-rapide-$B.log; kill -TERM $P; break 2; fi
  done
done
wait $P; echo "code=$?"
sed -n "/== publication2 $B/,\$p" publier-rapide-$B.log | grep -a -E '^(FAIL|ARRET|COUPÉ|NOTE)|NON TESTÉ|PUBLI|durée|référence|raison|prologue réel' | sort -u
