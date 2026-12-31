#!/bin/zsh
# Etape de parcours : couche son des zones G2 (couche-son, couche-son2, 11 novembre). Usage : etape-sons-couche-v2.sh BUILD.
# v2 : niveau 1 avec Mario depose sur l'ile du boss (vent SoundPlayArea33 de SorajimaBossZone) ; vent du prologue sur 3 runs.
# Detecte l'absence de la couche son : archives <zone>Sound.arc manquantes sur le disque, couche non chargee, ambiances muettes
# ou coupees, musique du village jamais lancee.
# Criteres :
#  disque    : les <zone>Sound.arc des zones V1 qui en ont une dans le jeu sont presents (sans jeu lance).
#  prologue  : run p-couche-prologue (saut au prologue, aucun appui) : couche chargee pour PeachCastle2DZone, Mario entre dans
#              SoundPlayArea68 (SE_AT_LV_GRASSWIND_WEAK) ; vent entendu de 3 a 9 s apres l'entree (RMS > SEUIL_VENT) et encore
#              de 24 a 30 s apres (son de niveau entretenu : sans correctif, il s'arrete vers 12 s). Dolphin : RMS 250 a 335.
#  village   : run p-couche-village (Mario depose a l'entree du village) : BgmChangeArea lance STM_SMG2_EV_PROLOGUE_05.
#  niveau 1  : run p-couche-niveau1 (PETARI_V1_SAUT) : couche chargee pour IslandFleetGalaxy, au moins une ambiance ou un emetteur.
#  vaisseau  : run p-couche-vaisseau (PETARI_V1_VAISSEAU) : couche chargee pour MarioFaceShipZone, vent SoundPlayArea36 (les moteurs, emetteurs 42-44, sont a ~100 000 de Mario : non audibles, fidele).
# FAIL sur plantage, panique ou critere absent. ETAPE_DOSSIER change le dossier (defaut claude-run) ; ETAPE_JUGER_SEUL=1 juge
# les runs deja faits sans relancer le jeu.
R="${ETAPE_DOSSIER:-$HOME/Library/Application Support/galaxy2-lab/claude-run}"; cd "$R" || exit 1; B=$1
J="$HOME/Library/Application Support/galaxy2-lab/claude-run/jeton.sh"
[ -d "$R/build/$B/Petari.app" ] || { echo "FAIL build $B absent"; exit 1; }
C=(PETARI_V1=1 PETARI_DIAG_PLACEMENT=1 PETARI_AUDIO_TRACE=1)
run() { local e=$1 l=$2; shift 2; [ -n "$ETAPE_JUGER_SEUL" ] && return; rm -rf "$R/$e"; GARDER_AUDIO=1 /bin/zsh "$J" /bin/zsh run.sh $e "$R/build/$B/Petari.app" $l $C "$@" >/dev/null 2>&1; }
run p-couche-prologue 110 PETARI_V1_PROLOGUE=600
run p-couche-village 110 PETARI_V1_PROLOGUE=600 'PETARI_V1_POSER_PROLOGUE=1500:164500,11300,101638'
run p-couche-niveau1 120 PETARI_V1_SAUT=600 PETARI_DIAG_SKIP=Tico 'PETARI_DIAG_TP=300:-14710,-6000,-40176'
run p-couche-vaisseau 75 PETARI_DIAG_SKIP=Tico PETARI_V1_VAISSEAU=600
/usr/bin/arch -arm64 /usr/bin/python3 -I - "$R" <<'PY'
import array, math, os, re, sys
R = sys.argv[1]; ok = True
SEUIL_VENT = 150
def bilan(nom, res):
    global ok; print(("PASS " if res else "FAIL ") + "couche son V1 " + nom); ok &= bool(res)
# Zones V1 qui ont une archive Sound dans le FST du jeu (claude-audio/tools/extraire-sound-arc.py).
V1 = ['PeachCastleGalaxy', 'PeachCastle2DZone', 'PeachCastle2DTicoMeetsZone', 'PeachCastleTown3DZone', 'IslandFleetGalaxy',
      'BarrelColonyZone', 'LargeActionPlanetBZone', 'SorajimaBossZone', 'HoleSphere3Zone', 'MarioFaceShipGalaxy', 'MarioFaceShipZone']
manque = [z for z in V1 if not os.path.exists(f'{R}/disc/files/StageData/{z}/{z}Sound.arc')]
bilan("disque : archives Sound des zones V1 presentes" + (f" (manquent {', '.join(manque)})" if manque else ""), not manque)
def lire(e):
    p = f'{R}/{e}/stderr.log'
    if not os.path.exists(p): return [], array.array('h')
    L = open(p, 'rb').read().decode('latin-1').splitlines()
    a = array.array('h')
    if os.path.exists(f'{R}/{e}/audio.raw'): a.frombytes(open(f'{R}/{e}/audio.raw', 'rb').read())
    return L, a
def rms(a, t, d):
    i, j = int(t * 44100) * 2, int((t + d) * 44100) * 2
    return math.sqrt(sum(v * v for v in a[i:j]) / max(1, j - i)) if j <= len(a) else 0
def quand(L, pat):
    for l in L:
        if pat in l:
            m = re.search(r'rawsize=(\d+)', l)
            if m: return int(m.group(1)) / 4 / 44100
def plante(L): return any(re.search(r'last panic|^signal:', l) for l in L)
L, a = lire('p-couche-prologue')
bilan("prologue : sans plantage", L and not plante(L))
bilan("prologue : couche chargee pour PeachCastle2DZone", any(re.search(r'\[audio-couche\] PeachCastle2DZone : [1-9]\d* objet', l) for l in L))
t = quand(L, '[audio-couche] SoundPlayArea68 entree : SE_AT_LV_GRASSWIND_WEAK')
bilan("prologue : Mario entre dans SoundPlayArea68 (vent faible)", t is not None)
r1 = rms(a, t + 3, 6) if t else 0; r2 = rms(a, t + 24, 6) if t else 0
bilan(f"prologue : vent entendu de 3 a 9 s apres l'entree ({r1:.0f})", r1 > SEUIL_VENT)
bilan(f"prologue : vent encore entendu de 24 a 30 s apres ({r2:.0f})", r2 > SEUIL_VENT)
L, a = lire('p-couche-village')
bilan("village : sans plantage", L and not plante(L))
bilan("village : BgmChangeArea lance STM_SMG2_EV_PROLOGUE_05", any('BgmChangeArea entree : musique STM_SMG2_EV_PROLOGUE_05' in l for l in L))
L, a = lire('p-couche-niveau1')
bilan("niveau 1 : sans plantage", L and not plante(L))
bilan("niveau 1 : couche chargee pour IslandFleetGalaxy", any(re.search(r'\[audio-couche\] IslandFleetGalaxy : [1-9]\d* objet', l) for l in L))
bilan("niveau 1 : Mario entre dans SoundPlayArea33 (vent de l'ile du boss)", any('[audio-couche] SoundPlayArea33 entree : SE_AT_LV_SORAJIMA_WIND' in l for l in L))
L, a = lire('p-couche-vaisseau')
bilan("vaisseau : sans plantage", L and not plante(L))
bilan("vaisseau : couche chargee pour MarioFaceShipZone", any(re.search(r'\[audio-couche\] MarioFaceShipZone : [1-9]\d* objet', l) for l in L))
bilan("vaisseau : Mario entre dans SoundPlayArea36 (vent normal faible)", any('[audio-couche] SoundPlayArea36 entree : SE_AT_LV_NORMAL_WIND_WEAK' in l for l in L))
sys.exit(0 if ok else 1)
PY
