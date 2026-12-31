#!/bin/zsh
# Etape de parcours : sons V1 AVEC la musique (environnement du lanceur jouer-v1.command : PETARI_V1, PETARI_DIAG_PLACEMENT,
# pas de PETARI_AUDIO_NO_BGM), plus les crochets de test (saut, Tico ignore, depot de Mario, toupie, boss) et PETARI_AUDIO_TRACE.
# Usage : etape-sons-musique-v1.sh BUILD. Quatre runs sous jeton, un a la fois, son sur disque. Demande sons8, sons9, titre-son, titre-son2, vaisseau-son et titre-attente (claude-run).
# Criteres :
#  titre    : pas de flux STM_TITLE (0x02000024) ; musique SE_SY_LV_TITLE_BGM armee pendant le titre ; RMS > 1000 sur 20-30 s ; ecran des fichiers atteint.
#  ondes    : dans chaque niveau, jeu 48 libere et tous les groupes du niveau charges (aucun « 0 chargement »).
#  glace    : SE_OJ_CRYSTL_CAGE_L_NT_BREAK demarre au bris ; RMS des 0,8 s apres >= 1,5 fois les 0,6 s avant (musique comprise).
#  coquille : JINARI_GENERAL demarre ; RMS de 0,4 a 1,0 s apres son depart > 800 (la demo coupe la musique, zero avant).
#  vaisseau : (vaisseau-son, 9 novembre) MR::startMarioFaceShipBGM du DOL choisit MBGM_SMG2_GALAXY_INTER (0 ou 1 etoile), la
#             musique demarre (audio-bgm start) et s'entend : RMS de 2 a 6 s apres > 800 (c192 : aucune musique au vaisseau).
# FAIL sur plantage, panique ou critere absent.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1
J="$HOME/Library/Application Support/galaxy2-lab/claude-run/jeton.sh"
[ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
C=(PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_AUDIO_TRACE=1)
run() { local e=$1 l=$2; shift 2; rm -rf "$R/$e"; GARDER_AUDIO=1 /bin/zsh "$J" /bin/zsh run.sh $e "$R/build/$B/Petari.app" $l $C "$@" >/dev/null 2>&1; }
run p-mus-titre 75 'PETARI_V1_TOUCHES=1500:AB'
run p-mus-glace 130 PETARI_V1_SAUT=600 PETARI_DIAG_SKIP=Tico PETARI_DIAG_TOUPIE=150 "PETARI_DIAG_TP=900:-25490,-7480,-20340"
run p-mus-vaisseau 75 PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU=600
run p-mus-boss 150 PETARI_V1_SAUT=600 PETARI_DIAG_SKIP=Tico PETARI_DIAG_BOSS_AUTO=1 "PETARI_DIAG_TP=900:-14755,-6337,-39110" "PETARI_DIAG_TP_LOOP=4300:-14711,-4993,-40176"
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R" <<'PY'
import array, math, re, sys
R = sys.argv[1]; ok = True
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "sons musique V1 " + nom); ok &= bool(res)
def lire(e):
    L = open(f'{R}/{e}/stderr.log', 'rb').read().decode('latin-1').splitlines()
    a = array.array('h'); a.frombytes(open(f'{R}/{e}/audio.raw', 'rb').read()); return L, a
def rms(a, t, d):
    i, j = int(t * 44100) * 2, int((t + d) * 44100) * 2
    return math.sqrt(sum(v * v for v in a[i:j]) / max(1, j - i))
def quand(L, pat):
    for l in L:
        if pat in l: return int(re.search(r'rawsize=(\d+)', l).group(1)) / 4 / 44100
def quand_apres(L, pat):
    i = next((k for k, l in enumerate(L) if pat in l), -1)
    for l in L[i + 1:] if i >= 0 else []:
        m = re.search(r'rawsize=(\d+)', l)
        if m: return int(m.group(1)) / 4 / 44100
for e in ('p-mus-titre', 'p-mus-glace', 'p-mus-vaisseau', 'p-mus-boss'):
    L, a = lire(e)
    crash = [l for l in L if re.search(r'last panic|^signal:', l)]
    bilan(f"{e} sans plantage", not crash)
    if e == 'p-mus-titre':
        bilan("titre : pas de flux STM_TITLE", not any('id=0x02000024' in l for l in L))
        i = [k for k, l in enumerate(L) if '[v1-titre]' in l]; j = [k for k, l in enumerate(L) if 'FileSelector.TitleEnd' in l]
        bilan("titre : musique armee pendant le titre", i and (not j or i[0] < j[0]))
        r = rms(a, 20, 10); bilan(f"titre : musique entendue ({r:.0f})", r > 1000)
        bilan("titre : ecran des fichiers atteint (FileSelector.FileSelect)", any('[milestone] FileSelector.FileSelect' in l for l in L))
        continue
    if e == 'p-mus-vaisseau':
        v = [k for k, l in enumerate(L) if '[audio-v1] vaisseau ' in l]
        bilan("vaisseau : musique choisie MBGM_SMG2_GALAXY_INTER", v and 'musique=MBGM_SMG2_GALAXY_INTER ' in L[v[0]])
        f = [k for k, l in enumerate(L) if 'fromStage scene=Game stage=MarioFaceShipGalaxy' in l]
        bilan("vaisseau : musique demarree", v and f and any('[audio-bgm] start ' in l for l in L[f[0] + 1:v[0]]))
        t = quand_apres(L, '[audio-v1] vaisseau ')
        r = rms(a, t + 2, 4) if t else 0; bilan(f"vaisseau : musique entendue ({r:.0f})", r > 800)
        continue
    bilan(f"{e} : jeu 48 libere", any('jeu 48 (musique du titre) libere' in l for l in L))
    niv = [l for l in L if '[audio-ondes] niveau' in l]
    bilan(f"{e} : {len(niv)} groupes du niveau charges, aucun refus", niv and not any(' 0 chargement' in l for l in niv))
    if e == 'p-mus-glace':
        t = quand(L, 'start 0x000503b6 ')
        bilan("glace : SE_OJ_CRYSTL_CAGE_L_NT_BREAK demarre", t)
        if t: av, ap = rms(a, t - 0.6, 0.6), rms(a, t, 0.8); bilan(f"glace : RMS {ap:.0f} apres contre {av:.0f} avant", ap >= 1.5 * av)
    if e == 'p-mus-boss':
        t = quand(L, 'DemoBattleStart SE_BM_LV_BD_PAKKUN_JINARI_GENERAL')
        bilan("coquille : JINARI_GENERAL demarre", t)
        if t: r = rms(a, t + 0.4, 0.6); bilan(f"coquille : grondement entendu ({r:.0f})", r > 800)
sys.exit(0 if ok else 1)
PY
