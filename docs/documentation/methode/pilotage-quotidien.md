# Pilotage quotidien de Galaxy 2

> **Guide historique du cockpit.** Le workflow courant se passe directement dans Codex : ouvrir le dépôt puis écrire « Continue Galaxy 2. ». Voir [la page de reprise](reprise-codex.md). Cette interface n’est plus le point d’entrée quotidien.

Objectif prêt : **Portage Mac · file Rust des archives, ressources et textures J3D**, onze tâches dépendantes par branches. [Contrat, contrôles et limites](migration-rust.md). La durée par défaut est 8 heures ; les appels sont mesurés mais sans plafond local. Aucun lancement automatique après fermeture ou redémarrage.

Installé et vérifié le 15 octobre 2026. Cliquer sur **Galaxy 2 dans le Dock** ouvre le tableau de bord local : <http://127.0.0.1:8766/>. Le même lanceur existe sous `Galaxy 2.app` et `ouvrir-galaxy2.command` à la racine du projet. Aucun terminal ni conversation Codex à retrouver.

## Utilisation

1. Choisir un **objectif préparé** et une durée (1 à 12 heures). Deux travailleurs maximum ; un travailleur peut être sélectionné dans les réglages.
2. **Démarrer** lance le travail en arrière-plan. Fermer le navigateur ou Codex ne l’arrête pas. Une seule session de pilotage est autorisée à la fois ; le moteur conserve aussi son verrou sur le projet.
3. **Arrêter proprement** cesse les nouveaux lots et termine les tâches déjà actives. Le temps fixé déclenche ce même arrêt : il peut être dépassé le temps que les tâches actives finissent. Le moteur limite séparément ses appels/essais et la durée des outils.
4. **Reprendre** conserve les résultats et continue les tâches encore en attente après un arrêt propre. Un objectif terminé n’est pas rejoué. Un blocage, une interruption brutale ou une référence modifiée exige un diagnostic et une reprise préparée ; le tableau de bord ne les réinitialise pas silencieusement.
5. **Interrompre immédiatement**, dans les réglages, termine uniquement le processus de session identifié et ses descendants. Les résultats déjà enregistrés restent disponibles ; les travaux interrompus doivent être examinés.

Le matin : consulter l’état, les tâches/blocages et le dernier bilan. `Prêt à intégrer` signifie patch validé et assemblé dans l’espace privé du moteur, **pas appliqué aux sources du projet**. Cela ne démontre pas la fidélité du jeu complet.

Pour une nuit : Mac branché, capot ouvert. `caffeinate -i` empêche la veille automatique seulement pendant la session ; l’écran peut s’éteindre. Ce mécanisme ne garantit pas le travail capot fermé, après extinction ou déconnexion réseau. Après redémarrage, ouvrir Galaxy 2 ; aucune campagne ne repart automatiquement.

## Ce qui est prêt, ce qui reste à préparer

Le plan Rust des ressources est sélectionnable. Il valide les archives, métadonnées, textures et le lien Rust/C++ sur ARM64 ; il ne rend pas encore de modèle. L’accès Ghidra persistant a aussi été réparé et validé ; voir [ghidra-acces.md](ghidra-acces.md).

Le mode **Démonstration** teste le pilotage en 24 secondes au maximum, sans modèle, code Nintendo, compilation ou données du jeu. Ses 12 étapes fictives reprennent au point enregistré ; elles ne sont pas comptées comme patches de jeu.

La consommation affiche les appels démarrés et les tokens observés pour la session, sans plafond local d’appels. Les appels échoués/incomplets restent comptés ; leur consommation peut être inconnue. Aucune conversion en euros ni pourcentage du quota d’abonnement n’est inventée. Les modèles réels passent par le fournisseur Codex existant ; aucun fallback API ajouté par ce pilotage. Un blocage explicite ou l’épuisement du quota fournisseur peut arrêter la chaîne avant les 12 heures.

## Organisation technique

- `cockpit/` : serveur HTTP local, contrôles, processus de session, application et interface. Python standard library, aucun framework supplémentaire. Python démarre avec `-S` car ces modules ne nécessitent pas de dépendances de site.
- `~/Library/LaunchAgents/fr.nlarch.galaxy2.cockpit.plist` : service du tableau de bord, indépendant de Codex. Chargé et lancé par le raccourci, sans démarrage de campagne au login. S’il s’arrête, rouvrir Galaxy 2 rétablit le service et retrouve les enregistrements.
- `~/Library/Application Support/galaxy2-lab/cockpit/` : SQLite du pilotage, checkpoint de démonstration et journaux de sessions. Séparé de la base du moteur dans `.../orchestrator/`. Hors Documents et Git.
- `orchestration/plans/*.json` : plans version 1 préparés selon le contrat du moteur, avec `cockpit.ready: true` pour les rendre sélectionnables. Ne pas activer une simple proposition ou un plan sans oracle indépendant.
- Le plan, la politique et les empreintes des modules du moteur sont enregistrés au départ. Une modification du moteur avant son chargement est refusée ; une reprise de plan différente n’est pas présentée comme la continuation de l’ancien.
- Adaptateur dans `cockpit/runner.py` : sous-classe l’interface publique `Engine`, arrête aux frontières de lots et transmet les preuves à `report`. Ne modifie pas le cœur. Les erreurs fournisseur arrêtent les nouveaux appels.
- HTTP lié uniquement à `127.0.0.1`, cookie local HttpOnly/SameSite et contrôle d’Origin/Host. Aucun endpoint accepte une commande shell libre.

## Vérifications réalisées

**9 tests automatiques réussis** : unicité, arrêt propre, échéance, arrêt immédiat, reprise persistante, récupération sans rejeu, heartbeat tardif, paramètres invalides, raccordement au vrai moteur avec fournisseur simulé. Ils n’évaluent pas l’intelligence d’un modèle.

Test visuel via les boutons : démarrer une démonstration, redémarrer le service web pendant son exécution, constater le même runner vivant adopté par `launchd` (PPID 1), arrêter proprement à 11/12 puis reprendre jusqu’à 12/12. Assertion de prévention de veille observée et libérée à la fin. Authentification locale et refus d’actions venant d’une autre origine vérifiés. Raccourci unique dans le Dock et lancement de l’application vérifiés.

Preuves : `work/cockpit/tests.log`, `verification.json`, `pilotage.jpg`. Aucun appel de modèle ni campagne de jeu lancé par cette session de pilotage. Les essais du propriétaire du cœur sont documentés séparément dans `docs/orchestrateur.md`.

## Maintenance

```sh
cd /Users/nico/Documents/GitHub/galaxy2-lab
.venv/bin/python -S -m cockpit install
.venv/bin/python -S -m cockpit status
.venv/bin/python -S -m unittest discover -s tests/cockpit -v
```

`install` est idempotent : conserve les éléments du Dock, ajoute seulement Galaxy 2 s’il manque, conserve une copie privée des anciennes préférences. `stop-service` refuse d’arrêter le service si une session est active ; ouvrir l’application le réactive. Ce n’est pas le bouton d’arrêt du travail.

Sources/docs non committés à la livraison. Application générée, logs et données ignorés par Git. Aucun push ni projection Notion revendiquée.
