#!/bin/zsh
# Critere de la piece placee borne en images (claude-audio, 8 novembre).
# Version V1 (claude-run, 7 novembre) : meme etape, lancee en PETARI_V1 avec saut direct de l ecran de fichiers au niveau.
# Etape de parcours : sons des objets places et generes, ramasses pour de vrai dans un meme run. Usage : etape-sons.sh BUILD
# Sur claude-run, apres sons5, sons6 et les crochets de test (sons-test.patch.py). Plafond 200 s par run.sh, sous jeton.
# Criteres, dans le journal (PETARI_AUDIO_TRACE) : son au ramassage d'une piece placee, d'une piece de Kuribo, d'un Star Bit place,
# d'un Star Bit lance ; eclat a l'apparition des Star Bits d'un petit bloc de glace. FAIL sur plantage, panique ou critere absent.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1; E=p-sons-v1
[ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
rm -rf "$R/$E"
/bin/zsh jeton.sh /bin/zsh run.sh $E "$R/build/$B/Petari.app" 220 PETARI_V1=1 PETARI_V1_SAUT=600 PETARI_DIAG_PLACEMENT=1 PETARI_DIAG_SKIP=Tico \
  PETARI_AUDIO_TRACE=1 PETARI_AUDIO_NO_BGM=1 PETARI_DIAG_KURIBO_KILL=1 PETARI_DIAG_COIN_GRAB=40 PETARI_DIAG_STAR_GRAB=20:640:880 \
  PETARI_DIAG_STAR_PLACED=500 PETARI_DIAG_CAGE_AUTO=1 \
  "PETARI_DIAG_TP=400:-24090,-6550,-39600;600:-25206,-6800,-40300;900:-25288,-6450,-18631;1300:-24463,-6450,-21013;1700:-25206,-6800,-40300" >/dev/null 2>&1
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R/$E/stderr.log" <<'PY'
import re, sys
L = open(sys.argv[1], 'rb').read().decode('latin-1').splitlines()
def after(i, pat, n=4): return any(re.search(pat, l) for l in L[i + 1:i + 1 + n])
def first(pat, start=0):
    for i in range(start, len(L)):
        if re.search(pat, L[i]): return i
    return -1
ok = True
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "sons V1 " + nom); ok &= bool(res)
crash = [l for l in L if re.search(r'last panic|^signal:', l)]
if crash: print("FAIL plantage : " + crash[0][:110]); sys.exit(1)
# Piece placee (8 novembre, claude-audio) : fenetre bornee en images, pas en lignes. Entre la teleportation de l'image 400 et le releve
# [diag-stat] suivant (image <= 460), SE_SY_COIN doit demarrer, et ce releve doit montrer une piece de plus que le releve d'avant : c'est
# donc bien la piece placee qui sonne. Sur c189, 4 lignes de rapport audio et SE_OJ_RESTART_OBJ_FLAG s'intercalaient avant le son.
def stat(k):
    m = re.search(r'\[diag-stat\] tick=(\d+) pieces=(\d+)', L[k]) if k >= 0 else None
    return (int(m.group(1)), int(m.group(2))) if m else None
def piece_placee():
    i = first(r'\[diag-tp\] tick=400 ')
    if i < 0: return False
    j = first(r'\[diag-stat\] tick=', i + 1); avant = [stat(k) for k in range(i) if stat(k)]
    if j < 0 or not avant or stat(j)[0] > 460: return False
    return stat(j)[1] == avant[-1][1] + 1 and any('start 0x00000000 ' in l for l in L[i + 1:j])
bilan("piece placee : SE_SY_COIN au ramassage", piece_placee())
p = [k for k, l in enumerate(L) if '[diag-coin] prise piece du pool' in l]
bilan(f"piece de Kuribo : SE_SY_COIN a chaque ramassage ({len(p)})", p and all(after(k, r'start 0x00000000 ', 3) for k in p))
def star(tag):
    i = first(r'\[diag-star\] Mario sur le Star Bit ' + tag); j = first(r'\[diag-star\] compteur', i + 1) if i >= 0 else -1
    return j >= 0 and j - i < 40 and after(j, r'start 0x00000070 ', 3)
bilan("Star Bit place : SE_SY_STAR_PIECE_GET au ramassage", star('place'))
bilan("Star Bit lance : SE_SY_STAR_PIECE_GET au ramassage", star('lance'))
# Bloc casse au premier ou au second passage (600, 1700).
t = first(r'\[diag-tp\] tick=600 '); c = first(r'\[diag-crystal\] cage star bits ok=1', t) if t >= 0 else -1
bilan("bloc de glace : SE_OJ_STAR_PIECE_BURST a l'apparition", c > 0 and any('start 0x00050089 ' in l for l in L[max(t, c - 4):c + 1]))
sys.exit(0 if ok else 1)
PY
