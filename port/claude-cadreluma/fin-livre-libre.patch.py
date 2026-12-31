# Fin de démo quand le livre n'a plus rien à faire (11 novembre 2026, claude-cadreluma). À charger après
# claude-cadreluma/attente-parties.patch.py (lui-même après depart-livre et prologue-attente).
#
# Risque (relecture de c206 par cap-v1) : prologue-attente, à la fin du temps d'une démo dont la dernière partie porte un texte
# du livre, met la démo en pause et attend que le livre soit occupé (fermeture, tournage), puis libre. Si le texte de la
# dernière partie s'est déjà fermé et que la page a fini de tourner AVANT la fin du temps, le livre est déjà libre (N0) :
# l'attente ne passe jamais à l'état 2, la démo reste active pour toujours et la caméra de démo reste tenue.
# Chemins possibles dans le port : texte N11 à durée (mTextSteps) qui se ferme seul vers N12 puis N14 ; démo mise en pause par un
# autre code (MeetKoopaDemoObj) pendant la dernière partie, A pressé vite. attente-parties allonge la fenêtre : il fige la démo
# pendant le tournage, donc le livre a plus de temps pour redevenir libre avant la fin du temps.
#
# DOL :
# - 0x80137A70 (fin du temps) : dernière partie avec action de texte (0x80134AF0 : 16, 17, 19) -> 0x80147390 (remise en
#   mouvement du livre et de son texte, objet +0x94, rien d'autre) et drapeau +0x3CD.
# - 0x80137860, +0x3CD posé : la démo finit (0x80137B80) dès 0x801476E0 = livre en N16 à sa dernière image (0x801465D0 :
#   isNerve N16 et image >= fin - 1).
# - 0x80137860, livre occupé sans +0x3CD : au pas 1 de N15 (0x80147780), un pas de temps (0x8013C790) ; à la fin du tournage
#   (0x801476E0), 0x80137560(1) : si le temps est fini (0x8013C850) -> 0x80137A70 dans la même image, et la démo finit à
#   l'image suivante sur le même 0x801476E0. Au G2, le tournage de la dernière partie ne peut donc pas laisser la démo sans fin :
#   la fin du temps est constatée sous la page qui tourne.
# - N8 et N11 n'acceptent A que démo en pause (0x80139080) ; N13 (action 19) attend la pause pour tourner.
#
# Port (DemoExecutor::movement, attente de prologue-attente, état 1 = livre pas encore occupé) : si le livre n'est ni occupé
# (N12, N14, N15, N16), ni dans un état qui mènera au tournage ou à la fermeture (N8, N9, N11, N13), il n'y a plus rien à attendre :
# la démo finit tout de suite (équivalent de la fin constatée sous la page au G2). Trace :
#   [v1-fin-livre] <feuille> : livre libre, rien a attendre, fin de la demo (0x80137860 / 0x801476E0)
# Supposé : un livre en N0 à la fin du temps ne recevra plus d'action de cette démo (les actions partent au début des parties).
# Retour à l'ancien comportement : PETARI_V1_FIN_LIVRE_ATTENTE=1.

_SB = PATCHES["StoryBookDemo"]
if not any(b"v1LivreFigeDemo" in n for _, n in _SB.get("edits", [])):
    sys.exit("fin-livre-libre : charger après attente-parties.patch.py")
_SB["edits"] = _SB["edits"] + [
    (b"void v1LivreTournerPageDemo() {\n",
     b"// Livre qui fermera son texte ou tournera la page pour la demo en cours : N8, N9, N11, N13 (attente de A, de la duree ou\n"
     b"// de la pause) ou occupe (N12, N14, N15, N16, 0x80147640).\n"
     b"bool v1LivreOccupe();\n"
     b"bool v1LivreAttendDemo() {\n"
     b"    if (sBook == nullptr) return false;\n"
     b"    return sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN8)) ||\n"
     b"           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN9)) ||\n"
     b"           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN11)) ||\n"
     b"           sBook->isNerve(GET_NERVE(V1StoryBookDemo, V1StoryBookDemoNrvN13)) || v1LivreOccupe();\n"
     b"}\n"
     b"void v1LivreTournerPageDemo() {\n"),
]

PATCHES["DemoExecutor"]["prefix"] += b"bool v1LivreAttendDemo();\n"
PATCHES["DemoExecutor"]["edits"] += [
    (b"        if (v1a.etat == 1 || occ) {\n",
     b"        if (v1a.etat == 1 && !occ && !v1LivreAttendDemo() && !std::getenv(\"PETARI_V1_FIN_LIVRE_ATTENTE\")) {\n"
     b"            // 0x80137860 / 0x801476E0 : texte deja ferme et page deja tournee, rien a attendre.\n"
     b"            std::fprintf(stderr, \"[v1-fin-livre] %s : livre libre, rien a attendre, fin de la demo (0x80137860 / 0x801476E0)\\n\", mSheetName);\n"
     b"            v1a.e = nullptr; v1a.etat = 0; mTimeKeeper->mIsPaused = false;\n"
     b"            end();\n"
     b"            return;\n"
     b"        }\n"
     b"        if (v1a.etat == 1 || occ) {\n"),
]
