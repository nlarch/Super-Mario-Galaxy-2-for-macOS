# V1 étape 8 : aides de test pour la boucle à deux tours. Sous PETARI_V1 et ses variables de test seulement ; aucun effet en jeu normal.
# À exécuter depuis patches.py après vaisseau.patch.py.
# PETARI_V1_PANNEAU_TP comptait ses images dans un compteur unique pour toute la partie : il ne posait Mario sur le panneau qu'au
# premier passage au vaisseau. Le compteur repart maintenant à chaque nouveau panneau, donc à chaque retour au vaisseau.
PATCHES["WorldMapAccessPanel"]["edits"].append((
    b"        static s32 frame = 0;\n        if (++frame >= std::atoi(tp)",
    b"        static s32 frame = 0;\n        static const void* panneau = nullptr;\n"
    b"        if (panneau != this) { panneau = this; frame = 0; }\n        if (++frame >= std::atoi(tp)"))
