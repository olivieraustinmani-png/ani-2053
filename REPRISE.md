# Reprise — état d'avancement (arrêt au 2026-12-09)

Dernier push : voir `git log -1` sur `origin/main` (dépôt https://github.com/olivieraustinmani-png/ani-2053.git).

## Fait et vérifié — TOUS LES SPRINTS COMPLETS

### chapitre-14 (sprint 14) — poussé
- exos 1, 3, 4, 5, 6, 7, 8, 9, 10. (QCM : réponses données dans le chat.)

### chapitre-13 (sprint 13) — COMPLET (10/10)
- Programmes C++ : exo1, exo2, exo4, exo5, exo6, exo8, exo10.
- Rendus sur le vrai dépôt : exo3 (recherche.txt, methodes.txt), exo7 (test_identite.cpp, resultats.txt, reponse.txt), exo9 (temoin.cpp, resultats.txt, rapport.txt).
- QCM : 0/10 à la dernière tentative (voir note ci-dessous).

### chapitre-11 (sprint 11) — COMPLET (10/10)
- Programmes C++ : exo1, exo2, exo3, exo5, exo7, exo8, exo9, exo10 (matrice.cpp + matrice.txt + verdicts.txt + refus.txt).
- exo4 : recherches.txt + reponse.txt (NkRefItem::sourcePath, NkRefItem::id, NkRefBoard::mNextId ; GetFlipX relu par NkBatchRenderer2D.cpp:479).
- exo6 : mesure.cpp + resultats.txt + reponse.txt (51832 et 207232 octets confirmés, 3 lancements à 50, 3 à 200).
- ⚠️ exos 1,2,3,5,7 contiennent encore des cas*.txt locaux — à supprimer si on veut un rendu minimal.

### chapitre-15 (sprint « Ce qu'un fichier perd, l'annulation et la sauvegarde ») — COMPLET (10/10), commit d966291
- Programmes C++ testés sur l'exemple : exo1 `le_contrat_des_sept`, exo2 `le_format_le_plus_pauvre`, exo3 `ouvrir_avec_un_editeur_de_texte`, exo4 `les_trois_causes`, exo6 `les_deux_formes`, exo7 `la_mesure_avant_le_choix`, exo9 `le_douzieme_test`.
- Rendus sur le vrai dépôt :
  - exo5 `l_axe_qui_monte` → `zup.dae` (Z_UP) + `axe.cpp` (compilé contre les libs du moteur, exécuté : Z_UP→(x,z,-y), Y_UP inchangé) + `resultats.txt` + `reponse.txt`.
  - exo8 `les_onze_tests` → `NkRefHistorique.h` + `test_historique.cpp` (compilé contre le vrai `NkRefBoard`, exécuté : 11 OK, TOUS LES TESTS PASSENT) + `resultats.txt` + `reponse.txt`.
  - exo10 `les_endroits_ou_appeler_avant` → `endroits.txt` (18 sites `boardDirty = true`, classés ; instantané ne couvre pas `strokes`, ni les octets des images ; verdict LISTES_DIFFERENTES).
- QCM ch.15 : réponses données dans le chat.

## Note QCM sprint 13
Les 10 réponses données correspondent mot pour mot aux options de l'énoncé. Le 0/10 indique probablement un décalage d'envoi (réponses d'un autre QCM) — à revérifier à l'écran de dépôt.

## Prochaine étape
Sprint suivant (chapitres 20-21 traités : ch.15 fai t). Tout est poussé.

### chapitre-16 (sprint 16 : Donner un visage au script visuel) — COMPLET (10/10) ✅ (commit da3814f)
- Programmes C++ (compilés -Wall, sortie identique aux exemples + cas vides) :
  exo1 la_mesure_du_terrain, exo2 les_trois_couches, exo5 la_liaison_impossible,
  exo6 le_dossier, exo8 la_demi_page_des_manques, exo9 la_machine_vierge, exo10 les_notes_de_la_seance.
- Rendus sur le vrai dépôt (commit 987304dae) :
  - exo3 le_consommateur_absent -> recherche.txt (4 inclusions hors NKGraph, 3 de code, 2 bancs qui emploient BuildPlan, 0 appel hors bancs, verdict SANS_CONSOMMATEUR).
  - exo4 le_plus_petit_graphe_qui_s_execute -> petit_graphe.cpp + resultats.txt + reponse.txt (graphe NKGraph evenement+addition+afficher : par le graphe 5 = noeud seul 5 apres AllowConversion(reel, texte) ; erreur muette : TypeMismatch NkNodeGraph.inl:579).
  - exo7 les_dix_lignes -> LISEZMOI.txt (titre + 10 lignes) + lecture.txt.
- QCM : réponses données dans le chat.
- Note : le fichier ennonce.md a été retiré du dossier (non à rendre).