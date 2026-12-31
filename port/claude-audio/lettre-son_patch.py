# lettre-son (11 novembre) : voix de Peach sur sa lettre (« Dear Mario... »). A brancher apres couche-son2.
# Mesure (c205, run p-lettre) : a l'image 100 de la lettre, le port lance bien SE_SV_PEACH_OPENING_LETTER (0x000a00e2) et
# SE_SY_LETTER_APPEAR (0x000000d5), mais l'onde de la voix (banque 115, prog 0 : jeu 43, groupe 2/3) n'est pas chargee.
# La reprise a la demande de sons9 la charge au moment de la note (« [audio-ondes] demande banque 115 prog 0 ») : la note
# elle-meme n'a pas de canal et se perd. Resultat : un pic de 0,25 s (le jingle), pas de voix.
# Dolphin (preuves/lettre, 147,5 a 149,25 s) : le niveau passe de ~2 300 (musique) a 3 500-4 400 pendant ~2 s.
# Correctif : l'instrument (115, 0) rejoint la liste des ondes chargees a l'entree du niveau (AudG2LoadWaves, sons9).
# Ecart suppose : G2 charge ces ondes par sa table de scene (non decompilee ici) ; le port les charge pour toutes les scenes.
PATCHES["AudSceneMgr"]["edits"].append((b"{125, 16}, {125, 29}};\n",
    b"{125, 16}, {125, 29}, {115, 0}};  // lettre-son : voix de la lettre de Peach (SE_SV_PEACH_OPENING_LETTER)\n"))
