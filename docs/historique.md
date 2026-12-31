# Historique des builds (c181 à c209)

Builds du port du 5 au 12 novembre 2026. Avant c181, les builds (c1 à c180, du 30 octobre au 4 novembre) sont résumés dans [`comment-jai-fait.md`](comment-jai-fait.md).

## Sources et méthode
- **Verdict, date, durée** : journaux `claude-run/publier-*.log` (jusqu'à c186) et `claude-run/publier-rapide-c*.log` (c187 à c209). La durée est celle de la publication entière (parcours automatique compris).
- **Contenu** : note du vault (5 – 8 novembre), `docs/reprise-codex.md`, note d'intégration de la session « boss » (`integration-c204.md`, c204 à c209). Pour c187 à c203, le contenu est **reconstitué** à partir des sauvegardes successives de `patches.py` (`patches.py.avant-cNNN`) : chaque sauvegarde est prise juste avant d'insérer un lot, donc l'attribution d'un lot à un build précis peut être décalée d'un numéro. Les noms sont ceux des fichiers de patch, avec la session qui les a livrés.
- **Builds sans trace** : un build absent ou marqué « non publié » a été compilé mais pas proposé à la publication, ou remplacé par le suivant avant.
- « Normal » = lanceur `jouer-niveau-diagnostic.command` ; « V1 » = lanceur `jouer-v1.command` (jeu depuis le début).

## Tableau

| Build | Date | Contenu (ajouts au build précédent) | Publication | Verdict |
|---|---|---|---|---|
| **c181** | 5 nov., ~1 h | c180 + premier lot V1 de cap-v1 : pont du vaisseau, dialogues, scénario 2, portes, carte, écran des fichiers, son. Nouveau parcours `parcours-v1.sh`. | `publier.sh` 821 s, `publier-v1.sh` 833 s | **Publié** sur les deux lanceurs |
| c182 | — | Pas de trace de publication. | — | — |
| **c183** | 7 nov. | c181 + portes + étape `boucle` + lot prologue v9r. | Normal 935 s (2e essai) ; V1 2 250 s | Normal **publié** au 2e essai (1er : étape `cristalll` au-delà de 900 s, Mac trop chargé) ; V1 **refusé** (une image bloquée 898 s à l'affichage pendant l'étape du téléporteur) |
| **c184** | 7 nov., 17 h 17 | c183 + `retour-niveau` (retour du niveau au vaisseau). Le parcours V1 gagne l'étape `boucle` : deux tours vaisseau → carte → niveau, sauvegardes relues. | 823 s + 824 s | **Publié** sur les deux lanceurs |
| c185 | 7 nov. | Étape intermédiaire vers c186 (contenu non détaillé dans les journaux). | `publier.sh` | **Refusé** (le journal ne garde pas le détail de l'étape en échec) |
| **c186** | 8 nov., ~0 h 50 | c184 + `musiques-v1` + `sons7` (jingle, son de l'étoile). | Normal 822 s, V1 111 PASS | **Publié** sur les deux lanceurs |
| **c187** | 8 nov., 2 h 09 | c186 + noyau du vaisseau (`vaisseau/noyau`), trace de caméra. Première publication rapide. | `publier-rapide.sh`, rapide, 1 414 s | **Publié** |
| c188 | 8 nov., 11 h 13 | Gros lot : sons8, personnages du vaisseau (pnj, talkdirector), démos et Koopa du prologue, blocs 2D, caméra, dessin de la carte, ciel et livre de la V1, village, caméra de départ, retour de carte. | Complet, 5 676 s | **Refusé** (7 FAIL : Koopa, passages, pièce ; arrêt disque à 24 Go) |
| c189 | 8 nov., 14 h 20 | c188 + sons9, son du titre, village v2, dialogues. | Complet, 8 948 s | **Refusé** (31 FAIL, boucle 0 sur 3) |
| c190 | 8 nov., 16 h 57 | c189 + attente de l'écran titre. | Complet, 8 273 s | **Refusé** (4 FAIL) |
| c191 | 8 nov., 20 h 24 | c190 + entrées de l'hôte filtrées pour les tests. | — | Non publié (remplacé par c192) |
| **c192** | 8 nov., 20 h 35 | c191 + son du titre v2. | Complet en série, 7 340 s, 206 PASS 0 FAIL | **Publié**. Nicolas y joue le niveau 1 le 9 sans trouver de bug. |
| **c193** | 9 nov., 21 h 42 | c192 + son du vaisseau, panneau de la carte posé sur son joint. | Rapide (carte, sons), 3 727 s | **Publié** |
| c194 – c199 | 10 nov., 1 h 48 – 4 h 26 | Lots du prologue intégrés un par un : caméra et ciel de Koopa, attente du prologue, sons du prologue (deux lots), cadre du livre, cadre et bandes du village. | — | Compilés, non publiés séparément |
| **c200** | 10 nov., 23 h | c199 + scène du prologue. Le **vrai prologue** est branché dans le lanceur V1. | Complet, 7 713 s | **Publié** |
| c201 | 11 nov., 8 h 01 | c200 + texte de la rencontre avec Koopa. | Rapide (prologue), 465 s | **Arrêté** (disque à 23 Go, sous le plancher) |
| c202 | 11 nov., ~8 h 11 | c201 + carte fidèle (carte-monde). | — | Non publié (remplacé par c203) |
| **c203** | 11 nov., 8 h 19 | c202 + Tico et étoile de lancement de la V1. | Rapide (carte, prologue, tico), 5 109 s | **Publié** |
| **c204** | 11 nov., 10 h 47 | c203 + livre dessiné en 2D (bande-grise), icône des Star Bits au vaisseau (port-messages), couche son (121 archives sonores), étape rosetta-banque. | `publier-rapide2.sh`, **premier complet en 4 chaînes**, 4 359 s, 0 FAIL | **Publié** |
| **c205** | 11 nov., 13 h 42 | c204 + Mario caché sur la page du château, départ différé des démos du livre, actions de démo G2, couche son v2, Lubba sur la carte. | Complet, 9 009 s (en série : film Dolphin pris pour Nicolas) | **Publié** |
| **c206** | 11 nov., 16 h 58 | c205 + pauses entre les parties des démos du livre, tuyau vert du prologue, voix de la lettre de Peach, caméra gardée pendant le livre. | Complet, 4 980 s, 4 chaînes ensemble | **Publié** |
| c207 | 11 nov., 19 h 33 | c206 + Mario placé dans les démos du boss, sons du panneau de la carte, fin du livre libre, entrées de la carte, Tico gourmand. | Complet, 5 037 s | **Refusé** (carte 7 FAIL, boucle 8 FAIL : le dialogue de Lubba bloquait les runs sans appui A) |
| **c208** | 11 nov., 22 h 05 | c207 corrigé (entrées de la carte avec crochet de test) et nouvelles étapes carte et boucle. | Complet, 5 089 s, 248 PASS 0 FAIL | **Publié**. Archive de clôture : recompilation isolée, 0 fonction changée sur 53 708. |
| c209 | 12 nov., compilé à 3 h 18 | c208 + correctifs de la dernière nuit : attente de placement (cap-v1), pages du livre (cadre-luma), ciel, fondu et route de la carte (carte-monde), tête de Mario à l'écran des fichiers, voix, carapace de Bowser (prologue-village). | Coupée à 7 h 50 (écran éteint), relancée à 7 h 58 ; 5379 s | **Publiée** (12 nov.), dans les deux lanceurs ; dernière version |

## Chiffres d'ensemble
- Builds publiés de c181 à c208 : **13** (c181, c183 sur le seul lanceur normal, c184, c186, c187, c192, c193, c200, c203, c204, c205, c206, c208). Refusés ou arrêtés : c183 (V1), c185, c188, c189, c190, c201, c207.
- Durée d'une publication complète : 7 340 s en série (c192) contre 4 359 à 5 089 s en 4 chaînes (c204, c206, c208).
- Contrôles du parcours : 206 PASS sur c192, 248 PASS sur c208.
