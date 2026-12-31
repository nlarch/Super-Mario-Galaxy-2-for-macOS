# Méthode de travail — en vigueur depuis le 30 octobre 2026

Nicolas a demandé d'alléger le projet et son orchestration. Ces règles priment sur les textes plus anciens, y compris dans `AGENTS.md`.

Constat qui les motive : le programme du jeu pèse 7,5 Mo et Cactus tient en 21 lignes, mais le projet occupait 34 Go, 80 lots attendaient une intégration et chaque tour renvoyait 300 000 à 400 000 tokens de contexte. Aucun acteur n'a encore été créé depuis les vraies données du niveau.

## 1. Un seul cap
- **Fin du projet fixée par Nicolas le 5 novembre 2026, précisée le 7 :** tout le jeu de base avec un seul niveau ouvert. Intro complète (logo, titre, fichiers, prologue), niveau 1, retour au vaisseau, carte, et la boucle continue (on peut revenir au niveau) ; les autres galaxies restent fermées. Puis on met le projet en bon état, on archive, et on supprime le reste.
- Objectif de Nicolas depuis le 2 novembre 2026 : une V1 avec l'intro de base, le vaisseau où l'on choisit les niveaux, et le seul premier niveau disponible. Chaque mise à jour ajoute ensuite des niveaux. Étape en cours : `IslandFleetGalaxy`, départ, étoile, sortie.
- Ne porter une nouvelle famille d'ennemis que si cette mission en a besoin.
- Avancer par tranche complète jusqu'à un résultat qu'on peut lancer et regarder.

## 2. La preuve par défaut : la comparaison au jeu
- Compiler pour Wii et comparer aux octets du DOL : `native/tools/matching/compare_ppc.py`.
- Fonction à 100 % : acceptée sans revue ni reçu.
- Fonction en dessous de 100 % : regarder uniquement l'écart et noter sa cause.
- Revue indépendante réservée à ce que ce test ne couvre pas : intégration, mémoire et code propre au Mac.
- Le banc se calibre avec un témoin à 100 % et un contrôle négatif. Une compilation ratée n'est pas un 0 %.

## 3. Git plutôt que des copies
- Une version rejetée vit dans l'historique Git, pas dans un dossier conservé à vie.
- Plus de dossiers `state-before-*`, ni de gels et de reçus par lot.
- Un seul arbre de sources et des branches, au lieu d'un espace privé par agent.

## 4. Budget disque
- Ne rien lancer de lourd sous 5 Go libres. iCloud a refusé de redescendre des fichiers à 2,3 Go et fonctionnait à 5,3 Go.
- Les builds sont jetables et se régénèrent.
- Un run conserve son journal et son résultat. Une capture se compresse, et son cache se clone au lieu de se copier (`cp -c`).
- `native/tools/matching/dedupe_clones.py` fait partager leurs blocs aux fichiers identiques, sans en supprimer.

## 5. Contexte court
- `docs/reprise-codex.md` reste sous 6 Ko et décrit seulement l'état et la prochaine action.
- `docs/archives/` ne se lit qu'en cas de besoin précis.
- Une session par tranche, plutôt qu'une session qui accumule des centaines de milliers de tokens.

## 6. Automatisations
- Les trois automatisations Galaxy 2 sont en pause et leurs consignes décrivent encore l'ancienne méthode : les réécrire avant toute reprise.
- Pas de relance toutes les 2 minutes. Une heure au minimum, avec arrêt après deux échecs identiques, quota ou disque.

## 7. Répartition des quotas
- Claude : architecture, intégration, bugs difficiles.
- Codex : volume mécanique déjà cadré par le banc de comparaison.

## 7 bis. Travail en parallèle (2 novembre 2026)
- **Un seul écrivain dans `claude-run/` :** la session d'intégration. Les autres travaillent sur une copie APFS et livrent un patch, testé sur la copie.
- **Le lanceur ne change que par `claude-run/publier.sh BUILD` :** le parcours automatique doit être entièrement PASS. Une étape non testée bloque. Le plantage du tuyau de c140 a été trouvé par Nicolas : ça ne doit plus arriver.
- **Publication rapide (8 novembre) :** `claude-run/publier-rapide.sh BUILD` publie sur les deux lanceurs. Il ne rejoue que les groupes touchés par les fonctions changées depuis le build de `jouer-v1.command` (`empreinte.py`, `choix-etapes.py`). Une fonction qu'aucune règle ne classe impose le complet, et le complet est aussi imposé une fois par 24 h. Le complet ne rejoue rien en double. Mesuré sur c186 : le parcours V1 complet dure 47 min, dont 25 pour la boucle, et le normal 14 min ; `publier-v1.sh` rejouait le normal déjà passé. Limite : une constante ou une donnée changée seule n'est pas vue. Le complet quotidien la rattrape. Le soir du 8 novembre, deux corrections. L'empreinte compare désormais `X.cpp.o` (l'objet d'origine) à `X.o` (le même objet recompilé par patches.py) : avant, c'était 193 faux « hors règles » de c187 à c190, contre 16 vrais après. Et les parcours normal et V1 tournent maintenant en même temps (2 places sur 3).
- **Une attente doit avoir une preuve et une condition d'échec :** tâche en arrière-plan confirmée, durée limite, coupure sur un plantage ou une boucle. Pas de tour terminé sur une attente non vérifiée.
- **Depuis le 8 novembre (accord de Nicolas) : 3 places de test quand il ne joue pas, 1 quand il joue.** `jeton.sh` détecte sa partie (dossier `claude-run/partie-*` ou Dolphin sans `dolphin-user`). `run.sh` compte la limite d'un test en temps de jeu : sous 57 images/s, une seconde ne compte qu'en partie, avec un plafond de 3 fois la limite. Plus d'une session à la fois est permis.
- **Ancienne règle (2 novembre) : au plus 2 jeux ouverts sur le Mac, toutes sessions confondues :** lancer par `claude-run/jeton.sh COMMANDE...`, binaire attendu directement, pas `open -g`. Charge de 131 mesurée le 2 novembre avec 6 Petari. Le parcours est en série.
- **Portage (décision du 2 novembre) :** projet privé, jamais publié ni poussé sur un dépôt public. On écrit du code Mac à partir du comportement observé et de l'analyse du jeu, pas une transcription fichier par fichier. On ne vise plus l'identité octet par octet pour du code neuf. Le banc reste un outil de mesure et de correction ponctuelle. Une session qui refuse une reconstruction n'est pas relancée dessus.
- **Disque :** copie par `claude-run/copie.sh DOSSIER [BUILD]`, jamais `cp -R claude-run`. Pas d'`audio.raw` ni de `stdout.log` par défaut dans un test. Ménage par `native/tools/diag/menage.py --go`, qui déplace vers la Corbeille ce qui se régénère. Une copie finie est libérée dès que son patch est livré.
- **Plafond disque (3 novembre) :** le projet ne doit jamais laisser moins de 25 Go libres au Mac de Nicolas. Chaque session garde au plus 2 Go dans son dossier, 2 builds, et passe à la Corbeille ses runs et copies dès que la preuve est notée. `copie.sh` refuse sous 20 Go libres. Toute nouvelle copie est légère.
- **Suppression directe (8 novembre, accord de Nicolas) :** la Corbeille ne libère rien tant qu'il ne la vide pas. Elle s'est remplie deux fois le même jour (21 puis 22 Go), et deux publications ont été bloquées. On **supprime** donc directement ce qui se régénère : les builds qui ne sont sur aucun lanceur, les copies livrées, les runs jugés (journal gardé compressé dans `preuves/`). On ne supprime jamais les sources, les patchs, les sauvegardes, les captures de référence, ni rien dans `orchestrator/` ou `disc/`.
- **Avant tout ménage :** vérifier qu'aucun lien des disques de travail (`disc/`) ne pointe vers ce qu'on déplace. Le 5 novembre, déplacer les vieux tests Codex a emporté le vrai `SMR.szs` et bloqué tous les jeux jusqu'à sa réextraction depuis l'image.
- **Nicolas :** il teste pendant des moments de débogage prévus, regroupés, avec une liste courte par build. Hors de ces moments, aucune session ne l'attend : elle passe au travail suivant et note ce qu'elle voudrait lui faire vérifier.
- **Priorités :** données (BCSV), puis vrai jeu dans Dolphin, puis DOL, puis banc. Les chantiers viennent de `docs/carte-fidelite.md` et de la mesure du banc.
- **Avant de lancer une session :** chantier prioritaire, zone sans recouvrement, critère de fin vérifiable. Lire les limites avec l'outil d'usage avant d'en relancer plusieurs.

## 8. Pièges connus de ce Mac
- `/usr/local/bin/timeout` est en Intel et fait hériter cette architecture. Lancer les outils avec `arch -arm64`.
- Ne jamais créer de dépôt Git dans `~` : Codex Desktop y a lancé `git add` jusqu'à saturer le disque.
- En zsh, une variable contenant plusieurs mots ne se découpe pas.
- REA 6.8.0 en ligne de commande rejette le format `gamecube-dol`. Utiliser Ghidra en direct, sur une copie de `galaxy2-analyse` (commande dans `docs/reprise-codex.md`).
- Les outils restent hors iCloud : iCloud reprend les fichiers quand le disque est bas.
