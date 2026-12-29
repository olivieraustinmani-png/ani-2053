Exercice 1 — Carte du workspace

Fichier racine du workspace : `Nkentseu.jenga`, à la racine du dépôt moteur `Nkentseu`.

Commande tentée : `jenga info --jenga-file Nkentseu.jenga`.

Résultat observé : Jenga ne charge pas le workspace. Il signale `No module named 'Jenga.BuildSystem'` à la ligne 5 de `Nkentseu.jenga`, sur l'import de `Jenga.BuildSystem.TargetTypes`.

En conséquence, je ne peux pas relever les nombres de projets par type, le nombre de chaînes de compilation ni le projet de démarrage. Je ne les déduis pas du fichier de projet, car l'exercice demande les valeurs produites par `jenga info`.
