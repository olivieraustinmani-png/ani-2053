Lecture de `Kernel/Foundation/NKMath/NKMath.jenga`

**Ce qu’il déclare.** Le bloc `with project("NKMath")` déclare le projet. Il choisit C++17, son emplacement, ses sources et en-têtes sous `src/NKMath`, ses chemins de sortie, puis son en-tête et sa source de PCH. Il annonce les dépendances `NKCore`, `NKPlatform`, `NKContainers` et `NKMemory`.

**Ce qu’il filtre.** Il choisit des toolchains selon la plateforme (Windows, macOS, Android, HarmonyOS, Web, Xbox), désactive le PCH sur Android et HarmonyOS, et définit des options distinctes pour Debug et Release. Un filtre de plateforme ajoute les tests unitaires et benchmarks.

**Ce qu’il délègue.** `nkentseudependson` centralise les includes, dépendances et exports du module. Les filtres délèguent le choix des options au système, à la configuration et à l’outil.

**Où est déclaré le type bibliothèque statique ?** Je ne trouve pas d’appel `staticlib()` (ni `kind("StaticLib")`) dans ce fichier. J’ai cherché dans tout `NKMath.jenga`, notamment le bloc `project`, les déclarations de dépendances et les filtres. Le type est donc probablement fourni par `nkentseudependson` ou par une valeur par défaut du système; je ne peux pas attribuer une ligne exacte à ce fichier seul.
