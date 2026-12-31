#!/usr/bin/python3
"""Choisit les étapes à rejouer d'après les fonctions changées entre deux builds (empreinte.py).

Usage : choix-etapes.py ANCIEN NOUVEAU
Sortie, trois lignes :
  V1 <groupes de parcours-v1-groupes.sh>      (ou V1 COMPLET)
  NORMAL <groupes de parcours.sh>             (ou NORMAL COMPLET)
  RAISON <ce qui a décidé>
Règle de prudence : toute fonction changée qu'aucune règle ne classe impose le parcours COMPLET.
Les fonctions qui ne diffèrent que par un numéro de ligne décalé (empreinte « lignes ») ne comptent pas.
"""
import pathlib, re, sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import empreinte  # noqa: E402

# Domaine -> (groupes V1, groupes normaux). Le socle V1 et « balade » sont toujours joués.
DOMAINES = {
    "sons":      ("sons", "cristal cristalll"),
    "fichiers":  ("fichiers boucle", ""),
    "vaisseau":  ("vaisseau", ""),          # la boucle (25 min) reste au complet quotidien
    "carte":     ("carte boucle", ""),
    "scenario":  ("scenario boucle", "etoile_tot boss"),
    "messages":  ("messages information", "tico morttico"),
    "prologue":  ("prologue", ""),
    "cristal":   ("sons", "cristal cristalll"),
    "kuribo":    ("", "kuribo_mario kuribo_starbit kuribo_ennemi mort morttico"),
    "pointeur":  ("", "tir kuribo_starbit"),
    "mort":      ("", "mort mort2 morttico"),
    "etoile":    ("sons scenario boucle", "etoile_tot boss"),
    "boss":      ("", "boss"),
    "porteur":   ("sons", "teleporteur"),
    "tico":      ("messages", "tico morttico cristalll"),
    "camera":    ("vaisseau carte", "tuyau teleporteur boss"),  # caméra de jeu et zones de caméra
    "panneau":   ("vaisseau carte", ""),  # panneau de la carte, posé sur le pont : passages à pied (groupe vaisseau) et carte
    "niveau":    ("", ""),   # objets du niveau couverts par la balade (socle normal)
}

# Règles par fichier objet (nom du .o), puis par nom de fonction pour les fichiers communs. Première règle qui correspond.
PAR_OBJET = [
    (r"^(Aud|JAS|SoundUtil|AudG2)", "sons"),
    (r"^(FileSelect|Mii|SauvegardeG2|UserFile|GameData|SaveData|SysConfig|ConfigData|BinaryDataChunk)", "fichiers"),
    (r"^(V1PlanetCore|V1Ship|V1Vaisseau|PnjVaisseau|Meister|ChangeRoom|ItemRoomDoor|MarioFace|WorldWarpPoint|ChimneyEntry|Sky\.o)", "vaisseau"),
    (r"^WorldMapAccessPanel", "panneau"),  # 9 novembre : c193 (panneau sur son joint) ne rejouait pas les passages
    (r"^(WorldMap|MiniRoute|V1Carte|V1Map)", "carte"),
    (r"^(ScenarioSelect|ScenarioStarter|ScenarioTitle|GameSequence|SceneFlow|SequenceUtil|GameStageClear|StarReturnDemo|GrandStarReturn)", "scenario"),
    (r"^(Talk|Message|NativeLms|Information|CustomTag|NativePictureReplace|StringUtil|LayoutCoreUtil|TitleSequence)", "messages"),
    (r"^(StoryBook|PlaneMode|SceneChangeArea|OpeningDemo|TicoBaby)", "prologue"),
    (r"^(V1KoopaAssaultFallObj|V1SimpleMapObjWithEffect|V1PoleTree|v1Village)", "prologue"),  # lot P5, 8 novembre
    (r"^(V1Village|MeetKoopaDemoObj|Demo(Executor|ActionKeeper|Function))", "prologue"),  # démos du prologue, 8 novembre
    (r"^(CameraManGame|V1CameraArea|BigBubbleCameraArea)", "camera"),
    (r"^(OverwriteJAudio)", "sons"),
    (r"^(CrystalCage|BreakableCage)", "cristal"),
    (r"^(Kuribo|NativeCompositionKuribo|NativeKuriboPickups|Patakuri)", "kuribo"),
    (r"^(WPad|StarPointer)", "pointeur"),
    (r"^(RestartObj|BenefitItem)", "mort"),
    (r"^(PowerStar)", "etoile"),
    (r"^(DinoPackun)", "boss"),
    (r"^(PetitPorter)", "porteur"),
    (r"^(Tico)", "tico"),
    (r"^(StarPiece|Coin|NativeCompositionCoinPool|LiftFlower|NativeTakobo|NativeCompositionPlant|NativeCompositionKickStone|SmallStone|"
     r"CylinderRotateLift|WireCoverCage|Dreamer|SuperDreamer|GhostAttackGhost|LuigiIntrusively|ExterminationSwitch|SuperSpinDriver|"
     r"NativeSuperSpinDriverState|SwitchArea|NativeCompositionSpinSwitchArea|NativeCompositionPipeRuntime|BrosButton)", "niveau"),
]
# Fichiers communs (PortagesMac, AppelsMac, fixture...) : on classe la fonction par son nom.
PAR_SYMBOLE = [
    (r"Sound|Bgm|BGM|SystemSE|Jingle|Aud", "sons"),
    (r"WorldMap", "carte"),
    (r"Scenario|GameSequence|StageClear", "scenario"),
    (r"Talk|Message|Msbt|TextBox|Layout", "messages"),
    (r"StoryBook|PlaneMode", "prologue"),
    (r"FileSelect|UserFile|GameData|SaveData", "fichiers"),
    (r"PowerStar|StarGet", "etoile"),
]


def classer(obj, sym):
    for motif, dom in PAR_OBJET:
        if re.search(motif, obj):
            return dom
    for motif, dom in PAR_SYMBOLE:
        if re.search(motif, sym):
            return dom
    return None


def choisir(ancien, nouveau):
    v1, normal, inconnus, vus = set(), set(), [], {}
    for obj, sym, genre in empreinte.changements(ancien, nouveau):
        if genre == "lignes":
            continue
        dom = classer(obj, sym)
        if dom is None:
            inconnus.append(f"{obj}:{sym[:60]}")
            continue
        vus[dom] = vus.get(dom, 0) + 1
        g1, g2 = DOMAINES[dom]
        v1.update(g1.split()); normal.update(g2.split())
    if inconnus:
        return None, None, f"{len(inconnus)} fonction(s) hors règles, dont {', '.join(inconnus[:3])}"
    return sorted(v1), sorted(normal), "domaines : " + (", ".join(f"{d} ({n})" for d, n in sorted(vus.items())) or "aucun changement")


if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    v1, normal, raison = choisir(sys.argv[1], sys.argv[2])
    print("V1", "COMPLET" if v1 is None else " ".join(["socle"] + v1))
    print("NORMAL", "COMPLET" if normal is None else " ".join(["balade"] + normal))
    print("RAISON", raison)
