# Bandes de cinéma pendant les démos du livre (10 novembre, claude-village/cadre). À charger juste après cadre.patch.py.
# G2 0x8013A960 (démarrage de démo) : bandes = démo avec bandes ET objet de scène 0x89 (livre) absent ; sinon pas de bandes
# (0x80059BE0 non appelé) et le directeur reçoit « sans bandes ». Le port ouvrait les bandes pendant MeetKoopa et RideSpinDriver :
# zone 3D réduite (2560x1168 au lieu de 2560x1440), bord haut et bas de la page coupés. Dolphin : aucune bande dans ces démos.
# 1. StoryBookDemo : copie suffixée StoryBookDemo-cadre2.src.cpp (cadre + v1LivreExiste).
# 2. DemoStartRequestUtil (demo-profile-v25) : même test dans startDemoSystem.
if not str(PATCHES["StoryBookDemo"]["source"]).endswith("StoryBookDemo-cadre.src.cpp"):
    sys.exit("bandes : StoryBookDemo n'est pas cadre (charger juste après cadre.patch.py)")
PATCHES["StoryBookDemo"]["source"] = BASE / "claude-village/cadre/StoryBookDemo-cadre2.src.cpp"
_D25 = WORK / "macio-mario-source-move-v1/native/block-experiment/offline/demo-profile-v25"
if "DemoStartRequestUtil" in PATCHES:
    sys.exit("bandes : DemoStartRequestUtil déjà patché ailleurs, fusionner à la main")
PATCHES["DemoStartRequestUtil"] = {
    "source": _D25 / "DemoStartRequestUtil.sjis.cpp",
    "object": "DemoStartRequestUtil.o",
    "prefix": b"bool v1LivreExiste();\n",
    "edits": [
        (b"        bool isCinemaFrame = frameType == DemoStartInfo::CinemaFrameType_0;\n",
         b"        bool isCinemaFrame = frameType == DemoStartInfo::CinemaFrameType_0 && !v1LivreExiste();\n"),
    ],
    "extra_include": str(_D25 / "include"),
}
