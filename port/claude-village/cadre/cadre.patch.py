# Cadre du livre (10 novembre, claude-village/cadre) : le livre du prologue dessiné à part avec un champ de 15 degrés, comme le G2
# (0x804524C0 : setFovy(15.0) autour de la file de l'exécuteur « StoryBook »). Sans cela le port le dessine avec le champ de la
# caméra du monde : un petit cadre de page blanc au centre de l'écran au lieu d'une page qui couvre tout l'écran.
# À charger juste après claude-transfo/prologue-koopa.patch.py (qui choisit StoryBookDemo-p4b.src.cpp) : remplace la source par
# sa copie suffixée StoryBookDemo-cadre.src.cpp (p4b + dessin à part ; détail en tête du fichier).
if not str(PATCHES["StoryBookDemo"]["source"]).endswith("StoryBookDemo-p4b.src.cpp"):
    sys.exit("cadre : StoryBookDemo n'est pas p4b (charger juste après prologue-koopa.patch.py)")
PATCHES["StoryBookDemo"]["source"] = BASE / "claude-village/cadre/StoryBookDemo-cadre.src.cpp"
