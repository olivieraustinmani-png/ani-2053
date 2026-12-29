NKMath — ordre de dépendance relevé dans les fichiers de projet

La construction demandée n’a pas pu être lancée : `jenga build --project NKMath` échoue au chargement du workspace parce que le module `Jenga.BuildSystem` manque dans l’installation locale. L’arbre ci-dessous est donc déduit des `nkentseudependson` des fichiers `.jenga`, pas copié d’une sortie de construction.

```text
NKMath
├── NKCore
│   └── NKPlatform
├── NKPlatform
├── NKMemory
│   ├── NKCore
│   │   └── NKPlatform
│   └── NKPlatform
└── NKContainers
    ├── NKCore
    │   └── NKPlatform
    ├── NKPlatform
    └── NKMemory
        ├── NKCore
        └── NKPlatform
```

Ordre topologique déduit (en dédupliquant les dépendances) : NKPlatform, NKCore, NKMemory, NKContainers, puis NKMath. Les quatre projets distincts à construire avant NKMath sont NKPlatform, NKCore, NKMemory et NKContainers.
