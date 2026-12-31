# Galaxy 2 sur Mac — documentation du projet

Projet privé de Nicolas, du 14 octobre au 12 novembre 2026 : faire tourner *Super Mario Galaxy 2* en programme natif sur un Mac (Apple Silicon), pour son usage personnel, avec une équipe de sessions d'IA (Codex, puis Claude Code) qu'il pilotait.

Ce dossier raconte **comment** le projet a été mené. Il ne contient **rien du jeu** : ni programme, ni ressource, ni donnée du disque, ni code décompilé, ni patch qui reproduit du code du jeu, ni capture d'écran. Les seuls programmes présents sont des outils de test et de publication écrits pendant le projet (`outils/`).

## Le principe en trois lignes

- Le port part d'une décompilation publique du premier *Galaxy* (projet communautaire « Petari ») adaptée au Mac, à laquelle on ajoute, objet par objet, ce que *Galaxy 2* fait de différent.
- Chaque différence est lue dans le programme d'origine (le DOL de la Wii, analysé avec Ghidra), puis vérifiée de deux façons : un **banc** qui recompile le code pour Wii et le compare octet par octet au DOL, et **le vrai jeu** qui tourne en parallèle dans l'émulateur Dolphin.
- Un build n'arrive dans les lanceurs de Nicolas que si un **parcours automatique** (des centaines de contrôles joués par le jeu lui-même) est entièrement vert.

## Ce qui marche à la fin (build c208, publié le 11 novembre 2026)

Le « jeu de base avec un seul niveau ouvert », fixé comme fin du projet par Nicolas le 5 novembre (précisé le 7) :

| Partie | État |
|---|---|
| **Intro** | Logo, écran titre, écran des fichiers (création, copie, sauvegarde relue). |
| **Prologue** | Le livre de contes, le château en vue de côté, le village, l'attaque de Bowser, les scènes cinématiques. |
| **Niveau 1** (`IslandFleetGalaxy`) | Le niveau entier : départ, Lumas, étoiles de lancement, téléporteur, ennemis, boss (DinoPackunBaby) en deux phases, étoile, fin de niveau. |
| **Vaisseau** | Starship Mario : pont, personnages, portes, panneau de la carte. |
| **Carte** | Carte du monde avec Lubba, choix de la galaxie et du scénario. |
| **Boucle** | Retour au vaisseau après l'étoile, puis retour au niveau : deux tours complets vaisseau → carte → niveau, avec la sauvegarde relue à chaque fois. |

Le parcours automatique de c208 compte **248 contrôles PASS et 0 FAIL** (publication de 5089 s, soit 1 h 25). Nicolas a joué et validé la carte de c207 et le niveau 1 sur c192.

**Limites à connaître.** Le jeu tourne en « mode diagnostic » : certaines gardes du moteur sont contournées et quelques étapes du parcours sont simulées (Mario posé à un endroit, appuis de touches scriptés). Les autres galaxies restent fermées. Ce n'est pas une preuve de fidélité complète au jeu.

## Ce qui reste

La comparaison systématique au vrai jeu (12 novembre) a retenu huit écarts. Six restent : la partie en vue de côté du prologue qui n'arrive pas sans aide, l'icône A et le fondu des pages du livre, la transition vaisseau → carte (coupure au noir au lieu du plan de la planète), le zoom et le panneau au choix d'une galaxie, le HUD de la carte, des lignes blanches dans le ciel de la carte. Les deux écarts du niveau 1 (Luma de départ absent, bande blanche à l'éclosion de l'œuf) se sont révélés ensuite des artefacts des réglages de test, pas des défauts du port. Le détail, avec la méthode d'alignement des films, est dans [`methode/ecarts-dolphin.md`](methode/ecarts-dolphin.md). Une partie de ces écarts est traitée dans c209, en cours de publication au moment de la rédaction (voir [`historique.md`](historique.md)).

## Où sont les choses

| Quoi | Où | Remarque |
|---|---|---|
| **Le jeu jouable** | `~/Documents/Galaxy2-final/jeu/` | Préparé par une autre session ; hors de ce dépôt. |
| **Archive de clôture** | `~/Library/Application Support/galaxy2-lab/archive-c208/` (596 Mo) | Recompile c208 seule, sous sandbox sans réseau : 0 fonction changée sur 53 708. |
| **Dépôt de travail** | `~/Documents/Github/galaxy2-lab` | Docs, lanceurs, scripts. Privé, sans remote. |
| **Atelier** | `~/Library/Application Support/galaxy2-lab/` | Builds, runs, patchs, preuves, sessions `claude-*`. Hors iCloud. |
| **Note du vault** | `20 Projects/Galaxy 2 — atelier de rétro-ingénierie.md` | Note propriétaire du projet. |

## Contenu de ce dossier

- [`comment-jai-fait.md`](comment-jai-fait.md) — le récit chronologique, étape par étape, avec ce qui a été changé et pourquoi.
- [`orchestration.md`](orchestration.md) — comment l'équipe de sessions Claude était organisée, avec un schéma.
- [`historique.md`](historique.md) — les builds publiés de c181 à c209, date, contenu, verdict.
- [`methode/`](methode/) — les documents de méthode du dépôt, copiés tels quels au 12 novembre.
- [`outils/`](outils/) — les outils génériques de test, de publication et de comparaison, avec [`outils/LISEZMOI.md`](outils/LISEZMOI.md).
