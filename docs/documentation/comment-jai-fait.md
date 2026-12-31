# Comment j'ai fait

Récit du projet, du 14 octobre au 12 novembre 2026, et de l'évolution de la méthode. À chaque étape : ce qui ne marchait pas, ce qui a été changé, et pourquoi. Les chiffres viennent des documents du dépôt (`docs/`), des journaux de publication (`claude-run/publier*.log`), des notes des sessions et de la note du vault.

Vocabulaire, une fois pour toutes :
- **DOL** : le programme exécutable du jeu Wii d'origine. C'est la référence absolue.
- **Port** : le programme Mac (appelé « Petari » dans les fichiers, du nom de la décompilation de *Galaxy 1* dont il part).
- **Build `cNNN`** : une version compilée du port. Il y en a eu un peu plus de 200.
- **Parcours** : la suite de tests où le port est lancé, joue seul (entrées scriptées) et vérifie ce qui se passe dans ses journaux.
- **Lanceurs** : les deux raccourcis de Nicolas, `jouer-niveau-diagnostic.command` (le niveau seul) et `jouer-v1.command` (le jeu depuis le début).

---

## 1. Les débuts avec Codex : une usine trop lourde (14 – 30 octobre)

**Ce qui a été construit.** Le 14 octobre, le projet démarre comme un atelier de rétro-ingénierie : vérification de l'image disque fournie, du DOL, mise en place de Ghidra et de la chaîne de compilation Wii (compilateurs CodeWarrior, `objdiff`). Le 15 octobre, Codex construit un **orchestrateur** complet ([`methode/orchestrateur.md`](methode/orchestrateur.md)) : des plans JSON relus avant exécution, un coordinateur qui distribue des tâches à jusqu'à quatre « travailleurs » (modèles Luna, Sol, Astra), des validations déterministes, des revues indépendantes, une sandbox sans réseau, une base SQLite, et un tableau de bord local cliquable depuis le Dock ([`methode/pilotage-quotidien.md`](methode/pilotage-quotidien.md)). Le 16 octobre, Mario s'affiche texturé et animé dans une scène native ; Nicolas teste une scène au clavier.

**Ce qui ne marchait pas.** Au 30 octobre, le bilan est sévère (chiffres de [`methode/methode.md`](methode/methode.md)) :
- le programme du jeu pèse 7,5 Mo, mais le projet occupait **34 Go** ;
- **80 lots** attendaient une intégration ;
- chaque tour de travail renvoyait **300 000 à 400 000 tokens** de contexte ;
- **aucun acteur** n'avait encore été créé depuis les vraies données du niveau (dernier essai, V111 du 24 octobre : 24 s, refus sur un objet `RestartObj`, aucun acteur créé) ;
- les 31 Go de sources privées n'avaient **aucune sauvegarde**.

Puis tout s'est arrêté : à partir du 28 octobre au soir, **312 relances automatiques** ont échoué sur la limite de quota de Codex, et le disque est tombé entre **1,3 et 2,9 Go libres**. Cause trouvée le 30 octobre : un dépôt Git vide créé par erreur dans le dossier personnel (`~/.git`) où Codex Desktop lançait `git add` en boucle (29 Go).

**Pourquoi c'était lourd.** Chaque tâche produisait des gels de fichiers, des reçus, des copies privées par agent et des revues croisées. La preuve était documentaire (« revue GO ») plutôt que mesurée. Et rien ne se voyait à l'écran.

## 2. Le passage à Claude Code et l'allègement du 30 octobre

Le 30 octobre, Nicolas passe le projet à Claude Code. Les trois automatisations Codex sont mises en pause (19 h 37). La méthode est réécrite dans [`methode/methode.md`](methode/methode.md), qui prime depuis sur tout le reste :

| Avant | Après | Pourquoi |
|---|---|---|
| Plusieurs objectifs ouverts | **Un seul cap** : la première mission de `IslandFleetGalaxy`, départ, étoile, sortie | Avancer par tranche complète jusqu'à quelque chose qu'on peut lancer et regarder. |
| Preuve par revue et reçus | **Preuve par la comparaison au jeu** : compiler pour Wii et comparer aux octets du DOL | Une fonction à 100 % est acceptée sans revue ; sous 100 %, on ne regarde que l'écart. |
| Dossiers `state-before-*`, gels, reçus par lot | **Git** et des branches | Une version rejetée vit dans l'historique, pas dans une copie gardée à vie. |
| Pas de limite de disque | **Budget disque** : rien de lourd sous 5 Go libres, builds jetables, clones APFS | Le disque plein avait bloqué iCloud et tout le reste. |
| Reprise de plusieurs centaines de Ko | **Contexte court** : `reprise-codex.md` sous 6 Ko, archives lues seulement au besoin | Une session par tranche plutôt qu'une session qui accumule. |

Le soir même, le premier commit en deux semaines met le travail sous Git.

**Le banc de comparaison au DOL.** Premier résultat mesuré le 30 octobre : une petite famille d'ennemis (Cactus) recompilée donne **8 fonctions sur 8 et 384 octets sur 384** identiques au DOL. Le banc est calibré avec des témoins à 100 % et un contrôle négatif, et une compilation ratée n'est jamais comptée comme 0 %. Le 2 novembre, il couvre **26 lots sur 26 compilés, 1 071 fonctions exactes sur 1 250**. Il a aussi trouvé ses propres erreurs : le premier rapport annonçait 168 remplacements d'appels, dont 144 étaient de fausses associations ; il en restait 9 réels. Outil : [`outils/compare_ppc.py`](outils/compare_ppc.py).

## 3. Le vrai niveau à l'écran (31 octobre – 1er novembre)

Le changement décisif : un **mode diagnostic** qui exécute le vrai placement des objets du niveau à partir des données du disque. Le 31 octobre au matin, 256 objets sont créés. Le même jour, après le portage d'après le DOL des Lumas qui révèlent les étoiles de lancement et des fleurs grimpantes, **Nicolas joue la première mission d'une traite, du départ à l'étoile, en 196 s, sans plantage** (build c69). Le boss DinoPackunBaby suit dans la journée (c84) et Nicolas le bat à la manette.

Le 1er novembre, le **vrai jeu tourne dans Dolphin** à côté du port : un patch mémoire dépose Mario au début du niveau, des entrées sont envoyées par un tuyau nommé, des captures sont prises par fenêtre. On compare le combat du boss à l'œil, image par image. Dolphin devient la référence de comportement, le DOL la référence de code.

## 4. L'équipe orchestrée et la règle d'un seul écrivain (2 novembre)

À partir du 2 novembre, le travail est découpé en **chantiers** confiés chacun à une session Claude séparée : Lumas, lanceurs, messages, banc, son, carte de fidélité, puis la V1 (intro, vaisseau, carte). Une session « pilote » les lance et les coordonne (détail dans [`orchestration.md`](orchestration.md)).

**Ce qui a cassé tout de suite.**
- **Plusieurs écrivains dans le même dossier.** Des sessions modifiaient `claude-run/`, le dossier qui produit les builds, en même temps.
- **Trop de jeux ouverts.** Le 2 novembre, 6 instances du port ont fait monter la charge du Mac à 131.
- **Un jeu de Nicolas tué.** Une session a fermé un Dolphin qu'elle croyait oublié par un agent : Nicolas y jouait.
- **Un plantage trouvé par Nicolas** (à l'entrée d'un tuyau, c140) qu'aucun test n'avait vu.

**Ce qui a été changé.**
- **Un seul écrivain dans `claude-run/` : la session d'intégration.** Les autres travaillent sur une copie légère (clone APFS par [`outils/copie.sh`](outils/copie.sh)) et livrent un **patch testé sur leur copie**, avec une note de livraison.
- **Le lanceur ne change que par `publier.sh BUILD`** : le parcours automatique doit être entièrement PASS ; une étape non testée bloque.
- **Jetons de jeu** ([`outils/jeton.sh`](outils/jeton.sh)) : tout jeu passe par un jeton qui limite le nombre de jeux ouverts sur le Mac, et tuer le jeton tue le jeu.
- **Un Dolphin n'est fermé que s'il porte le profil d'un agent** (`-u .../dolphin-user`) ; sinon il appartient à Nicolas.
- **Décision de portage** : projet privé, jamais publié ; on écrit du code Mac d'après le comportement observé et l'analyse du DOL, sans viser l'identité octet par octet pour du code neuf. Le banc reste un outil de mesure.

## 5. Les gardes de disque (3 – 8 novembre)

**Ce qui ne marchait pas.** Le 3 novembre, le disque tombe à **10 – 13 Go libres** : chaque session gardait une copie complète de `claude-run` et tous ses runs. Nicolas : il a d'autres choses à faire sur son Mac. Le 5 novembre, un ménage déplace à la Corbeille de vieux tests… dont un lien emportait la vraie archive `SMR.szs` du disque de travail : plus aucun jeu ne démarrait jusqu'à sa réextraction. Le 8 novembre, la Corbeille se remplit deux fois dans la journée (21 puis 22 Go) et bloque deux publications, parce qu'elle ne libère rien tant que Nicolas ne la vide pas.

**Ce qui a été changé.**
- **Plafond : jamais moins de 25 Go libres** sur le Mac. Chaque session garde au plus 2 Go et 2 builds. `copie.sh` refuse sous 20 Go. Les scripts de publication refusent de partir sous 27 Go et arrêtent tous les jeux sous 25 Go, vérifié toutes les 5 s.
- **Pas d'`audio.raw` ni de `stdout.log` par défaut** dans un test ([`outils/run.sh`](outils/run.sh)).
- **Vérifier les liens du disque de travail avant tout ménage.**
- **Suppression directe** (accord de Nicolas, 8 novembre) de ce qui se régénère : builds hors lanceurs, copies livrées, runs jugés (journal gardé compressé). Jamais les sources, patchs, sauvegardes, captures de référence.
- Outils : [`outils/menage.py`](outils/menage.py), [`outils/dedupe_clones.py`](outils/dedupe_clones.py) (fait partager leurs blocs aux fichiers identiques, sans rien supprimer).

## 6. Les tests de Nicolas, puis la fin fixée (3 – 7 novembre)

Les parties de Nicolas ont trouvé de vrais bugs que le parcours ratait : une étoile qu'on pouvait prendre trop tôt (affichée en jaune au lieu de verte), le plantage d'un îlot. Mais dépendre de lui ne tenait pas. Sa consigne (3 novembre) : ses retours aident, mais **ce n'est pas à lui de repérer les écarts** ; c'est aux sessions de comparer au vrai jeu. Il teste pendant des **moments de débogage prévus**, avec une liste courte par build, et aucune session ne l'attend entre deux.

Un critère de test faux a aussi été corrigé avec son accord (4 novembre) : l'étape du téléporteur exigeait 1 800 images sur l'îlot, impossible dans le vrai jeu (minuteur de 1 200 images, retour forcé).

Le 5 novembre, Nicolas fixe la fin du projet, précisée le 7 : **tout le jeu de base avec un seul niveau ouvert** (intro complète, prologue, niveau 1, retour au vaisseau, carte, boucle), puis mise en bon état, archive et suppression du reste ([`methode/archive-finale.md`](methode/archive-finale.md)).

## 7. La publication par parcours automatique (2 – 8 novembre)

**Première forme.** `publier.sh` puis `publier-v1.sh` jouent tout le parcours en série. Mesuré sur c186 : **le parcours V1 complet dure 47 min, dont 25 pour la boucle, et le parcours normal 14 min** ; `publier-v1.sh` rejouait en plus le normal déjà passé. Le 7 novembre, deux blocages d'affichage au lancement (une image restée 898 s en attente) font refuser le V1 de c183.

**Publication rapide (8 novembre).** [`outils/publier-rapide.sh`](outils/publier-rapide.sh) ne rejoue que ce que les changements touchent :
- [`outils/empreinte.py`](outils/empreinte.py) calcule une empreinte du code machine de chaque fonction du build (en masquant ce qui bouge quand le binaire se réorganise) et liste les fonctions changées depuis le build en place ;
- [`outils/choix-etapes.py`](outils/choix-etapes.py) range chaque fonction changée dans un domaine (sons, carte, prologue…) et en déduit les groupes d'étapes à rejouer ;
- **règle de prudence** : une fonction qu'aucune règle ne classe impose le parcours complet, et le complet est imposé au moins une fois par 24 h.

**Ce qui n'allait pas, corrigé le soir même.** L'empreinte comparait mal les objets recompilés par les patchs : **193 faux « hors règles »** de c187 à c190, contre **16 vrais** après correction. Et les parcours normal et V1, joués l'un après l'autre, tournent désormais en même temps.

**Limite connue, assumée** : une constante ou une donnée changée seule n'est pas vue ; le complet quotidien la rattrape.

Le même jour, [`outils/run.sh`](outils/run.sh) compte la limite de temps d'un test **en temps de jeu** : sous 57 images/s, une seconde ne compte qu'en partie (plafond 3 fois la limite). Sinon, un Mac chargé faisait échouer les tests par manque de temps. Et le nombre de places de jeu passe à 3 quand Nicolas ne joue pas, 1 quand il joue (puis 5 et 2 le 10 novembre, à sa demande : « beaucoup plus que 3 »).

## 8. La publication en parallèle et détachée (9 – 11 novembre)

**Ce qui ne marchait pas.** Une publication complète en série prenait **7 340 s** (c192, 2 h). Une première version parallèle (9 novembre) n'avait jamais tourné.

**Reprise du 11 novembre** par une session dédiée ([`outils/publier-rapide2.sh`](outils/publier-rapide2.sh), [`outils/parcours-v1-parallele.sh`](outils/parcours-v1-parallele.sh)). Elle a trouvé sept défauts dans la version du 9 novembre, dont :
- **la copie du parcours avait dérivé** : il lui manquait une étape ajoutée la veille, et elle aurait publié sans elle. La copie est maintenant **régénérée** automatiquement à chaque lancement ;
- **le nettoyage d'une chaîne détruisait les runs des chaînes voisines** encore en cours de jugement : faux FAIL. Chaque chaîne ne nettoie plus que ses propres dossiers ;
- **un arrêt ne tuait que les enfants directs** et laissait des jeux vivants. Tous les descendants sont tués ;
- une chaîne tuée était comptée comme réussie. Elle donne maintenant une ligne `ARRET`.

Le parcours V1 est découpé en un socle puis **4 chaînes équilibrées** (30 à 37 min chacune), plus le parcours normal : 5 jeux au plus, les 5 places du jeton. Résultat mesuré : **c204 publié en 4 359 s, 0 FAIL**, au lieu de 7 340 s en série.

**Publication détachée.** [`outils/publie2-garde.sh`](outils/publie2-garde.sh) lance la publication en arrière-plan (`nohup`), indépendante de la session qui l'a armée, et la surveille :
- elle ne part qu'avec plus de 35 Go libres, aucun autre jeu ouvert, et la session macOS déverrouillée ;
- elle peut attendre que Nicolas ait fini de jouer (10 min sans jeu), ou partir sur un signal (`touch feu-BUILD`) ;
- elle coupe tout si l'écran s'éteint ou si un jeu reste au-dessus de 100 ms par image pendant 2 min (gel).

**Un piège trouvé en route.** c205 a tourné en série (9 009 s) : un film Dolphin d'une session avait été pris pour une partie de Nicolas. La règle est devenue : un Dolphin compte comme Nicolas seulement s'il n'a pas de profil d'agent, et le mode parallèle est réévalué avant chaque chaîne. c206 a été le premier vrai passage à 4 chaînes ensemble (4 980 s).

## 9. Montrer plutôt que faire tester (9 novembre)

Le 9 novembre, Nicolas joue le niveau 1 sur c192 sans trouver de bug. Sa consigne : à terme, **qu'on lui montre le jeu** (captures, courtes vidéos du parcours automatique) plutôt que de tester lui-même, sauf pour un point qu'aucun test ne couvre.

## 10. La comparaison systématique à Dolphin (11 – 12 novembre)

Le 11 novembre, Nicolas demande une comparaison complète du port au vrai jeu. Une session dédiée filme les deux jeux sur les mêmes moments : prologue, niveau 1, boss, vaisseau, carte ([`methode/ecarts-dolphin.md`](methode/ecarts-dolphin.md)).

**Ce qui ne marchait pas.**
- **Faux positifs.** Les premières comparaisons mettaient côte à côte des images qui ne montraient pas le même instant. Exemple : le village « sans Bowser » du port était pris *après* la démo de Bowser, l'image Dolphin *avant*. D'autres écarts venaient des réglages de test eux-mêmes : le Luma de départ « absent » du niveau 1 était retiré par une option de test (`SKIP=Tico`), et la bande blanche à l'éclosion de l'œuf venait d'une téléportation directe sur le boss, que le vrai chemin n'a pas.
- **Écran verrouillé.** Les captures de fenêtre échouent quand le Mac est verrouillé (« could not create image from window »), c'est-à-dire la nuit.

**Ce qui a été changé.**
- **Règle d'alignement du pilote** : les deux films sont calés sur le même événement de trace (écran affiché, légende, début de démo, changement de scène), et un écart n'est gardé que s'il se voit sur **au moins trois images de chaque côté** autour de cet événement. Sur les écarts trouvés avant la règle, quatre seulement ont tenu.
- **Images écrites par les jeux eux-mêmes** : `DumpFrames` pour Dolphin (une image sur 15 gardée), et pour le port la lecture directe de l'image affichée (`PETARI_XFB_DUMP`, une sur 30), qui marchent écran verrouillé. Outils : [`outils/dfilm.sh`](outils/dfilm.sh), [`outils/pfilm.sh`](outils/pfilm.sh).
- Chaque écart est adressé à la session qui tient la zone, avec sa gravité.

## 11. Clôture (11 – 12 novembre)

c208 est publié le 11 novembre à 23 h 30. Son **archive de clôture** (596 Mo) recompile le build seule, dans une sandbox sans réseau et sans le reste de l'atelier : **0 fonction changée sur 53 708**. C'est la preuve qu'aucune dépendance utile ne sera jetée au ménage final.

Pour la dernière nuit, la consigne du pilote à l'intégrateur : intégrer chaque lot correctif dès livraison, et publier dès 3 lots ou à 7 h au plus tard. c209 est compilé à 3 h 18 ; sa publication, coupée à 7 h 50 par l'extinction de l'écran, repart à 7 h 58 et passe en 5379 s : c209 est la dernière version publiée.

---

## Ce que je retiens

1. **Une preuve mesurée vaut mieux que dix revues.** Le banc au DOL et le parcours automatique ont remplacé les reçus et les gels.
2. **Voir le jeu tourner tôt.** Deux semaines sans rien à l'écran, puis une mission jouable en un jour une fois le vrai placement lancé.
3. **Un seul écrivain.** Les conflits ont disparu quand une seule session a pu toucher au dossier des builds.
4. **Des gardes automatiques plutôt que des consignes.** Disque, écran, gel, jeux de Nicolas : chaque incident est devenu une ligne de script qui l'empêche.
5. **Comparer au vrai jeu, avec une règle.** Sans alignement sur un même événement, la moitié des écarts trouvés étaient faux.
