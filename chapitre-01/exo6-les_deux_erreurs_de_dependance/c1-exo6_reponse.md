Exercice 6 — Deux erreurs de dépendance

Projet observé : `Applications/Pworkspace/Reserve.jenga`.

Je n’ai pas pu relever les deux messages de reconstruction demandés. Le Jenga installé sur cette machine échoue avant de lire le projet : `No module named 'Jenga.BuildSystem'`, dans `Nkentseu.jenga`, ligne 5. Les messages de compilation/link ne sont donc pas observables ici.

La distinction à vérifier lors d’une construction fonctionnelle est la suivante : `dependson` ajoute une dépendance au graphe de construction (le projet doit être construit avant celui-ci) ; `links` transmet des bibliothèques à l’éditeur de liens. Retirer `dependson` peut empêcher la cible dépendante d’être construite à temps. Retirer `links` laisse la compilation possible mais peut produire des symboles externes non résolus à l’édition de liens. Ces deux conséquences sont l’explication du mécanisme, pas des messages que j’ai observés sur cette machine.
