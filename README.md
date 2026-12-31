# Galaxy 2 Lab · Apple Silicon

Port natif expérimental de Super Mario Galaxy 2 sur macOS ARM64. Du 14 octobre au 12 novembre 2026, le travail a porté sur une boucle jouable autour de la première galaxie, **IslandFleetGalaxy**. La version finale **c209** reste incomplète.

[Application Mac c209](https://github.com/nlarch/galaxy2-lab/releases/tag/c209) · [Sources C++](port/claude-run/src/) · [Journal technique](docs/comment-jai-fait.md) · [Historique](docs/historique.md)

## Lancer le jeu

Décompresser la release sur un Mac Apple Silicon. Copier le répertoire local `~/Galaxy2-final/jeu/disque` à côté de `Jouer.command` et de `Petari.app`. Vérifier la présence de `disque/files` et `disque/sys`, puis ouvrir `Jouer.command`. Le lanceur crée une sauvegarde séparée. Espace ou clic gauche pour A, clic droit pour B, F ou clic molette pour le tourbillon.

Le ZIP contient le port, les caches de pipelines graphiques fournis avec l’application et les commandes. Les données du disque et les sauvegardes personnelles restent locales. Seule la première galaxie est ouverte. Des écarts persistent sur la carte, les transitions et certaines cinématiques. Voir les [comparaisons avec Dolphin](docs/methode/ecarts-dolphin.md).

## Du binaire Wii au port Mac

Le moteur s'appuie sur Petari et MacioGalaxy, issus du travail communautaire sur Galaxy 1. Les différences propres à Galaxy 2 ont été étudiées dans le DOL PowerPC avec [Ghidra](ghidra/). Trois contrôles répondent à des questions distinctes.

| Question | Méthode | Résultat historique |
| --- | --- | --- |
| La reconstruction reproduit-elle les instructions Wii ? | [Recompilation PowerPC et comparaison au DOL](docs/outils/compare_ppc.py) | 1 071 fonctions exactes sur 1 250 testées au 2 novembre. Ce taux ne mesure pas la couverture du jeu. |
| Le port se comporte-t-il comme l’original ? | [Captures synchronisées avec Dolphin](docs/methode/ecarts-dolphin.md) | Comparaison par événement du prologue, du niveau, du boss, du vaisseau et de la carte. |
| Une modification casse-t-elle le parcours ? | [Scénarios automatisés](port/claude-run/parcours-v1.sh) | c209 validée en 5 379 secondes le 12 novembre. |

## Lire le code

- [Assemblage des correctifs](port/claude-run/patches.py) et [compilation incrémentale](port/claude-run/build.py). Les dossiers `port/claude-*` regroupent les contributions par chantier.
- [Lanceur](port/claude-run/src/SuperSpinDriver.sjis.cpp), [Luma](port/claude-run/src/Tico.sjis.cpp) et [boss](port/claude-run/src/DinoPackunBaby.sjis.cpp). Les fichiers `.sjis.cpp` conservent leur encodage d’origine.
- [Orchestrateur initial](orchestrator/), [tableau de bord](cockpit/) et [passage à un intégrateur unique](docs/orchestration.md). Les outils historiques supposent l’environnement de travail de 2026.

## Périmètre de l’archive

Instantané privé, sans historique Git antérieur. La sélection des dépendances suit le manifeste de c208, avec les fichiers de travail finaux, les correctifs c209 et 157 fichiers C++ du dossier de compilation. Deux modèles absents de l’atelier final, Patakuri et RestartObj, proviennent de l’archive c208. Les composants tiers conservent leurs droits respectifs.

**Le clone seul ne permet pas de recompiler le port.** Les recettes utilisent des chemins absolus, des objets et des bibliothèques liés à l’atelier local. Conserver l’archive de recompilation c208 et le dossier de travail c209. La [preuve de recompilation](docs/methode/archive-finale.md) concerne c208.

Pour tester les outils Python depuis la racine, indépendamment du jeu :

```sh
python3 -m unittest discover -s tests/orchestrator
python3 -m unittest discover -s tests/cockpit
```
