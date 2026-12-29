NKCanvas — graphe relevé dans `Kernel/Runtime/NKCanvas/NKCanvas.jenga`

La liste directe est l’expression `_canvasDeps` utilisée à `nkentseudependson` (ligne 87) :

```text
NKCanvas
├── NKWindow
├── NKFont ──> NKPlatform, NKCore, NKMemory, NKMath, NKContainers, NKThreading, NKLogger
├── NKImage ──> NKPlatform, NKCore, NKMemory, NKMath, NKContainers, NKLogger, NKThreading, NKFileSystem, NKStream
├── NKGui ──> NKPlatform, NKCore, NKMemory, NKMath, NKThreading, NKLogger, NKContainers, NKEvent, NKFont, NKImage
├── NKEvent
├── NKGlad
├── NKStream ──> NKCore, NKPlatform, NKLogger, NKMemory, NKContainers, NKThreading, NKFileSystem
├── NKTime ──> NKContainers, NKMemory, NKLogger, NKCore, NKPlatform
├── NKThreading ──> NKCore, NKPlatform, NKMemory, NKContainers
├── NKFileSystem ──> NKCore, NKPlatform, NKMemory, NKContainers, NKThreading, NKLogger
├── NKLogger ──> NKCore, NKPlatform, NKContainers, NKMemory, NKThreading
├── NKMath ──> NKCore, NKPlatform, NKContainers, NKMemory
├── NKContainers ──> NKCore, NKPlatform, NKMemory
├── NKMemory ──> NKCore, NKPlatform
├── NKCore ──> NKPlatform
└── NKPlatform
```

À deux niveaux, les dépendances des projets directs sont déjà toutes dans `_canvasDeps` : le fichier déclare explicitement les dépendances transitives communes. Il y a **16 projets distincts avant NKCanvas** dans cette liste. Ce résultat vient de la lecture des fichiers `.jenga`; `jenga info` ne peut pas charger ce workspace sur ma machine (`Jenga.BuildSystem` est absent), donc je ne présente pas cela comme une sortie mesurée de la commande.
