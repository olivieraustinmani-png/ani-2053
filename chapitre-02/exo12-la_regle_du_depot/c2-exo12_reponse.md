Règles Git du projet (quatre étudiants)

Branches
- `main` doit toujours compiler et rester publiable.
- Une tâche se fait sur `feat/<numero>-<sujet>` ; une correction sur `fix/<numero>-<sujet>`.
- On met à jour sa branche depuis `main` avant d’ouvrir une revue. Pas de push forcé sur `main`.

Commits
- Un commit décrit une seule intention et ne contient que les fichiers nécessaires à cette intention.
- Le message commence par un verbe à l’impératif et nomme le résultat, par exemple `Ajoute le chargement des images`.
- Aucun secret, fichier généré, binaire ou changement sans rapport ne doit entrer dans un commit.

Relecture et intégration
- Toute branche passe par une pull request relue par un autre étudiant ; l’auteur ne valide pas seul sa propre demande.
- Le relecteur vérifie le comportement, le diff complet et les tests pertinents. Les changements sont intégrés seulement après validation et construction réussie.
- On supprime la branche de tâche après intégration.

Interdictions
- Pas de commit direct sur `main`, de push forcé, de secret dans l’historique, ni de fusion d’un diff non relu.
- Pas de `reset --hard` ou de réécriture d’une branche déjà partagée sans accord explicite de tous les concernés.

Si `main` casse
1. On arrête les intégrations et on annonce le commit fautif dans le canal du groupe.
2. On reproduit l’échec et on identifie le changement qui l’a introduit.
3. On rétablit `main` par un commit correctif ou `git revert` d’un commit partagé ; on ne réécrit pas l’historique partagé.
4. On reconstruit et on relance les tests avant de reprendre les intégrations.
