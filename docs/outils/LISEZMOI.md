# Outils

Outils génériques écrits pendant le projet : tests, publication, mesure, ménage, films de comparaison. Chacun a été relu avant copie : **aucun ne contient de code, de donnée ou de ressource du jeu**. Ils manipulent des builds, des journaux, des processus et des fichiers ; certains citent des noms de classes ou de variables d'environnement du port, jamais du code.

Ils sont copiés **tels qu'ils tournaient le 12 novembre 2026**, avec les chemins de l'atelier de Nicolas (`~/Library/Application Support/galaxy2-lab/claude-run/`, `~/Documents/Github/galaxy2-lab/`). Ils ne fonctionnent pas seuls : ils supposent les builds, le disque de travail et les étapes de test de l'atelier, qui ne sont pas ici. Ils servent de référence et de modèle.

Non copiés exprès : `patches.py`, `patch_sdi.py`, les `*.patch.py`, les `*.src.cpp`, le patch mémoire Dolphin (`dolphin-SB4E01.ini`) et les étapes de test (`etape-*.sh`, `parcours*.sh` sauf le parallèle), parce qu'ils contiennent ou réécrivent du code du jeu, ou ses adresses.

## Publication

| Fichier | Rôle |
|---|---|
| `publier-rapide.sh` | Publication du 8 novembre. Compare le build au build en place, ne rejoue que les groupes d'étapes touchés (via `choix-etapes.py`), joue le parcours normal et le parcours V1 en même temps, et ne modifie les deux lanceurs que si tout ce qui a été joué est PASS. Complet imposé une fois par 24 h ou par `PUBLIER_COMPLET=1`. Verrou `.publier.lock`. |
| `publier-rapide2.sh` | Même règle, avec le parcours V1 en chaînes parallèles (11 novembre). Modes `--sec` (plan sans rien jouer) et `--essai` (tout jouer sans toucher aux lanceurs). Refus sous 27 Go libres ; un signal tue tous les descendants, jeux compris. |
| `parcours-v1-parallele.sh` | Joue le socle du parcours V1, puis 4 chaînes en parallèle. Régénère sa copie du parcours à chaque lancement, ne nettoie que les dossiers de ses chaînes, arrête tout sous 25 Go, réévalue avant chaque chaîne si Nicolas joue (alors une chaîne à la fois). Codes : 0 PASS, 1 échec, 2 arrêt disque, 143 signal. |
| `publie2-garde.sh` | Garde de publication détachée (`nohup … &`). Attend plus de 35 Go libres, aucun jeu ouvert et la session déverrouillée (option : attendre la fin de la partie de Nicolas, ou `touch feu-BUILD`). Coupe tout si l'écran s'éteint ou si un jeu dépasse 100 ms par image pendant 2 min. |

## Choix des tests

| Fichier | Rôle |
|---|---|
| `empreinte.py` | Empreinte du code machine arm64 de chaque fonction d'un build, d'après le binaire et sa carte de lien. Masque ce qui bouge quand le binaire se réorganise (cibles de branchement, pages d'adresse, décalages). `empreinte.py diff ANCIEN NOUVEAU` liste les fonctions ajoutées, retirées ou changées, et repère celles qui ne diffèrent que par un numéro de ligne décalé. Limite : une constante ou une donnée changée seule n'est pas vue. |
| `choix-etapes.py` | Range chaque fonction changée dans un domaine (sons, fichiers, vaisseau, carte, prologue, boss…) par des règles sur le nom de l'objet puis de la fonction, et en déduit les groupes d'étapes à rejouer. Une fonction qu'aucune règle ne classe impose le parcours complet. |

## Places de jeu et lancement

| Fichier | Rôle |
|---|---|
| `jeton.sh` | `jeton.sh COMMANDE…` attend une place libre avant de lancer un jeu : 5 places, 2 quand Nicolas joue (dossier `partie-*` ou Dolphin sans profil d'agent). Tuer le jeton tue le jeu ; une place orpheline est libérée. `JETON_MAX` force un nombre fixe pour les tests. |
| `test_parcours_jeton.sh` | Test du jeton sans lancer de jeu, joué avant chaque publication : la commande meurt avec le jeton, la place est rendue, une étape sans place échoue au bout du délai et aucun jeu orphelin ne part ensuite. |
| `run.sh` | Lance un build du port dans un environnement propre, garde son journal et son résultat. La limite de temps se compte en temps de jeu : sous 57 images/s, une seconde ne compte qu'en partie (plafond 3 fois la limite). Pas d'audio ni de sortie standard gardés par défaut. Échantillon de pile si la limite est atteinte. |
| `copie.sh` | Copie légère (clones APFS) du dossier de travail pour une session, sans les runs, avec un seul build. Réécrit les chemins pour que les scripts de la copie travaillent dans la copie, sauf les jetons, partagés. Refus sous 20 Go libres ; les scripts de publication ne sont pas copiés. |

## Mesure et ménage

| Fichier | Rôle |
|---|---|
| `compare_ppc.py` | Compare les fonctions d'un objet PowerPC compilé par CodeWarrior aux octets du DOL d'origine. Seuls les champs remplis par le lieur sont masqués, d'après les relocations de l'objet. Aucun résultat n'est déduit quand une donnée manque. C'est le cœur du banc de comparaison. |
| `dedupe_clones.py` | Trouve les fichiers identiques et, avec `--apply`, en fait des clones APFS qui partagent leurs blocs. Chaque clone est revérifié par SHA-256 ; aucun fichier ne disparaît. |
| `menage.py` | Déplace vers la Corbeille ce qui se régénère (vieux runs, builds, caches, `audio.raw`), en gardant les plus récents et une liste protégée. Sans `--go`, n'affiche que le bilan. |

## Comparaison avec Dolphin

| Fichier | Rôle |
|---|---|
| `dolphin_input.py` | Envoie des commandes de manette à Dolphin par son tuyau nommé (`PRESS_A`, `SET_MAIN_…`, pauses `w0.7`). |
| `dolphin_window.swift` | Donne le numéro de la fenêtre d'un programme (Dolphin par défaut), pour capturer cette fenêtre et pas celle qui est devant. |
| `dfilm.sh` | Film du vrai jeu dans Dolphin : lance Dolphin sous jeton avec un profil d'agent, joue une route d'entrées, garde une image sur 15 de `DumpFrames` (marche écran verrouillé) et le son, note l'heure de chaque image et des marques de la route. |
| `pfilm.sh` | Film du port : lance un build sous jeton, récupère l'image affichée toutes les 30 images (`PETARI_XFB_DUMP`, marche écran verrouillé), la convertit en JPEG et note pour chaque image la dernière trace de scène du journal, pour l'alignement avec Dolphin. |
