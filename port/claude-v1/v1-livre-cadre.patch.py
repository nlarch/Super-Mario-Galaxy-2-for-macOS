# Prologue, village : cadre du livre réduit en 3D (10 novembre 2026, suite du bogue de Nicolas sur p4w ; défaut « P2 » de
# claude-village : vue en vignette au centre d'une page blanche). A charger après le livre (StoryBookDemo-p4b, prologue-koopa).
# Ne modifie aucun fichier livré ; n'ajoute qu'un edit à PATCHES["StoryBookDemo"].
# Mesure (trace de diagnostic, build k2) : angle de vue 15° dans les pages 2D, 30° dans le village, 31,6° pendant la démo de
# Bowser, 45° après. Le livre est posé à 174,6 devant la caméra (0x80146FF0, sans angle de vue) : en 3D il couvre donc
# tan(7,5°)/tan(15°) = 0,49 de l'écran. Dolphin : le cadre a la même taille en 2D (e07) et dans le village 3D (e08, e09).
# Supposé : le dessin « StoryBook » du G2 (exécuteur absent du port) garde la projection des pages ; ici le modèle est mis à
# l'échelle tan(angle/2)/tan(7,5°), ce qui donne la même image à l'écran (rien ne change à 15°).
PATCHES["StoryBookDemo"]["edits"] += [
    (b'    MR::setBaseTRMtx(this, mtx);\n',
     b'    MR::setBaseTRMtx(this, mtx);\n'
     b'    {   // cadre du livre : meme taille a l\'ecran quel que soit l\'angle de vue (reference : pages 2D, 15 degres)\n'
     b'        const f32 k = __builtin_tanf(MR::getFovy() * 0.5f * 0.017453292f) / __builtin_tanf(7.5f * 0.017453292f);\n'
     b'        mScale.set(k, k, k);\n'
     b'        static f32 kTrace = -1.0f;\n'
     b'        if (__builtin_fabsf(k - kTrace) > 0.05f) { kTrace = k; std::fprintf(stderr, "[v1-livre] cadre a l\'echelle %.2f (angle de vue %.1f)\\n", k, MR::getFovy()); }\n'
     b'    }\n'),
]
