# Archive finale — ce qu'on garde, ce qu'on supprime

Préparé le 5 novembre 2026, sans lancer de jeu. Proposition à valider par Nicolas : rien n'est encore supprimé.
Tailles mesurées par `du` le 5 novembre, 25 Go libres. Les zones jetables sont estimées par un script qui classe comme runs les dossiers `run*`, `build`, `partie-*`, `p-*`, `etape-*`, `cache*`, `disc` et `dolphin-user`.

Fin du projet (décision de Nicolas) : intro complète (logo, titre, fichiers, prologue) et niveau 1 jouables. Ensuite mise en bon état, archive, suppression du reste.

## À garder

| Quoi | Où | Taille |
|---|---|---|
| Dépôt : docs, lanceurs, copies des scripts et patchs (`native/tools/diag/`), décompilation publique et compilateurs (`vendor/garigari`) | `~/Documents/Github/galaxy2-lab` | 165 Mo |
| Patchs, scripts, rapports et preuves des sessions (hors runs) | `galaxy2-lab/claude-*` | 2,2 Go |
| Sources et objets dont c181 dépend (lien, 126 unités patchées, dossiers `-I`) | `orchestrator/direct-team-20261015/work/` : `macio-mario-source-move-v1` (3,5 Go), `macio-first-world-terrain-v1` (2,1 Go), `takobo-family-expansion-v1` (272 Mo), `macio-oneup-msbt-v1` (49 Mo), 6 petits dossiers `macio-*` (14 Mo) | 5,9 Go |
| Build final des lanceurs | `claude-run/build/c181` (plus le build final suivant) | 41 Mo |
| Cache de shaders protégé | `claude-run/cache-base` | 188 Mo |
| Sauvegardes de sources (garder les 2-3 dernières) | `~/Documents/Galaxy2-sauvegardes` (67 archives) | 839 Mo |
| Projet Ghidra (analyse du DOL) | `galaxy2-analyse.rep`, `claude-rea` | 240 Mo |

Total à garder : environ 9,5 Go. On peut descendre vers 4 à 5 Go en ne gardant, dans les deux gros dossiers `work`, que les fichiers que liste `deps.py`, mais il faut d'abord vérifier par une recompilation que rien ne manque.

Les données du jeu restent hors de toute archive partagée et hors Git :
- DOL dans `orig/` (7 Mo) ;
- disque extrait dans `claude-run/disc` (1 Go, se régénère) ;
- `dolphin-user` ;
- l'ISO de `~/Downloads`, propre à Nicolas, à laquelle on ne touche pas.

## À supprimer (Corbeille, jamais vidée par une session)

| Quoi | Où | Taille |
|---|---|---|
| Runs, parties, builds et caches des sessions | `claude-*` (dont `claude-run` 3,1 Go, `claude-transfo` 1,6 Go, `claude-etape8b` 1,4 Go, `claude-v1` 1,4 Go, `claude-audio` 1,2 Go, `claude-ombres` 1,2 Go, `claude-etape8` 1,1 Go) | 12 Go |
| Reste de l'équipe gelée, non lié à c181 | `orchestrator/direct-team-20261015/` hors les dossiers ci-dessus : `review` 2,1 Go, `actor-render-pose` 1,3 Go, `maintenance` 1,2 Go, `primitives` 1,0 Go, `material-animation` 490 Mo, `scene-data` 358 Mo, `third-character` 237 Mo, autres `work/*` (164 dossiers, environ 6 Go) | environ 13 Go |
| Autres traces d'orchestrateur | `orchestrator/missions`, `runs`, `demo-*` | 140 Mo |
| Outils re-téléchargeables (Ghidra, Java, Rust, Node, Gradle, téléchargements) | `galaxy2-lab/tools` | 3,0 Go |
| Essais anciens | `rust-qualification-*`, `cockpit`, `maintenance`, `ghidra-verification` | 210 Mo |
| Dolphin local | `.local` du dépôt | 122 Mo |

Total à supprimer : environ 28 Go. Ce qui libérerait le disque d'autant.

## Avant de supprimer

1. Publier le dernier build (prologue) et laisser Nicolas jouer.
2. Copier les sources dont il dépend dans un dossier d'archive à part, puis recompiler le build depuis ce dossier, sans réseau. C'est la preuve qu'on n'a rien jeté d'utile.
3. Mettre à jour `reprise-codex.md` et la note du vault, faire une dernière sauvegarde, et commiter si Nicolas le demande.
4. Déplacer le reste à la Corbeille. La vider reste la décision de Nicolas.

Script de dépendances : `native/tools/diag/deps.py` et `native/tools/diag/split.py` (part runs / reste par dossier `claude-*`).
