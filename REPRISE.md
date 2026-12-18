# Reprise — état d'avancement (arrêt au 2026-12-09)

Dernier push : **d6aa9fb** sur `origin/main` (https://github.com/olivieraustinmani-png/ani-2053.git).

## Fait et vérifié

### chapitre-14 (sprint « la même méthode, deux autres outils ») — poussé aussi au commit précédent
- exos 1, 3, 4, 5, 6, 7, 8, 9, 10 (QCM fait dans le chat).

### chapitre-13 — COMPLET (10/10) ✅
- **Programmes C++** (compilés `-Wall` sans avertissement, sortie identique à l'exemple) :
  exo1 `les_quatre_questions`, exo2 `le_membre_ecrit_et_jamais_lu`, exo4 `le_temoin_des_miroirs`,
  exo5 `le_temoin_devient_un_test`, exo6 `ce_que_le_defaut_autorisait`, exo8 `le_temoin_ligne_par_ligne`,
  exo10 `le_contournement_honnete`.
- **Rendus sur le vrai dépôt** :
  - exo3 `la_methode_vide` → `recherche.txt` + `methodes.txt` (5 méthodes vides, 4 modules).
  - exo7 `l_identite_par_defaut` → `test_identite.cpp` + `resultats.txt` + `reponse.txt` (compilé et exécuté contre `NkView2D`, tous tests OK).
  - exo9 `le_rapport_transmissible` → `temoin.cpp` + `resultats.txt` + `rapport.txt` (compilé et exécuté : basse d'abord → ECHEC).

### chapitre-11 — COMPLET (10/10) ✅ (commit d6aa9fb)
- **Programmes C++ vérifiés** : exo1, exo2, exo3, exo5, exo7 (corrigé : `SHOT` sur `,`, ordre des captures, `CLICK` 3 champs), exo8, exo9 (ordre des cases corrigé), exo10 (`matrice.cpp` + `matrice.txt` + `verdicts.txt` + `refus.txt`).
- **Rendus sur le vrai dépôt** :
  - exo4 `le_membre_que_personne_ne_lit` → `recherches.txt` + `reponse.txt` (GetFlipX lu par NkBatchRenderer2D.cpp:479 ; membres jamais lus : NkRefItem::id, NkRefItem::sourcePath, NkAllocationInfo::timestamp).
  - exo6 `cinquante_puis_deux_cents` → `mesure.cpp` + `resultats.txt` + `reponse.txt` (compilé et exécuté : 51832 / 207232 octets, 3 mesures à 50, 3 à 200).
- ⚠️ exos 1,2,3,5,7 contiennent des `cas*.txt` locaux (testés en local, non exigés par la plateforme).

## État QCM
- ch.14 : 10 réponses données dans le chat.
- ch.13 : 10 réponses données dans le chat — la plateforme a rendu 0/10 : À REVÉRIFIER (les options cochées ne correspondent peut-être pas aux réponses écrites ; les réponses d'après le texte du cours restent celles listées).
- ch.11 : QCM déjà validé 10/10 (capture utilisateur).

## Sprint suivant
À faire lors de la prochaine session.

## Rappels techniques (pour reprendre vite)
- Dépôt moteur : `C:\Users\Austin\Desktop\Rihen\Nkentseu` (hors workspace → lire via `Get-Content`/`git grep`).
- Compilation → compiler en **background** avec un `.bat` (le socle = ~80 cpp, >120 s) :
  `clang++ -std=c++17 -Wall -I Kernel/... -I ... -I Kernel/Foundation/NKMemory/pch <test> <socle cpp> -o out 1>log 2>&1`
- Tester un exe avec stdin : `cmd /c "exe < fichier.txt"` (le pipe PowerShell 5.1 ne marche pas).
- Sortie stricte : une valeur par ligne, aucune espace finale, un seul saut de ligne final.
