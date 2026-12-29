Plateforme locale : Windows (backend Win32).

Je n’ai pas pu lancer l’exécutable sur ce poste : l’installation de Jenga échoue au chargement du workspace (`No module named 'Jenga.BuildSystem'`). Le tableau sépare donc ce que le backend laisse prévoir de ce que j’ai réellement observé.

| Droit désactivé | Effet attendu | Effet observé |
|---|---|---|
| `frame` | Retirer la bordure et la barre de titre natives | Non observé ici. Le code Win32 choisit le style selon `config.frame` (`NkWin32Window.cpp`, lignes 432–437). |
| `resizable` | Empêcher le redimensionnement | Non observé ici. Aucune lecture de `config.resizable` trouvée dans `Platform/Win32`. |
| `minimizable` | Empêcher la minimisation | Non observé ici. Aucune lecture de `config.minimizable` trouvée dans `Platform/Win32`. |
| `movable` | Empêcher le déplacement | Non observé ici. Aucune lecture de `config.movable` trouvée dans `Platform/Win32`. |
| `closable` | Empêcher la fermeture native | Non observé ici. Aucune lecture de `config.closable` trouvée dans `Platform/Win32`. |
| `maximizable` | Empêcher l’agrandissement maximal | Non observé ici. Aucune lecture de `config.maximizable` trouvée dans `Platform/Win32`. |
| `canFullscreen` | Empêcher le passage en plein écran | Non observé ici. Aucune lecture de `config.canFullscreen` trouvée dans `Platform/Win32`. |

Le fichier de test ouvre les fenêtres l’une après l’autre. Échap ferme aussi celle dont `closable` est désactivé afin de pouvoir poursuivre l’expérience. Les six champs sans lecture identifiée sont à vérifier par lancement réel avant de conclure sur leur effet observé.
