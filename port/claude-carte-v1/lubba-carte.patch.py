# Lubba (MiniMeister) hors de sa conversation (11 novembre, session carte-fidèle ; à charger juste après carte-fidele.patch.py).
# Dolphin (claude-carte-v1/ref/h3, carte du monde 1, 1 étoile) : Lubba n'est sur la carte que pendant sa conversation de première
# ouverture (WorldMapTalkStart, DOL 0x804E4000) ; dès la dernière page, il n'est plus visible, ni au-dessus du vaisseau ni ailleurs,
# et le curseur part vers Sky Station sans lui. c204 le laissait au-dessus du curseur (facteur 0 de 0x804E3D90) : petit Luma violet
# collé au nœud d'IslandFleet, pris pour un Luma gourmand. Ici : Lubba visible tant que le facteur de conversation est > 0
# (conversation, puis 30 images de retour vers le vaisseau), caché ensuite. Le vrai Luma gourmand de la carte (TicoRouteCreator,
# PointParts : point 5, x=-20000, 300 Star Bits, route vers le point 8) n'est pas porté.
_R = PATCHES["MiniRouteLineV1"]["edits"]
_R.append((b'void v1LubbaCarte(const TVec3f& rVaisseau, f32 fovy, f32 facteur) { if (sV1Lubba) v1LubbaPlacer(sV1Lubba, rVaisseau, fovy, facteur); }',
           b'void v1LubbaCarte(const TVec3f& rVaisseau, f32 fovy, f32 facteur) {\n'
           b'    if (!sV1Lubba) return;\n'
           b'    if (facteur <= 0.0f) {\n'
           b'        if (!MR::isHiddenModel(sV1Lubba)) { MR::hideModel(sV1Lubba); std::fprintf(stderr, "[v1-carte] Lubba cache hors de sa conversation\\n"); }\n'
           b'        return;\n'
           b'    }\n'
           b'    if (MR::isHiddenModel(sV1Lubba)) MR::showModel(sV1Lubba);\n'
           b'    v1LubbaPlacer(sV1Lubba, rVaisseau, fovy, facteur);\n'
           b'}'))
