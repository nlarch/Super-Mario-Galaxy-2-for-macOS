# L'orchestration multi-sessions

Comment une équipe d'une quinzaine de sessions Claude Code a travaillé en parallèle sur le même port, du 2 au 12 novembre 2026, sur un seul Mac, avec Nicolas comme décideur.

## L'idée

Une session d'IA qui fait tout s'enlise : son contexte grossit à chaque tour (300 000 à 400 000 tokens par tour à la fin de la période Codex) et elle perd le fil. On découpe donc le travail en **chantiers indépendants**, chacun tenu par une session courte et ciblée, et on met au centre deux rôles fixes : un **pilote** qui décide et répartit, un **intégrateur** qui est le seul à construire et publier.

## Les rôles

| Rôle | Session | Ce qu'elle fait | Ce qu'elle ne fait pas |
|---|---|---|---|
| **Nicolas** | — | Fixe le cap et la fin, tranche les choix (critère de test, suppression, nombre de places), joue pendant des moments prévus. | Repérer les écarts à la place des sessions. |
| **Pilote** | « Mario Galaxy 2 reverse engineering » | Choisit les chantiers d'après la carte de fidélité et le banc, lance les sessions avec une zone et un critère de fin vérifiable, arbitre les conflits, fixe les heures limites de publication. | Écrire dans le dossier des builds. |
| **Intégrateur (« boss »)** | Session née pour porter le boss DinoPackunBaby, devenue la session d'intégration | **Seul écrivain** de `claude-run/` : insère les patchs livrés, compile, branche les nouvelles étapes de test, arme les publications, tient le journal d'intégration. | Corriger le travail d'une autre session à sa place. |
| **Sessions par chantier** | cap-v1 (intro, vaisseau, niveau), carte-monde, prologue-village, vaisseau-pnj, port-messages, audio, cadre-luma, bande-grise, port-tico, port-lanceurs, banc-matching, carte-fidelite… | Travaillent sur une **copie légère**, livrent un patch testé et une note de livraison (ce qui est vu, simulé, supposé). | Toucher à `claude-run/` ou aux lanceurs. |
| **Sessions d'outillage** | publi-parallele, tri-mac | Écrivent un outil (publication parallèle, tri du disque) et le livrent avec ses essais à sec. | Lancer une vraie publication sans le feu du pilote. |
| **Comparaison** | compare-dolphin | Filme le port et le vrai jeu sur les mêmes moments et liste les écarts confirmés, chacun adressé à la session qui tient la zone. | Corriger quoi que ce soit. |

## Le circuit d'un correctif

```mermaid
flowchart TD
    N[Nicolas<br/>cap, arbitrages] --> P[Pilote<br/>choisit et lance les chantiers]
    P -->|brief : zone, critère de fin| S1[Session chantier A]
    P --> S2[Session chantier B]
    P --> C[Session comparaison<br/>port contre Dolphin]
    S1 -->|copie légère| T1[Patch testé sur la copie]
    S2 -->|copie légère| T2[Patch testé sur la copie]
    C -->|écarts confirmés| S1
    C --> S2
    T1 -->|note de livraison| I[Intégrateur « boss »<br/>seul écrivain de claude-run]
    T2 --> I
    I -->|patches.py, compilation| B[Build cNNN]
    B --> G[Publication détachée<br/>publie2-garde.sh]
    G -->|parcours automatique<br/>jeux pris par jeton| R{Tout PASS ?}
    R -->|oui| L[Lanceurs de Nicolas]
    R -->|non| I
    L --> N
```

## Les échanges

- **Messages entre sessions** (`SendMessage`) pour les décisions courtes : « lot livré », « conflit », « feu pour c206 ».
- **Dossier de notes partagé** pour tout ce qui est long : chaque livraison y laisse une note (`livraison-*.md`), l'intégrateur y tient `integration-c204.md`, la comparaison y laisse sa recette (`capture-sans-ecran.md`). Une note remplace un message qui ne passe pas.
- **Fichiers de livraison** dans le dossier de chaque session (`claude-<chantier>/…patch.py`) : l'intégrateur ne fait que les insérer à une place précise de `patches.py`, avec une sauvegarde `patches.py.avant-<lot>` à chaque insertion.
- **Rapports automatiques** : quand une session finit un tour, son rapport remonte au pilote.

Exemple réel (11 novembre) : deux patchs déplaçaient le dessin du livre de contes, l'un en 2D, l'autre en 3D ; avec les deux, la compilation échouait. L'intégrateur a gardé celui qui corrigeait un défaut visible, mis l'autre « EN ATTENTE », et écrit le conflit dans une note. La session concernée a vérifié dans le DOL que le livre est dessiné en 2D et retiré son patch.

## Les jetons de jeu

Un Mac ne supporte pas dix jeux ouverts. Tout lancement passe par [`outils/jeton.sh`](outils/jeton.sh) :
- des « places » numérotées sont des dossiers créés atomiquement (`mkdir`) ; un jeu ne démarre que s'il en obtient une ;
- **5 places** quand Nicolas ne joue pas, **2** quand il joue (sa partie est reconnue à son dossier `partie-*` ou à un Dolphin sans profil d'agent) ;
- tuer le jeton tue le jeu : aucun jeu ne survit sans surveillance ; une place dont le propriétaire est mort est libérée ;
- un test l'exerce avant chaque publication ([`outils/test_parcours_jeton.sh`](outils/test_parcours_jeton.sh)).

## Les publications détachées

Une publication complète dure plus d'une heure, plus qu'un tour de session. Elle est donc **détachée** : `nohup publie2-garde.sh BUILD &`. Elle survit à la session qui l'a lancée, attend ses conditions (disque, aucun jeu, écran déverrouillé, éventuellement la fin de la partie de Nicolas), se coupe d'elle-même sur un écran éteint ou un gel, et n'écrit dans les lanceurs que si tout est PASS. Le pilote peut forcer le départ (`touch feu-BUILD`). Le verrou `.publier.lock` empêche deux publications en même temps.

## Les pièges rencontrés

| Piège | Ce qui s'est passé | Parade |
|---|---|---|
| **Jeu de Nicolas fermé** | Le 2 novembre, une session a tué un Dolphin qu'elle croyait oublié ; Nicolas y jouait. | Ne fermer que les jeux portant un profil d'agent ; au moindre doute, demander. |
| **Film d'agent pris pour Nicolas** | c205 a tourné en série (9 009 s) parce qu'un Dolphin d'une session était compté comme une partie de Nicolas. | Un Dolphin est à Nicolas seulement s'il n'a ni `-u` ni `--user` sous l'atelier ; mode réévalué avant chaque chaîne. |
| **Écran verrouillé, écran éteint** | La nuit, les captures de fenêtre échouent (« could not create image from window »). Un essai de c187 a été perdu écran éteint (preuve `c187-essai1-ecran-eteint`), et la publication de c209 a été coupée à 7 h 50 par la garde pour la même raison. | La garde attend une session déverrouillée et coupe sur écran éteint ; les films passent par les images écrites par les jeux (`DumpFrames`, `PETARI_XFB_DUMP`). |
| **Captures de la mauvaise fenêtre** | Une capture plein écran prend ce qui est devant, pas forcément le jeu testé. | Capture par numéro de fenêtre ([`outils/dolphin_window.swift`](outils/dolphin_window.swift)), puis images écrites par le jeu lui-même. |
| **Faux positifs** | Images non alignées (village avant ou après la démo de Bowser) ; écarts créés par les options de test (`SKIP=Tico`, téléportation sur le boss). | Alignement sur un même événement de trace, trois images de chaque côté ; vérifier qu'une option de test n'explique pas l'écart. |
| **Faux FAIL entre chaînes** | Le nettoyage d'une chaîne supprimait les runs encore en cours d'une autre. | Chaque chaîne ne nettoie que ses propres dossiers. |
| **Faux « hors règles »** | 193 fonctions signalées changées à tort de c187 à c190. | Correction de l'empreinte : 16 vraies. |
| **Redémarrages et fins de session** | Une session qui s'arrête ou se relance perd ce qu'elle n'a pas écrit ; un jeu ou une publication lancés dans son terminal meurent avec elle. Les messages d'une session pouvaient aussi rester bloqués jusqu'au prochain message de Nicolas. | État écrit dans des notes et dans `reprise-codex.md` (sous 6 Ko) ; publications détachées par `nohup` ; une note dans le dossier partagé remplace un message bloqué. |
| **Disque** | 10 – 13 Go libres le 3 novembre ; Corbeille pleine deux fois le 8 ; vraie archive du disque emportée par un ménage le 5. | Plancher de 25 Go vérifié par les scripts, copies légères, suppression directe de ce qui se régénère, vérification des liens avant ménage. |
| **Dérive d'une copie** | La copie du parcours utilisée en parallèle avait perdu une étape. | Copie régénérée à chaque lancement, jamais éditée à la main. |
| **Attente non vérifiée** | Des tours finis sur « j'attends que le test se termine » sans preuve que le test tournait. | Toute attente a une preuve (tâche confirmée), une durée limite et une condition d'échec. |

## Ce qui a le mieux marché

1. **Le seul écrivain.** Plus aucun conflit silencieux dans le dossier des builds ; les conflits restants sont devenus visibles (une ancre de patch introuvable) et traités par écrit.
2. **La publication conditionnée au parcours.** Le lanceur de Nicolas n'a reçu que des builds entièrement PASS ; les refus (c188, c189, c190, c201, c207) ont été renvoyés à la session concernée sans jamais toucher à ce qu'il jouait.
3. **Les notes de livraison en trois parties** : ce qui est vu, ce qui est simulé, ce qui est supposé. Elles évitent de présenter du code écrit comme du code qui marche.
4. **Les heures limites du pilote** (« publier à 17 h 15 avec ce qui est livré ») : elles ont gardé un rythme de plusieurs publications par jour le 11 novembre (c204, c205, c206, c208).
5. **Les sessions courtes et nommées par chantier**, faciles à relancer, à interroger ou à archiver.
