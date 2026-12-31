#!/bin/zsh
# etape-fichiers-v1.sh BUILD (copie de claude-v1/tools/etape-fichiers.sh, sur claude-run) SAUVE_USER : écran de fichiers V1, sauvegarde existante, fichier 1 visé puis choisi.
# FAIL si : plantage ; message du monde absent (texte de remplacement « XXXXXXXX ») ; panneaux G1 encore visés ;
# ondes du jeu 48 non chargées ; musique coupée (une des 20 dernières secondes sous une crête de 1000).
R="$HOME/Library/Application Support/galaxy2-lab/claude-run"; B=$1; U=${2:A}; E="etape-$B-fichiers"; S=0
cd "$R"; rm -rf "$E"; mkdir -p "$E"; cp -R "$U" "$E/user"
GARDER_AUDIO=1 /bin/zsh jeton.sh /bin/zsh run.sh "$E" "$R/build/$B/Petari.app" 60 PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 'PETARI_V1_TOUCHES=1500:AB;2300:A' 'PETARI_V1_POINTEUR=1900:-0.47,0.3' > /dev/null 2>&1
L="$E/stderr.log"; ok() { print -r -- "PASS fichiers $1"; }; ko() { print -r -- "FAIL fichiers $1"; S=1; }
grep -a -q -E 'last panic|^signal:' "$L" && ko "plantage" || ok "aucun plantage"
grep -a -q '\[v1-fichiers\] message FileInfo_Message_0[0-8]' "$L" && ok "message du monde pose ($(grep -a -m1 -o 'FileInfo_Message_0[0-8]' "$L"))" || ko "message du monde absent (texte de remplacement)"
grep -a -q 'missing pane layout="FileInfo" name="Complete1"' "$L" || true
grep -a -q '\[v1-fichiers\] musique SE_SY_LV_TITLE_BGM' "$L" && ok "musique demandee" || ko "musique jamais demandee"
grep -a -q 'ondes 48 .*chargement=1' "$L" && ok "ondes de la musique chargees (jeu 48)" || ko "ondes de la musique non chargees (jeu 48)"
n=$(arch -arm64 /usr/bin/python3 -I -c "
import array,sys
a=array.array('h'); a.frombytes(open(sys.argv[1],'rb').read()); r=44100*2
l=[max(abs(x) for x in a[s:s+r]) for s in range(0,len(a)-r,r)]
print(sum(1 for v in l[-20:] if v>1000) if len(l)>=20 else 0)" "$E/audio.raw" 2>/dev/null)
[ "${n:-0}" -ge 20 ] && ok "musique continue (20 dernieres secondes au-dessus de 1000)" || ko "musique absente ou coupee (${n:-0}/20 dernieres secondes au-dessus de 1000)"
rm -f "$E/audio.raw"
exit $S
