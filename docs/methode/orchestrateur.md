# Orchestrateur Galaxy 2

Le moteur prend maintenant en charge les leçons persistantes après réussite vérifiée, les reprises bornées d’erreurs réseau temporaires, et les jalons enchaînés sur un arbre privé déjà validé (`base_run`). Le plan courant [`j3d-static-model-v1.json`](../orchestration/plans/j3d-static-model-v1.json) part de la campagne privée v3 et traite INF1, JNT1, DRW1, SHP1 puis leurs références croisées sur les modèles Coin, Kuribo et Mario.

Nicolas a explicitement autorisé le lancement de ce plan après sa préparation. La commande directe du moteur n’a pas d’échéance globale ; elle garde le contrôle de qualité des validateurs et la limite du fournisseur. Le cockpit reste secondaire.

Le besoin Mac commande le travail : un jalon définit son résultat observable, puis chaque tâche précise pourquoi elle est nécessaire, les fonctions concernées, ses dépendances, son groupe de types et les preuves exigées. Compiler une bibliothèque, matcher une fonction Wii et afficher correctement un modèle sont trois résultats distincts.

```mermaid
flowchart LR
    A[Jalon Mac et manifeste de tâches] --> B[Coordinateur Sol]
    B --> C[Travailleur Luna ou Sol]
    B --> D[Travailleur Luna ou Sol]
    C --> E[Compilation et preuves automatiques]
    D --> E
    E --> F[Revue Sol ponctuelle]
    F --> G[Intégration Mac sérialisée]
    G --> H[État SQLite et bilan du jalon]
    E --> I[Différence, hypothèses testées, blocage]
    I --> C
```

## Fonctionnement et décisions

Le plan est un JSON relu avant exécution, pas une tâche vague « décompiler le jeu ». Le coordinateur reçoit les tâches éligibles et propose leur ordre ; l’ordonnanceur contrôle la liste, les dépendances et les conflits. Il ne laisse aucun modèle inventer une tâche exécutable ou modifier les commandes de validation. Les fonctions qui partagent une hypothèse de types doivent être réunies dans une même tâche avec `functions`, ou partager `type_group` pour être sérialisées. La découverte de nouvelles fonctions utiles conduit à réviser le plan ; ce premier moteur ne fabrique pas automatiquement un graphe fiable depuis le DOL.

Jusqu’à quatre travailleurs et quatre appels de modèle simultanés, revues comprises. Le coordinateur est appelé avant un lot éligible puis attend sa fin. Les compilations, extractions et comparaisons sont des processus déterministes. Aucun travailleur ne dispose d’une capacité de création de sous-agents.

Chaque travailleur reçoit une copie des seuls fichiers explicitement listés dans `inputs` et `editable` ; pas de clonage ni de remise à zéro des arbres existants. Copies, réponses et SQLite sont dans `~/Library/Application Support/galaxy2-lab/orchestrator`, hors Documents/iCloud et hors Git. Entrées limitées à 64 MiB, contexte textuel à 120 000 caractères. Les chemins traversants, liens sortants et fichiers privés du jeu sont refusés comme sources éditables. Les validations peuvent lire une référence privée explicitement configurée.

Une tâche ultérieure peut déclarer `base_run` : le moteur refuse une base incomplète, non terminée, d’un autre backend ou dont le checkpoint source a vieilli. Il copie dans le nouvel arbre privé uniquement les fichiers explicitement requis par le plan, en privilégiant les versions précédemment validées. Le dépôt canonique reste inchangé.

Le modèle renvoie des propositions d’édition structurées. Le moteur applique seulement les chemins autorisés dans sa copie. Il exécute les validations, demande une revue seulement après leur réussite, vérifie que les sources revues sont restées identiques, puis exécute les contrôles natifs. Les outils et exécutables candidats tournent sous `sandbox-exec` : écritures limitées à la copie, réseau interdit, répertoire temporaire privé. Si cette sandbox est indisponible, les commandes sont refusées. Les références sont hashées avant/après les contrôles ; les empreintes des sources revues sont conservées dans SQLite, hors de portée du candidat. L’intégration est sous verrou : les empreintes des fichiers et en-têtes d’entrée doivent encore correspondre à la source de départ. Un changement d’une autre session bloque l’intégration au lieu d’être écrasé. **L’intégration assemble les résultats dans un arbre privé `runs/ID/integration` et produit `accepted.patch` ; elle n’écrit jamais dans les sources partagées.** Les tâches dépendantes lisent cet arbre privé. `integrated` signifie validé/assemblé dans cet espace, et `source_applied` reste `false`. Un patch ne vaut pas une application au dépôt. Aucun commit, push ou changement upstream automatique.

L’écriture de plusieurs fichiers n’est pas une transaction de système de fichiers. Le journal `applying` enregistre les empreintes avant/après ; une interruption exige inspection et réconciliation, sans reprise automatique de cette écriture. Les sources isolées et les preuves restent disponibles. Le checkpoint de tous les fichiers d’entrée est vérifié avant reprise et avant tâche ; une base modifiée impose un run révisé. Le rapport expose `source_checkpoint_current` pour ne pas présenter une preuve ancienne comme actuelle. Les verrous de `.local/orchestrator-locks` sont communs aux runs du même dossier ; les autres programmes n’honorent pas nécessairement ces verrous, d’où les contrôles d’empreintes.

## Modèles et limites mesurables

`orchestration/policy.json` configure Luna → Sol → Astra ; coordinateur/revue Sol. Identifiants testés par une courte inférence via Codex CLI 0.162.1 connecté à ChatGPT : `gpt-6-luna`, `gpt-6.1-sol`, `gpt-6-astra`. Un catalogue seul n’est pas une preuve d’accès. Le test du backend à sortie JSON structurée a également répondu.

Une tâche `complexity: complex` démarre sur Sol ; `structural` sur Astra. Une erreur de compilation consomme un essai mais ne déclenche pas immédiatement une escalade : il faut une stagnation persistante. Un worker qui répond `blocked` déclenche maintenant une reprise avec le blocage, les faits et les diagnostics comme transfert ; le moteur monte de Luna à Sol puis Astra, et arrête la tâche après trois blocages. Un blocage réellement externe reste terminal. Le paquet contient le code actuel et les preuves bornées, pas l’historique brut.

Les erreurs Codex ne sont réessayées que si leur diagnostic correspond à un timeout ou à une panne temporaire connue (réseau, 429, 5xx, surcharge), avec trois reprises maximum et attente exponentielle. Une erreur d’authentification ou de quota n’est pas relancée. En mode sans plafond de tokens, un usage inconnu est signalé mais ne coupe pas la suite ; avec un plafond de tokens, le moteur s’arrête car il ne peut plus le garantir.

La table SQLite `lessons` conserve uniquement une association vérifiable : contrôles déterministes échoués, puis contrôles réussis, revue approuvée et intégration privée. Les tâches suivantes du même `type_group` reçoivent au plus trois résumés de ces épisodes et les hash des fichiers acceptés. Le moteur n’enregistre pas comme savoir une explication simplement proposée par un modèle.

Le backend utilise exclusivement `codex exec` et la connexion ChatGPT existante, avec configuration utilisateur ignorée, sous-agents et shell désactivés, sandbox en lecture seule et réponse JSON. Les clés API et overrides hérités ne sont pas transmis. Aucune implémentation d’API séparément facturée ni bascule silencieuse. Les commandes de validation proviennent du manifeste de confiance, jamais de la sortie du modèle. Les efforts de raisonnement sont configurables par rôle : medium pour Luna et le coordinateur, high pour les escalades et la revue. Les outils installés et la bibliothèque standard Python suffisent ; aucun framework externe ajouté.

Les campagnes réelles peuvent supprimer les plafonds globaux d’appels, de tâches et de tokens (`null`) et le CLI direct n’impose pas de limite de durée de run. `timeout_seconds` reste une limite par appel. Sans plafond de temps, le moteur ne s’arrête pas à une échéance ; il s’arrête quand toutes les tâches du plan sont terminées ou qu’un blocage terminal survient. Les erreurs transitoires ont leur propre petit budget de reprise. `max_output_tokens` est une requête de configuration, sans promesse d’application serveur. Les tokens en cache restent des tokens observés ; ne pas déduire leur incidence sur le quota d’abonnement.

Le bilan compte les appels du coordinateur et de revue autant que ceux des travailleurs, et sépare résultats acceptés, intégrés, bloqués et validation du jalon. Les champs euros et pourcentage du quota restent `null`. Un résultat simulé porte toujours `backend: simulated` et aucune consommation réelle inventée. La mesure utile est le total observé pour obtenir un résultat intégré qui débloque le jalon ; un compteur de fonctions n’est pas une preuve de progrès Mac.

## Commandes

Depuis `/Users/nico/Documents/GitHub/galaxy2-lab` :

```sh
.venv/bin/python -m orchestrator doctor
.venv/bin/python -m orchestrator demo
.venv/bin/python -m unittest discover -s tests/orchestrator -v
.venv/bin/python -m orchestrator validate-plan chemin/plan.json
.venv/bin/python -m orchestrator status IDENTIFIANT
```

`demo` utilise des propositions scriptées, trois tâches originales minuscules, Clang ARM64, de vraies validations et une vraie intégration dans un dossier synthétique séparé. Il ne consomme aucun appel de modèle et ne touche au jeu. Il exerce le parallélisme, une escalade puis un lien natif dépendant des deux composants.

Le lancement réel exige `run PLAN --policy orchestration/policy.json --activate-campaign`. Sans le dernier argument, le programme refuse avant tout appel. `--resume ID` accepte seulement le même plan et backend, conserve les résultats intégrés et ne relance pas les tâches terminales. Le moteur n’invente toujours pas de tâches après épuisement du manifeste. Un `base_run` prépare une suite cohérente, mais le plan de suite doit être rédigé et validé avant son exécution. Une tâche bloquée conserve ses preuves et ne redémarre pas en boucle après un échec terminal.

## Contrat d’un manifeste exécutable

Racine : `version: 1`, `milestone: {id, acceptance}`, `tasks: [...]`. Chaque tâche porte :

- `id`, `mac_need`, `acceptance` : identité et lien au jalon Mac ;
- `functions` et `type_group` : fonctions regroupées et hypothèse de types partagée ;
- `inputs` et `editable` : fichiers précis relatifs au dépôt, sans glob ni dossier implicite ;
- `depends_on`, `priority`, `complexity` : dépendances, priorité, niveau de départ ;
- `base_run` (optionnel, à la racine du plan) : run terminé dont les artefacts privés acceptés servent de point de départ ;
- `validators` puis `native_checks` : commandes et comparaisons de confiance, exécutées dans la copie isolée.

Les exécutables peuvent être absolus pour réutiliser les installations. `{workspace}` désigne la copie courante. **Les commandes doivent écrire leurs produits dans cette copie, jamais dans les dossiers natifs ou Wii utilisés par une autre session.** Les entrées nécessaires aux recettes (en-têtes, CMake, patches, références textuelles) doivent être énumérées. La photographie native existante n’est pas importée aveuglément dans un plan.

Types de contrôles :

- `wii` : `argv`, `compiler_version`, `recipe_source` obligatoires ; reprendre la version et les options exactes du composant dans Garigari ;
- `exact` : `candidate`, `original` ; option `section: .text` pour ELF32 big-endian sans relocations, `address` et `length` pour une plage du DOL ;
- `objdiff` : `executable`, `original`, `candidate`, `report` ; sortie diagnostique conservée, jamais acceptation seule ;
- `native` / `command` : `argv`, éventuellement `timeout_seconds` ; compilation et outils auxiliaires, sans oracle implicite. `behavior` : commande de test comportemental explicitement relue. Chaque liste de validation exige au moins un `exact` ou un `behavior`, et chaque échec bloque. Un simple changement d’étiquette ne transforme pas un test vide en preuve : le manifeste et le test appartiennent au contexte de confiance revu avant campagne. Le code de sortie et les diagnostics constituent des preuves de ce test précis, pas d’une équivalence complète.

Ne pas comparer directement un ELF entier au DOL : les conteneurs et adresses diffèrent. Les relocations imposent une comparaison liée ou des tests comportementaux appropriés. Les fichiers de référence originaux, objets et exports Ghidra restent privés.

## Objectif natif — précision de Nicolas le 15 octobre 2026

Le fonctionnement fidèle sur Mac est le critère principal, pas un matching Wii universel. Une tâche peut choisir un oracle comportemental revu ; une amélioration de bug/mémoire/performance/rendu doit avoir une référence, une mesure et des tests de non-régression. Le worker suit le contrat préparé, sans changer les validateurs. Migration Rust par modules seulement envisagée : aucune implémentation lancée.

## Ghidra persistant

`ghidra/ExportFunction.java` exporte pseudo-C, instructions, appels/références, signature et types enregistrés pour une fonction. La commande `ghidra-export` demande `--address` et `--output` ; les chemins et le projet par défaut viennent de `orchestration/toolchain.json`. Ils restent surchargeables. Java est sélectionné automatiquement pour l’installation configurée. L’export exige une entrée exacte de fonction et inclut les octets des instructions.

L’adaptateur exige un projet enregistré, passe `-readOnly -noanalysis`, utilise un verrou propre au projet et refuse les verrous visibles d’une autre session Ghidra. Fermer le projet graphique ou employer une copie enregistrée distincte. Il n’importe pas le jeu et ne lance aucune nouvelle analyse implicitement. Les écritures d’analyse ne sont pas exposées dans la première version : elles restent une opération séparée et sérialisée. Ne jamais effacer les verrous Ghidra pour forcer un accès.

## Interface pour le pilotage quotidien

`Engine(root, home, plan, backend, policy).run(*, activate=False, run_id=None)` renvoie l’identifiant. `Store(home)` (`orchestrator.core`) conserve `runs`, `tasks`, `events` dans `state.sqlite`. `report(home, run)` fournit un bilan JSON. `Engine.model(store, run, task, role, model, packet, workspace)` est le point d’adaptation pour l’arrêt avant le prochain lot ; l’appel coordinateur indique une frontière de lot. Le cockpit est développé dans une session distincte et n’appartient pas aux vérifications de ce cœur.

## Sources du raccordement

Documentation officielle consultée le 15 octobre 2026 : [Codex non interactif](https://developers.openai.com/codex/noninteractive), [authentification Codex](https://developers.openai.com/codex/auth). Les preuves d’accès et d’usage sont celles des appels locaux, pas une inférence depuis le catalogue.

## Proposition de premier jalon

`orchestration/next-milestone.proposal.json` expose les groupes utiles au chargement puis au rendu d’un modèle statique. Ce fichier est volontairement non exécutable (`cockpit.ready=false`) : il faut le réconcilier avec le chantier natif concurrent, sélectionner les données privées et écrire les oracles avant d’en faire une campagne. Aucun progrès de cette autre session n’est revendiqué ici.

## Vérifications de construction — 15 octobre 2026

45 tests moteur passent et 9 tests cockpit passent. Ils vérifient les leçons persistées, l’héritage privé d’un run validé, les reprises de panne simulées et l’absence de coupure sur usage inconnu lorsque les plafonds sont désactivés. Ils ne valident pas encore ces comportements avec un run de code réel.

Compilateur Wii testé à nouveau sur `exercices/compteur.cpp` dans la sandbox : succès. L’exercice manuel `lecture.o` est désormais comparé localement au DOL à `0x8059D6E0` : 28 octets, zéro différence, section sans relocations. Cette preuve ne concerne que cette plage ; aucun nouveau matching de fonction ni portage n’en découle. Les tests de patches couvrent ajout/modification avec et sans LF final, vérifiés par `git apply --check` puis application dans un dossier synthétique.

Les tests et fixtures sont des `inputs` immuables, disjoints des `editable`. Les runners comportementaux `.py`/`.sh` doivent être déclarés comme entrées ; leurs empreintes sont fixées avant le premier appel du travailleur puis vérifiées avant validation. Un candidat ne peut pas remplacer son propre test par un succès vide. Le moteur vérifie aussi chaque patch généré par `git apply --check` avant de promouvoir le résultat.

La revue indépendante (`docs/revue-orchestrateur.md`) a recontrôlé les défauts reproduits : tous ses P1 ont un correctif vérifié sur le cœur borné. Cela ne valide ni une campagne de jeu ni les fonctions générales avec références/relocations. Les blocages/interruption demandent encore un run révisé explicite ; pas de reprise transparente d’un essai intermédiaire.

**Historique du contrôle initial Ghidra, résolu ensuite :** aucun export persistant réussi dans cette session initiale. Le démarrage bloque en lecture locale d’un `Module.manifest` ; l’archive installée donne aussi `Errno 60` en lecture. La tentative réversible de matérialisation des seuls manifestes vides n’a pas résolu le problème ; 104 manifestes restent présents, dont 65 vides comme avant, aucun binaire/option/projet du jeu modifié. Les empreintes et verrous de l’interface sont testés, mais son exécution complète doit encore être vérifiée après résolution de cette panne locale. Reçu : `work/orchestrator/ghidra-final-status.json`.

Les sondes et essais modèles ont totalisé **7 appels et 122 487 tokens observés** (entrée + sortie), hors consommation de cette conversation de développement. L’essai complet à trois appels/51 475 tokens est inclus dans ce total. Aucun montant ni pourcentage d’abonnement calculé.

## Réparation Ghidra vérifiée — 15 octobre 2026

Même version réinstallée hors Documents après lectures dataless/timeouts, natifs ARM64 compilés. Import persistant et export synthétique validés, puis export réel via l’adaptateur sur `ReadNextCharCP1252` : pseudo-code, sept instructions et 28 octets attendus. Original et analyse manuelle préservés ; adresse intérieure refusée. 32 tests moteur +9 cockpit passent après raccordement. Détails/limites : [ghidra-acces.md](ghidra-acces.md), `docs/ghidra-acces.json`. Le projet de contrôle ne définit qu’une fonction ; aucune analyse globale ni campagne du jeu.


## Supervision persistante de mission — 15 octobre 2026

`python -m orchestrator supervise --activate-campaign` utilise le moteur existant sous un verrou détenu pour toute la mission. `CampaignLease` transmet cette possession aux campagnes privées ; les lancements directs et une autre mission sont refusés pendant ce temps. L’état atomique et le journal append-only sont sous `orchestrator/missions/native-mac/` dans Application Support. Le job launchd `local.galaxy2-lab.mission` exécute `caffeinate -i` ; pas de dépendance au chat ou au cockpit.

Le bootstrap recopie les sources présentes, reprend seulement les fichiers éditables dont les empreintes correspondent aux journaux/revues des anciens runs, refuse un conflit canonique puis rejoue tous les contrôles actuels. Il n’écrit jamais dans l’ancien checkpoint. Chaque campagne a un nouvel arbre source privé figé ; ses résultats acceptés sont repris et régressés dans l’arbre suivant.

Le planificateur reçoit objectif, état, diagnostic, catalogue et références textuelles demandées explicitement. Il rend un plan version1 et de nouveaux contrats/oracles/stubs privés. Aucun remplacement des oracles existants. Une revue séparée confronte les nouveaux tests aux sources, puis leurs auto-tests et calibrations (candidat connu valide / candidat comportementalement faux) doivent passer avant Engine. Tous les anciens contrôles restent exigés après chaque nouveau jalon. Les modèles n’ont ni outils ni sous-agents ; les commandes et les tests s’exécutent localement sous le sandbox du moteur. Aucun appel API par clé.

Les états sont `bootstrap`, `prepare_initial`, `campaign`, `verify`, `prepare`, `diagnose`. `completed` signifie fin d’une campagne et appelle `verify` puis `prepare`. `diagnose` propose une correction limitée aux sources éditables ; les mêmes tests doivent passer avant relance/revue par Engine. Les demandes de références locales retournent au planificateur avec leur contenu. Les erreurs réseau temporaires sont réessayées ; un défaut répété sans correction ni nouvelle preuve est signalé en blocage, avec le diagnostic conservé. Ni durée ni nombre global d’appels/tokens ne terminent la mission. Une interruption en plein travail n’entraîne pas un rejeu aveugle du journal d’intégration.

Les étapes de code ne prouvent ni affichage ni gameplay. En particulier, extraire des positions ne valide pas les transformations, l’indexation, les matériaux ou Metal. Le premier objectif reste un modèle privé affiché avec preuves visuelles explicites avant les jalons de fidélité suivants.
