Fichier lu : Applications/Pworkspace/Reserve.jenga.
1. import os rend disponibles les fonctions du système de fichiers Python.
2. from Jenga import * importe les fonctions de déclaration.
3. from jengaconfig import * importe la configuration.
4. RegisterJengaGlobalToolchains importe la fonction d'enregistrement des chaînes.
5. Ligne vide.
6. with project("Reserve") ouvre la déclaration du projet.
7. RegisterJengaGlobalToolchains enregistre les chaînes disponibles.
8. consoleapp déclare un exécutable avec console.
9. language fixe C++.
10. cppdialect fixe C++20.
11. Ligne vide.
12. files sélectionne Reserve/src/reserve.cpp.
13. Ligne vide.
14. nkentseudependson reçoit la liste des modules.
15. NKEvent, NKWindow et NKLogger fournissent événements, fenêtre et journal.
16. NKTime fournit le temps.
17. Les modules suivants fournissent conteneurs, mémoire, base, plateforme et fils.
18. NKFileSystem fournit les fichiers.
19. extra_includes ajoute src aux chemins d'inclusion.
20. Ligne vide.
21. objdir fixe le dossier des objets par configuration et projet.
22. defines ajoute les macros Windows et Unicode.
23. links ajoute les bibliothèques système Windows.
24. Ligne vide.
25. Le filtre Debug limite les trois lignes suivantes.
26. _DEBUG et DEBUG sont définis.
27. Les symboles sont activés.
28. L'optimisation est désactivée.
29. Ligne vide.
30. Le filtre Release limite les lignes suivantes.
31. NDEBUG est défini.
32. L'optimisation vise la vitesse.
33. Les symboles sont désactivés.
