
RIHEN
Academy
Tableau de bord
Le parcours
Ma progression
Mes notes
Mes rendus
Messages
Projets
Suggestions
25P904
9
FR



Tableau de bord
Le parcours
Ma progression
Mes notes
Mes rendus
Messages
Projets
Suggestions
Changer mon mot de passe
Se déconnecter
Le parcours
Sprint 16
Donner un visage au script visuel et livrer l'outil
Sprint, série, tâche : trois niveaux, et une seule chose qui se rend — la tâche.

Temps restant
1 j 10 h 54 min
Ferme le 28 déc. 2026, 23:59

Sprint 16
Dans le livre : chapitres 22 et 23.

Ce que vous saurez faire en sortant de ce chapitre. Mener le projet de bout en bout : donner un visage à un système qui existe déjà et fonctionne sans interface, puis le livrer à quelqu'un dont le métier n'est pas de programmer et le regarder s'en servir sans rien dire.

C'est là que tout le cours se rassemble.

Mesurer d'abord
Le premier travail n'est pas de dessiner : c'est de mesurer ce qui existe. Et ce que la mesure révèle ici est décisif — le système de script visuel n'a aucun consommateur, et une de ses fonctions est déclarée sans définition.

Ce qu'il ne faut pas croire. Que le système existant est une base solide. Il est riche, ce qui n'est pas la même chose. Personne n'a jamais vérifié qu'un graphe s'exécute de bout en bout. Votre premier travail est de le prouver, sur le plus petit graphe possible, avant de dessiner quoi que ce soit. Si vous découvrez que cela ne fonctionne pas, ce n'est pas un échec de votre projet : c'est son premier résultat.

La règle des trois couches
Le modèle pur du graphe, l'édition (le canevas) et la sémantique métier, chez chaque consommateur. Et un garde-fou : aucun type métier dans le cœur. C'est ce qui permet de changer le visage sans toucher au moteur.

Ce qui ne se déduit d'aucun code
Pour qui l'outil est fait, ce qu'on voit d'un nœud, ce qui est interdit et comment on le dit. Ces décisions ne sont écrites nulle part : c'est à vous de les écrire, faute de quoi elles seront prises par accident.

Le découpage se fait en cinq livraisons, chacune montrable. Une livraison qui ne se montre pas n'est pas une livraison, c'est une promesse.

Ce qu'il ne faut pas croire. Que le plus dur est de dessiner les nœuds. Le dessin est une journée. Ce qui prend des semaines, c'est ce qui arrive quand l'utilisateur fait ce que vous n'aviez pas prévu : tirer un fil dans le vide, relier un nœud à lui-même, supprimer un nœud au milieu des fils, déplacer deux nœuds superposés. C'est le rapport de un à cent entre un exemple et un outil.

Livrer
Un dossier de livraison contient ce qu'il faut pour se servir de l'outil, et rien de ce qui concerne votre travail. Un mode d'emploi de dix lignes — si vous n'y arrivez pas en dix lignes, c'est l'outil qui est en cause, pas le texte.

Puis la séance d'observation silencieuse. Le silence est la règle, et il est difficile : chaque fois que vous expliquez, vous détruisez la mesure.

Ce qu'il ne faut pas croire. Que l'utilisateur vous dira ce qui ne va pas. Il ne le fera pas, et pas par gentillesse : il ne sait pas ce qui est normal, il suppose que c'est lui qui n'a pas compris, il ne veut pas vexer quelqu'un qui a manifestement travaillé, et il a autre chose à faire. Ce que vous voyez est vrai ; ce qu'on vous dit est poli.

Après la séance : classer, corriger ce qui coûte cinq minutes, et revenir vers la personne.

Ce qu'il ne faut pas croire. Que la livraison est la dernière étape. C'est le début. Un outil livré et jamais revu n'a pas été livré : il a été abandonné avec soin. Prévoyez la deuxième version dès la première livraison — pas son contenu, que vous ne pouvez pas connaître, mais le moment où vous reviendrez.

Enfin, ce qui juge un projet : un projet réussi n'est pas un projet fini. C'est celui dont quelqu'un peut se servir, dont on sait ce qu'il ne fait pas, et qu'un autre peut reprendre. Une livraison 3 solide et documentée vaut mieux qu'une livraison 5 à moitié écrite dans laquelle personne n'ose entrer.

À savoir aussi
Le modèle pur existe déjà, la sémantique appartient à chaque consommateur. Votre projet est la couche du milieu, l'édition : elle n'existe pas encore.
Un sous-graphe n'est pas un graphe rangé dans un nœud : c'est une brique nommée, définie une fois et instanciée plusieurs fois. On corrige le groupe une fois, et toutes ses instances se corrigent.
Pendant la séance, une question posée est un défaut de l'outil : on la note, on n'y répond pas. Les notes les plus précieuses sont les contournements que la personne invente : ils donnent le problème et une solution.
Ce résumé et le cours magistral suffisent pour faire les exercices de ce sprint. Le livre du cours va plus loin : il montre le code réel du moteur, les fautes qu'on y a faites, et pourquoi. Il est disponible auprès de l'enseignant.

Moyenne
0
Série 1

QCM — Donner un visage au script visuel
0/10 tâches
Choisis une réponse par question.

1. Le projet consiste à :


Réécrire entièrement le système de script visuel du moteur

Porter Blueprint dans le moteur

Écrire un nouvel éditeur de nœuds depuis zéro

Donner un visage à un système existant
2. La couche que vous allez écrire est :


Le modèle pur du graphe

L'édition

L'exécution du graphe

La sémantique métier
3. Le garde-fou de `NkNodeGraph` interdit :


Plusieurs fils sur une même sortie

Les nœuds qui n'ont aucune entrée

Les positions des nœuds dans le modèle

Les types métier dans le cœur
4. Un sous-graphe est :


Une copie du graphe parent

Une brique nommée qu'on instancie plusieurs fois

Un graphe complet rangé à l'intérieur d'un seul nœud

Un raccourci d'affichage
5. Hors du dossier `VisualScript`, combien de fichiers de code emploient un type ou une fonction du système de blueprint ?


Deux

Un : l'en-tête qui rassemble tout Noge

Tous ceux du moteur de jeu

Aucun
6. Un outil existe :


Quand quelqu'un d'autre s'en sert sans vous

Quand il est livré

Quand il passe ses tests

Quand il compile
7. Ce qui ne doit pas figurer dans le dossier de livraison :


La liste de ce que l'outil ne fait pas

Le code source, sauf demande

Un fichier d'exemple

Un moyen de vous joindre
8. Un mode d'emploi qui ne tient pas en dix lignes signale :


Un texte mal écrit

Un outil riche

Un public mal choisi

Un outil qui demande trop de choses à apprendre
9. Pendant la séance d'observation, une question posée par l'utilisateur est :


Un défaut de l'outil

Une occasion d'expliquer

Une perte de temps

Un signe d'intérêt pour l'outil
10. Ce qu'on note en priorité pendant la séance :


Les erreurs commises par l'utilisateur

Les fonctionnalités qu'il a utilisées

Le temps total passé sur la tâche

Les contournements qu'il invente
Déposer
Répondu 0 / 10
Série 2

Exercices — Donner un visage au script visuel
0/10 tâches

La mesure du terrain
Exercice
Où déposer
ani-2053/chapitre-16/exo1-la_mesure_du_terrain/main.cpp

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo1-la_mesure_du_terrain
Les fichiers, au nom exactmain.cpp
La compilation, sans avertissementclang++ -std=c++17 -Wall main.cpp -o programme
Tu peux ajouter tes propres fichiers, mais seuls ceux nommés par la commande ci-dessus sont compilés
Le style du code — signalé, sans coûter de points
5 missions — 4 masquéesl'exemple de l'enonce, deux lieux et trois inclusions
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire un programme qui mesure un système de fichiers de code : les lignes de chaque point d'entrée, seul et avec ce qu'il inclut, les lignes par lieu, et le fichier par lequel commencer à lire.

Pourquoi ça sert
Avant de bâtir sur un système, on le mesure. Un en-tête qui inclut d'autres fichiers en cache souvent la plus grande partie. Compter les seuls en-têtes sous-estime le terrain, et la mesure dit par où commencer.

Ce que votre programme reçoit
La première ligne donne n, le nombre de fichiers, zéro ou plus. Puis n lignes :

nom lieu lignes

nom est unique, lieu dit où vit le fichier dans le dépôt, lignes est un entier de zéro ou plus. Les noms sont des mots sans espace.

Puis une ligne donne m, le nombre d'inclusions, zéro ou plus. Puis m lignes a b, qui disent que le fichier a inclut le fichier b. Les deux sont toujours des fichiers de la liste. Aucun fichier ne s'inclut lui-même, mais des inclusions peuvent former une boucle.

Exemple d'entrée :

6
Graphe.h Noyau 200
Graphe.inl Noyau 300
GrapheES.inl Noyau 250
Document.h Noyau 120
Noeuds.h Moteur 800
Valide.h Moteur 100
4
Graphe.h Graphe.inl
Graphe.h GrapheES.inl
Document.h Graphe.h
Valide.h Noeuds.h
Ce que votre programme doit afficher
Une ligne par point d'entrée, dans l'ordre de l'entrée : nom SEUL s AVEC a.

Puis une ligne LIEU lieu t par lieu, dans l'ordre de leur première apparition. Puis cinq lignes : TOTAL t, ENTREES e, CACHEES c, COMMENCER_PAR nom et PART p.

Pour l'exemple ci-dessus :

Document.h SEUL 120 AVEC 870
Valide.h SEUL 100 AVEC 900
LIEU Noyau 870
LIEU Moteur 900
TOTAL 1770
ENTREES 220
CACHEES 1550
COMMENCER_PAR Valide.h
PART 50
La règle à appliquer
Point d'entrée. Un fichier qu'aucun autre fichier n'inclut. C'est par lui qu'un lecteur arrive.

SEUL et AVEC. SEUL vaut les lignes du fichier. AVEC additionne les lignes du fichier et de tous ceux qu'il atteint par inclusions, directement ou par un autre fichier. Chaque fichier atteint compte une seule fois, même par deux chemins ou par une boucle.

Les lieux. LIEU additionne les lignes de tous les fichiers de ce lieu. TOTAL additionne les lignes de tous les fichiers.

Ce qui se cache. ENTREES additionne les SEUL des points d'entrée. CACHEES vaut TOTAL moins ENTREES.

Par où commencer. COMMENCER_PAR est le point d'entrée au plus grand AVEC. En cas d'égalité, le premier dans l'ordre de l'entrée. Sans aucun point d'entrée, on écrit AUCUN.

La part. PART vaut 100 × AVEC / TOTAL pour ce fichier, arrondi à l'entier inférieur. Sans point d'entrée ou si TOTAL vaut zéro, PART vaut 0.

Un exemple déroulé
Reprenons l'exemple.

Graphe.h est inclus par Document.h, et Noeuds.h par Valide.h : les points d'entrée sont Document.h et Valide.h.
Document.h atteint Graphe.h, qui atteint les deux .inl : 120 + 200 + 300 + 250 = 870.
Valide.h atteint Noeuds.h : 100 + 800 = 900.
TOTAL vaut 1 770. Les deux en-têtes d'entrée ne font que 220 lignes : 1 550 lignes sont cachées derrière eux.
On commence par Valide.h, qui porte 900 lignes sur 1 770, soit 50 % arrondi à l'entier inférieur.
Ce qui est attendu de vous
votre programme suit les inclusions à travers plusieurs fichiers
votre programme ne compte jamais deux fois le même fichier
votre programme garde l'ordre de l'entrée pour les points d'entrée et pour les lieux
votre programme affiche les cinq lignes de fin, même sans aucun fichier
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo1-la_mesure_du_terrain/ et mettez-y exactement ces fichiers, avec ces noms :

main.cpp
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Les pièges
Une boucle d'inclusions fait tourner sans fin un parcours qui ne retient pas ce qu'il a déjà vu.
Un fichier inclus par deux autres se compte une seule fois dans chaque AVEC.
Si tous les fichiers sont pris dans une boucle, il n'y a aucun point d'entrée.
À AVEC égal, c'est le premier point d'entrée qui gagne.
Le format de sortie, et il est strict
Le rappel du format, le même à chaque exercice
Une valeur par ligne. Aucune espace en fin de ligne. Un saut de ligne après la dernière valeur, et un seul. Aucun autre texte : pas de message, pas d'invite, pas de titre.

La plateforme compare votre sortie à la sortie attendue, caractère par caractère. Une espace en trop fait échouer un programme juste.

Déposer
Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo1-la_mesure_du_terrain

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

Les trois couches
Exercice
Où déposer
ani-2053/chapitre-16/exo2-les_trois_couches/main.cpp

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo2-les_trois_couches
Les fichiers, au nom exactmain.cpp
La compilation, sans avertissementclang++ -std=c++17 -Wall main.cpp -o programme
Tu peux ajouter tes propres fichiers, mais seuls ceux nommés par la commande ci-dessus sont compilés
Le style du code — signalé, sans coûter de points
5 missions — 4 masquéesl'exemple de l'enonce, un canevas qui franchit la ligne
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire un programme qui vérifie la séparation en trois couches d'un système de graphes. Il signale toute couche qui emploie une couche au-dessus d'elle, et tout test de type métier hors de la couche du métier.

Pourquoi ça sert
Un système de graphes partagé par les matériaux, l'animation et le script tient par une règle : le modèle ne sait rien du métier, l'édition non plus. Un seul test sur le mot « son » dans le cœur, et la règle tombe.

Ce que votre programme reçoit
Des lignes jusqu'à la fin de l'entrée. Chacune a l'une de ces trois formes :

COMPOSANT nom couche : un composant et sa couche, 1, 2 ou 3 ;
UTILISE a b : le composant a emploie le composant b ;
TESTE a mot : le composant a contient un test sur le type métier mot, du genre if (type == "son").
La couche 1 est le modèle pur du graphe, la couche 2 l'édition, le canevas, la couche 3 le métier de chaque consommateur. Un composant n'est déclaré qu'une fois, et sa déclaration peut venir après une ligne qui le nomme. Les noms sont des mots sans espace.

Exemple d'entrée :

COMPOSANT Graphe 1
COMPOSANT Canevas 2
COMPOSANT Materiaux 3
COMPOSANT Audio 3
UTILISE Canevas Graphe
UTILISE Materiaux Canevas
UTILISE Graphe Materiaux
TESTE Canevas texture
TESTE Audio son
UTILISE Audio Mixeur
Ce que votre programme doit afficher
Une ligne par ligne UTILISE ou TESTE, dans l'ordre, recopiée et suivie de son verdict.

Puis sept lignes : COUCHE1 x, COUCHE2 y, COUCHE3 z, MONTEES m, GARDE_FOU g, INCONNUS i, et A_REVOIR suivi des composants fautifs, ou du mot AUCUN.

Pour l'exemple ci-dessus :

UTILISE Canevas Graphe OK
UTILISE Materiaux Canevas OK
UTILISE Graphe Materiaux MONTEE
TESTE Canevas texture GARDE_FOU
TESTE Audio son OK
UTILISE Audio Mixeur INCONNU
COUCHE1 1
COUCHE2 1
COUCHE3 2
MONTEES 1
GARDE_FOU 1
INCONNUS 1
A_REVOIR Graphe Canevas
La règle à appliquer
UTILISE a b. Si a ou b n'est déclaré nulle part : INCONNU. Sinon, si la couche de a est plus petite que celle de b : MONTEE, une couche qui emploie une couche au-dessus d'elle. Sinon : OK. Employer sa propre couche ou une couche en dessous est permis.

TESTE a mot. Si a n'est déclaré nulle part : INCONNU. Sinon, si a est en couche 1 ou 2 : GARDE_FOU, un type métier là où il est interdit. En couche 3 : OK, c'est là que vit le métier.

Les compteurs. COUCHE1, COUCHE2 et COUCHE3 comptent les composants déclarés dans chaque couche. MONTEES, GARDE_FOU et INCONNUS comptent les verdicts.

A_REVOIR liste le composant a de chaque ligne MONTEE ou GARDE_FOU, une seule fois, dans l'ordre de sa première faute. Sans aucune faute, on écrit AUCUN.

Un exemple déroulé
Reprenons l'exemple.

Canevas, en couche 2, emploie Graphe, en couche 1 : vers le bas, OK. Materiaux, en couche 3, emploie le canevas : OK.
Graphe emploie Materiaux : le modèle pur dépend du métier. C'est une MONTEE.
Canevas teste le mot texture : l'édition décide de ce qu'est un type. C'est le GARDE_FOU.
Audio, en couche 3, peut tester son.
Mixeur n'est déclaré nulle part : INCONNU.
À revoir, dans l'ordre des fautes : Graphe, puis Canevas.
Ce qui est attendu de vous
votre programme lit toute l'entrée avant de juger, car une déclaration peut venir après
votre programme compare les couches dans le bon sens
votre programme ne cite qu'une fois un composant à revoir
votre programme affiche les sept lignes de fin, même sans aucune ligne à juger
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo2-les_trois_couches/ et mettez-y exactement ces fichiers, avec ces noms :

main.cpp
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Les pièges
La couche 2 qui emploie la couche 3 est une montée : l'édition ne doit pas connaître le métier.
Un composant qui s'emploie lui-même reste dans sa couche : OK.
Un INCONNU n'est pas une faute à revoir : il ne va pas dans A_REVOIR.
Une entrée faite seulement de déclarations n'affiche que les sept lignes de fin.
Le format de sortie, et il est strict
Le rappel du format, le même à chaque exercice
Une valeur par ligne. Aucune espace en fin de ligne. Un saut de ligne après la dernière valeur, et un seul. Aucun autre texte : pas de message, pas d'invite, pas de titre.

La plateforme compare votre sortie à la sortie attendue, caractère par caractère. Une espace en trop fait échouer un programme juste.

Déposer
Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo2-les_trois_couches

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

Le consommateur absent
Exercice
Où déposer
ani-2053/chapitre-16/exo3-le_consommateur_absent/recherche.txt

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo3-le_consommateur_absent
Les fichiers, au nom exactrecherche.txt
3 missionsun commit et une recherche des inclusions · les trois nombres, dans l'ordre · la definition cherchee, les appels, et le verdict
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Chercher, dans le vrai dépôt du moteur, qui inclut le plan d'évaluation du cœur de graphe et qui l'emploie. Chercher ensuite la définition de la fonction qui le fabrique, et qui l'appelle. Rendre les commandes, les résultats, et ce qu'on en conclut.

Pourquoi ça sert
Un système sans consommateur n'a jamais été prouvé. Le dire n'est pas un jugement, c'est une recherche. Encore faut-il distinguer un fichier qui inclut d'un fichier qui emploie, un programme qui se sert d'un système d'un banc qui le vérifie, et du code d'un commentaire.

Comment faire
Placez-vous à la racine du dépôt du moteur. Relevez le commit du jour avec git log -1 --format=%h.
Le cœur de graphe vit dans Kernel/Runtime/NKGraph. Dans src/NKGraph/NkGraphDocument.h, la fonction BuildPlan fabrique un plan d'évaluation, NkEvalPlan. Lisez ce que l'en-tête dit de ce plan, et ce que NkNodeGraph.h, à côté, dit de ceux qui l'évaluent.
Cherchez toutes les lignes du dépôt qui incluent NkGraphDocument.h, avec git grep -n. Gardez celles qui sont hors du dossier Kernel/Runtime/NKGraph.
Pour chacune, ouvrez le fichier. Dites si c'est du code, un commentaire ou une page de documentation. Dites aussi si le fichier appartient à une bibliothèque ou à un banc d'essai : son en-tête le dit.
Pour chaque fichier de code qui inclut, cherchez s'il emploie le plan : un appel à BuildPlan, ou un NkEvalPlan. Inclure n'est pas employer : notez ce que le fichier prend d'autre dans l'en-tête.
Cherchez ensuite toutes les mentions de BuildPlan dans le dépôt, et classez-les fichier par fichier : déclaration, définition, appel, commentaire, documentation, ou texte qu'un banc affiche.
Une définition porte un corps entre accolades. Si vous n'en trouvez aucune, écrivez AUCUNE. Pour chaque appel, dites s'il est dans une bibliothèque ou dans un banc d'essai.
Dans recherche.txt, écrivez commit : , puis La commande des inclusions : suivie de votre recherche exacte.
Écrivez Hors du dossier :, Dont du code : et Ceux qui l'emploient :, chacun suivi d'un nombre, puis les fichiers concernés : bibliothèque ou banc, et ce qu'ils prennent.
Écrivez La commande de la definition :, votre recherche exacte, puis La definition : suivie d'un fichier et d'une ligne, ou de AUCUNE. Écrivez ensuite Appels hors des bancs : suivi d'un nombre.
Écrivez enfin Mon verdict : suivi de SANS_CONSOMMATEUR ou CONSOMME, et d'une phrase qui le justifie. Un banc d'essai vérifie un système, il ne s'en sert pas : il ne compte pas comme consommateur.
En anglais, les étiquettes sont The include command :, Outside the folder :, Of which code :, Those that use it :, The definition command :, The definition :, Calls outside the benches : et My verdict :.
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo3-le_consommateur_absent/ et mettez-y exactement ces fichiers, avec ces noms :

recherche.txt
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Ce que la machine vérifie
Avant qu'un correcteur voie votre rendu, la plateforme contrôle ceci et vous montre le résultat tout de suite. S'il manque un fichier, votre rendu n'est pas lu : corrigez et redéposez. Les autres contrôles vous préviennent, mais ils ne font pas la note : c'est le correcteur qui note.

recherche.txt est rendu, avec son nom exact
il porte un commit et une recherche sur NkGraphDocument
il porte les trois nombres
il porte une recherche sur BuildPlan, la définition trouvée ou AUCUNE, le nombre d'appels hors des bancs, et un verdict parmi les deux mots permis
Comment vous serez noté
Ce qui est vérifié	Points
le fichier est rendu, au commit cité	2
les deux commandes se relancent et donnent ce qui est écrit	4
chaque ligne trouvée est classée : code, commentaire, documentation, bibliothèque ou banc	5
inclure et employer sont distingués, fichier par fichier	5
le verdict découle des nombres, et la phrase le dit	4
Total	20
Les pièges
Un nombre recopié d'un document plutôt que compté se voit : le pair relance votre commande.
Une ligne trouvée dans un commentaire, une page .md ou la sortie d'un banc n'est pas un appel.
Un fichier peut inclure un en-tête pour n'en prendre que quelques noms, sans employer le plan qu'il fabrique.
Déposer
Cette tâche est corrigée par une personne, pas par une machine : le verdict arrive après relecture.

Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo3-le_consommateur_absent

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

Le plus petit graphe qui s'exécute
Exercice
Où déposer
ani-2053/chapitre-16/exo4-le_plus_petit_graphe_qui_s_execute/petit_graphe.cpp, resultats.txt, reponse.txt

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo4-le_plus_petit_graphe_qui_s_execute
Les fichiers, au nom exactpetit_graphe.cpp, resultats.txt, reponse.txt
Le style du code — signalé, sans coûter de points
3 missionsle programme qui construit le graphe et son plan · les trois nombres du programme · le point d'arret, sa ligne et son temoin
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Construire dans le code, avec le vrai cœur de graphe du moteur, le plus petit graphe : un événement, une addition, un affichage. Faire exécuter son plan, et dire précisément où cela s'arrête s'il ne donne pas le bon nombre.

Pourquoi ça sert
Avant de dessiner une seule boîte, on prouve que le système exécute un graphe de bout en bout. Si ce n'est pas le cas, ce n'est pas un échec : c'est le premier résultat du projet, et il change tout ce qui suit.

Comment faire
Placez-vous à la racine du dépôt du moteur. Relevez le commit du jour avec git log -1 --format=%h. Le moteur n'a pas besoin d'être construit.
Lisez Kernel/Runtime/NKGraph/src/NKGraph/NkNodeGraph.h : RegisterType, AddNode, AddSocket, SetSocketDefault, SocketDefault et Connect. Puis NkGraphDocument.h, à côté : AddGraph, SetRoot, GraphAt, BuildPlan, NkEvalPlan et NK_EVAL_NO_SOURCE.
Le cœur ne connaît aucun nœud : c'est vous qui les déclarez. Écrivez petit_graphe.cpp, qui inclut NKGraph/NkGraphDocument.h et porte un main.
Dans un NkGraphDocument, créez un graphe et faites-en la racine. Enregistrez-y deux types, reel et texte.
Ajoutez un nœud evenement, avec une sortie d'exécution apres. Une prise d'exécution se déclare avec NkSocketFamily::Exec.
Ajoutez un nœud addition, avec deux entrées A et B et une sortie resultat, toutes de type reel. Donnez à A et B les valeurs par défaut 2 et 3, avec NkValueReal.
Ajoutez un nœud afficher, avec une entrée d'exécution avant et une entrée texte de type texte.
Avec Connect, reliez apres à avant, puis resultat à texte. Appelez ensuite BuildPlan.
Le cœur n'exécute rien : la boucle est à vous. Parcourez les étapes du plan dans l'ordre. Une entrée prend la valeur de l'étape qui la produit ; si elle est libre, sa valeur par défaut, sinon 0. L'addition fait la somme, l'affichage garde ce qui arrive sur texte.
Affichez par le graphe : x, où x est ce qui arrive à l'affichage. Calculez ensuite l'addition seule, avec ses deux valeurs par défaut, et affichez le noeud seul : y.
Construisez depuis la racine du dépôt, en remplaçant P par le dossier de votre fichier : F=Kernel/Foundation; clang++ -std=c++17 -w -include new -IKernel/Runtime/NKGraph/src -I$F/NKContainers/src -I$F/NKContainers/pch -I$F/NKCore/src -I$F/NKCore/pch -I$F/NKMemory/src -I$F/NKMemory/pch -I$F/NKPlatform/src -I$F/NKMath/src -o petit_graphe P/petit_graphe.cpp $(find $F/NKCore/src $F/NKMemory/src $F/NKContainers/src -name '*.cpp'). g++ convient aussi. -include new n'est pas décoratif : des fichiers de NKMemory emploient le new de placement sans inclure <new>.
Recopiez la sortie du programme dans resultats.txt.
Si les deux nombres diffèrent, cherchez où la valeur se perd. Affichez ce que rend chaque Connect, avec NkLinkErrorName, ce que rend BuildPlan, avec NkPlanErrorName, et le nombre d'étapes du plan.
Trouvez ce qui manque à votre programme, sans toucher au dépôt. Relancez, et ajoutez à resultats.txt la nouvelle valeur, sous la forme apres correction : z. Si les deux nombres étaient égaux, recopiez la même.
Dans reponse.txt, écrivez commit : , puis Ou cela s'arrete : suivi d'un mot. CONSTRUCTION : le compilateur refuse. EDITION_DE_LIENS : l'éditeur de liens refuse. VALIDATION : le cœur refuse un lien ou le plan. EVALUATION : tout est accepté, et la valeur se perd en calculant. NULLE_PART : le bon nombre sort du premier coup.
Écrivez La ligne :, le fichier du dépôt et le numéro de ligne où cela se joue, puis Le temoin :, les trois nombres et ce qu'ils prouvent.
Écrivez enfin Ce que le projet devra faire :, en une ou deux phrases.
En anglais, through the graph :, the node alone : et after the fix : sont acceptés, et les étiquettes sont Where it stops :, The line :, The witness : et What the project must do :.
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo4-le_plus_petit_graphe_qui_s_execute/ et mettez-y exactement ces fichiers, avec ces noms :

petit_graphe.cpp
resultats.txt
reponse.txt
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Ce que la machine vérifie
Avant qu'un correcteur voie votre rendu, la plateforme contrôle ceci et vous montre le résultat tout de suite. S'il manque un fichier, votre rendu n'est pas lu : corrigez et redéposez. Les autres contrôles vous préviennent, mais ils ne font pas la note : c'est le correcteur qui note.

les trois fichiers sont rendus, avec les noms exacts
petit_graphe.cpp inclut un en-tête de NKGraph, appelle Connect et BuildPlan, et porte un main
resultats.txt porte les trois nombres
reponse.txt porte un commit, un point d'arrêt parmi les cinq mots permis, une ligne et un témoin
Comment vous serez noté
Ce qui est vérifié	Points
les trois fichiers sont rendus, au commit cité	2
le graphe est bien celui demandé, et il se construit	4
les nombres affichés sont ceux que le programme rend	3
le point d'arrêt est localisé à une ligne précise du dépôt, qui se vérifie en l'ouvrant	6
la correction tient dans le programme, et la conséquence pour le projet en découle	5
Total	20
Les pièges
Un programme qui tourne sans erreur n'a pas forcément calculé : comparez au nœud calculé seul.
Un code de retour que personne ne lit est une erreur muette : le programme continue, et la valeur manque.
La boucle qui parcourt le plan est la vôtre : vérifiez-la sur le nœud seul, sinon vous chercherez dans le dépôt une faute qui est chez vous.
Déposer
Cette tâche est corrigée par une personne, pas par une machine : le verdict arrive après relecture.

Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo4-le_plus_petit_graphe_qui_s_execute

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

La liaison impossible
Exercice
Où déposer
ani-2053/chapitre-16/exo5-la_liaison_impossible/main.cpp

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo5-la_liaison_impossible
Les fichiers, au nom exactmain.cpp
La compilation, sans avertissementclang++ -std=c++17 -Wall main.cpp -o programme
Tu peux ajouter tes propres fichiers, mais seuls ceux nommés par la commande ci-dessus sont compilés
Le style du code — signalé, sans coûter de points
5 missions — 4 masquéesl'exemple de l'enonce, politique qui signale
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire un programme qui relie des nœuds par leurs prises typées. Il refuse ce qui n'a pas de sens, traite la faute de type selon la politique choisie, puis donne l'ordre d'évaluation du graphe.

Pourquoi ça sert
Relier une sortie de nombre à une entrée de texte n'a pas de sens. On peut l'empêcher, le signaler en rouge, ou l'ignorer jusqu'à l'exécution. Les trois ne se valent pas, et ignorer est ce qu'on obtient si l'on ne décide rien.

Ce que votre programme reçoit
La première ligne donne la politique : EMPECHER, SIGNALER ou IGNORER. Puis des lignes jusqu'à la fin de l'entrée, traitées dans l'ordre :

NOEUD nom : un nœud ;
ENTREE noeud prise type : une prise d'entrée du nœud ;
SORTIE noeud prise type : une prise de sortie du nœud ;
CONVERSION de vers : une sortie de type de peut alimenter une entrée de type vers, et pas l'inverse ;
LIER a sortie b entree : relier la sortie sortie du nœud a à l'entrée entree du nœud b.
Un nœud est déclaré une fois, avant ses prises. Deux prises d'un même nœud, dans le même sens, ont des noms différents. Tous les noms sont des mots sans espace.

Exemple d'entrée :

SIGNALER
NOEUD Debut
NOEUD Ajout
NOEUD Afficher
SORTIE Debut valeur reel
ENTREE Ajout a reel
ENTREE Ajout b reel
SORTIE Ajout somme reel
ENTREE Afficher texte chaine
LIER Debut valeur Ajout a
LIER Ajout somme Afficher texte
LIER Afficher texte Ajout b
LIER Ajout somme Ajout b
LIER Debut valeur Ajout a
Ce que votre programme doit afficher
Une ligne par ligne LIER, recopiée et suivie de son résultat.

Puis cinq lignes : LIENS k, FAUTIFS f, SIGNALES s, ORDRE suivi des nœuds, et EXECUTION suivi de OK ou ECHEC.

Pour l'exemple ci-dessus :

LIER Debut valeur Ajout a ACCEPTE
LIER Ajout somme Afficher texte ROUGE
LIER Afficher texte Ajout b REFUSE SENS
LIER Ajout somme Ajout b REFUSE MEME_NOEUD
LIER Debut valeur Ajout a ACCEPTE REMPLACE
LIENS 2
FAUTIFS 1
SIGNALES 1
ORDRE Debut Ajout Afficher
EXECUTION ECHEC
La règle à appliquer
Chaque LIER passe ces contrôles dans l'ordre, et s'arrête au premier qui refuse :

a ou b n'est pas un nœud déclaré : REFUSE NOEUD_INCONNU.
a et b sont le même nœud : REFUSE MEME_NOEUD.
sortie n'est pas une sortie de a, ou entree n'est pas une entrée de b. Si sortie est une entrée de a, ou entree une sortie de b : REFUSE SENS. Sinon : REFUSE PRISE_INCONNUE.
Les types sont compatibles s'ils sont égaux, ou si une CONVERSION du type de la sortie vers celui de l'entrée a déjà été lue. Sinon, c'est une faute de type. Avec EMPECHER : REFUSE TYPE.
S'il existe déjà un chemin de liens de b jusqu'à a, le lien fermerait une boucle : REFUSE BOUCLE, quelle que soit la politique.
Sinon le lien est posé. Une entrée n'a qu'une source : si l'entrée avait déjà un lien, l'ancien disparaît et on ajoute REMPLACE. Le résultat est ROUGE pour une faute de type avec SIGNALER, et ACCEPTE dans tous les autres cas, faute de type avec IGNORER comprise.

La fin. LIENS compte les liens restants, FAUTIFS ceux qui portent une faute de type. SIGNALES vaut FAUTIFS avec SIGNALER, 0 sinon. EXECUTION vaut ECHEC s'il reste un lien fautif, OK sinon.

L'ordre. Faites des passes sur les nœuds, dans l'ordre de déclaration. Écrivez tout nœud pas encore écrit dont toutes les sources sont déjà écrites, y compris plus tôt dans la même passe. Arrêtez quand tout est écrit. Sans aucun nœud, ORDRE AUCUN.

Un exemple déroulé
Reprenons l'exemple.

Debut valeur vers Ajout a : deux réels, ACCEPTE.
Ajout somme vers Afficher texte : un réel dans une chaîne, sans conversion. La politique SIGNALER pose le lien en ROUGE.
Afficher texte est une entrée, pas une sortie : REFUSE SENS.
Ajout vers Ajout : REFUSE MEME_NOEUD, avant même de regarder les prises.
Relier encore Ajout a remplace le premier lien : ACCEPTE REMPLACE.
Il reste deux liens, dont un fautif et signalé. Une seule passe écrit Debut, Ajout, Afficher. L'exécution échoue sur le lien rouge.
Ce qui est attendu de vous
votre programme applique les contrôles dans l'ordre donné
votre programme remplace la source d'une entrée au lieu d'en ajouter une
votre programme refuse une boucle quelle que soit la politique
votre programme affiche les cinq lignes de fin, même sans aucun nœud
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo5-la_liaison_impossible/ et mettez-y exactement ces fichiers, avec ces noms :

main.cpp
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Les pièges
Une conversion est dirigée : reel vers vecteur n'autorise pas vecteur vers reel.
Avec IGNORER, un lien fautif s'affiche ACCEPTE comme un bon lien : seule l'exécution le révèle.
Un lien remplacé disparaît avec sa faute : il ne compte plus dans FAUTIFS.
Une sortie peut alimenter plusieurs entrées : seule une entrée est limitée à une source.
Le format de sortie, et il est strict
Le rappel du format, le même à chaque exercice
Une valeur par ligne. Aucune espace en fin de ligne. Un saut de ligne après la dernière valeur, et un seul. Aucun autre texte : pas de message, pas d'invite, pas de titre.

La plateforme compare votre sortie à la sortie attendue, caractère par caractère. Une espace en trop fait échouer un programme juste.

Déposer
Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo5-la_liaison_impossible

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

Le dossier
Exercice
Où déposer
ani-2053/chapitre-16/exo6-le_dossier/main.cpp

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo6-le_dossier
Les fichiers, au nom exactmain.cpp
La compilation, sans avertissementclang++ -std=c++17 -Wall main.cpp -o programme
Tu peux ajouter tes propres fichiers, mais seuls ceux nommés par la commande ci-dessus sont compilés
Le style du code — signalé, sans coûter de points
5 missions — 4 masquéesl'exemple de l'enonce, un dossier presque pret
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire un programme qui contrôle un dossier de livraison. Il vérifie les six éléments qu'un artiste doit y trouver, et repère les fichiers de code source qui n'ont rien à y faire.

Pourquoi ça sert
Un outil existe le jour où quelqu'un d'autre s'en sert sans vous. Le dossier qu'on lui remet décide de ce premier jour : un fichier qui manque, et l'outil ne se lance pas. Un dossier src, et l'artiste croit qu'il doit en faire quelque chose.

Ce que votre programme reçoit
La première ligne donne n, le nombre de fichiers du dossier, zéro ou plus. Puis n lignes :

chemin lignes

chemin est relatif au dossier, avec / entre les sous-dossiers. lignes est le nombre de lignes de texte du fichier, 0 pour un fichier binaire ou vide. Les extensions sont écrites en minuscules.

Puis une ligne donne m, le nombre de fichiers dont le programme a besoin pour se lancer, zéro ou plus. Puis m lignes, un chemin exact chacune.

Exemple d'entrée :

8
NkGraphe.exe 0
NKCore.dll 0
exemples/demo.nkgraph 40
LISEZMOI.txt 11
MANQUES.txt 6
CONTACT.txt 2
src/main.cpp 300
polices/Antonio.ttf 0
3
NKCore.dll
NKGui.dll
polices/Antonio.ttf
Ce que votre programme doit afficher
Neuf lignes, dans cet ordre :

PROGRAMME OK nom, PROGRAMME DOUTEUX nom ou PROGRAMME MANQUE ;
BESOINS OK, ou BESOINS MANQUE suivi des chemins absents ;
EXEMPLE, MODE_D_EMPLOI, MANQUES et CONTACT, chacun suivi de son état ;
SOURCES k, puis A_RETIRER suivi des chemins, ou du mot AUCUN ;
VERDICT LIVRABLE ou VERDICT A_REPRENDRE.
Pour l'exemple ci-dessus :

PROGRAMME OK NkGraphe.exe
BESOINS MANQUE NKGui.dll
EXEMPLE OK
MODE_D_EMPLOI OK
MANQUES OK
CONTACT OK
SOURCES 1
A_RETIRER src/main.cpp
VERDICT A_REPRENDRE
La règle à appliquer
Le programme. Le premier fichier .exe à la racine, sans / dans son chemin. S'il n'y en a pas : MANQUE. S'il s'appelle a.exe, ou si son nom contient debug en majuscules ou minuscules : DOUTEUX, suivi du nom. Sinon : OK, suivi du nom.

Les besoins. Chaque chemin demandé doit figurer exactement dans le dossier. Les absents se listent dans l'ordre des besoins.

L'exemple. OK si au moins un fichier est dans exemples/, sous un nom non vide. Sinon MANQUE.

Le mode d'emploi. LISEZMOI.txt à la racine : un titre et dix lignes, onze au plus. Absent ou de 0 ligne : MANQUE. Plus de onze lignes : TROP_LONG. Sinon OK.

Les manques et le contact. MANQUES.txt et CONTACT.txt à la racine, d'au moins une ligne : OK. Sinon MANQUE.

Les sources. Un fichier en .cpp, .h, .hpp ou .inl, ou rangé sous un dossier nommé src à n'importe quelle profondeur. A_RETIRER les liste dans l'ordre de l'entrée.

Le verdict. LIVRABLE si le programme est OK, les besoins OK, les quatre éléments OK et SOURCES 0. Sinon A_REPRENDRE.

Un exemple déroulé
Reprenons l'exemple.

NkGraphe.exe est à la racine, sous un nom propre : OK.
NKCore.dll et polices/Antonio.ttf sont livrés, NKGui.dll non. L'outil ne se lancera pas chez l'artiste, alors qu'il marchait chez vous.
exemples/demo.nkgraph sert d'exemple. LISEZMOI.txt tient en onze lignes, MANQUES.txt et CONTACT.txt sont là.
src/main.cpp est du code source : une source, à retirer.
Deux problèmes : le dossier est à reprendre.
Ce qui est attendu de vous
votre programme cherche le programme et les trois textes à la racine seulement
votre programme compare les chemins des besoins exactement
votre programme repère un dossier src à toute profondeur
votre programme affiche les neuf lignes, même pour un dossier vide
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo6-le_dossier/ et mettez-y exactement ces fichiers, avec ces noms :

main.cpp
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Les pièges
Un .exe rangé dans un sous-dossier ne se lance pas d'un double-clic à l'ouverture du dossier : il ne compte pas.
Un fichier nommé cpp.txt n'est pas une source, un fichier sous lib/src/ en est une.
Un fichier texte vide ne vaut pas mieux qu'un fichier absent.
Un programme DOUTEUX suffit à rendre le dossier à reprendre.
Le format de sortie, et il est strict
Le rappel du format, le même à chaque exercice
Une valeur par ligne. Aucune espace en fin de ligne. Un saut de ligne après la dernière valeur, et un seul. Aucun autre texte : pas de message, pas d'invite, pas de titre.

La plateforme compare votre sortie à la sortie attendue, caractère par caractère. Une espace en trop fait échouer un programme juste.

Déposer
Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo6-le_dossier

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

Les dix lignes
Exercice
Où déposer
ani-2053/chapitre-16/exo7-les_dix_lignes/LISEZMOI.txt, lecture.txt

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo7-les_dix_lignes
Les fichiers, au nom exactLISEZMOI.txt, lecture.txt
4 missionsun titre et les lignes 1 a 5, sans jargon · les lignes 6 a 10, et aucune onzieme · le lecteur et le compte sur dix · les lignes relues, les recritures, l'outil
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire le mode d'emploi de votre outil en dix lignes exactement, sans un mot technique. Le faire lire à quelqu'un qui n'a jamais vu l'outil, compter les lignes comprises, et récrire celles qui ne le sont pas.

Pourquoi ça sert
Dix lignes, et pas une de plus : c'est un test de conception. Si l'usage ne tient pas en dix lignes, c'est l'outil qui demande trop de choses à apprendre. Et seul un lecteur neuf dit si une ligne se comprend.

Comment faire
Votre outil est l'éditeur de nœuds du projet, au point où il en est. À défaut, prenez un autre outil que vous avez écrit dans ce cours.
Dans LISEZMOI.txt, écrivez une première ligne : le nom de l'outil et ce qu'il est, en quelques mots.
Puis dix lignes numérotées 1. à 10., et pas une de plus. Chacune commence par un geste : double-cliquez, glissez, appuyez, cliquez.
Rangez-les dans l'ordre de ce qu'on fait, pas dans l'ordre de ce que le programme contient. La dernière dit où chercher le reste.
N'employez aucun mot technique : ni sérialiser, ni importer, ni instance, ni aucun mot qu'un artiste ne dit pas.
Faites lire ce texte à quelqu'un qui n'a jamais vu l'outil, puis laissez-le essayer sans rien dire.
Notez chaque ligne qu'il relit deux fois, ou qu'il ne suit pas.
Dans lecture.txt, écrivez Le lecteur :, qui il est, sans son nom : son métier, et s'il programme.
Écrivez Lignes comprises : suivi d'un nombre sur 10, sous la forme 7/10, puis Lignes relues : suivi de leurs numéros, ou du mot aucune.
Écrivez Mes recritures :, chaque ligne récrite à partir du geste. Puis Ce que je change dans l'outil :, ce que la lecture a montré.
En anglais, les étiquettes sont The reader :, Lines understood :, Lines reread :, My rewrites : et What I change in the tool :.
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo7-les_dix_lignes/ et mettez-y exactement ces fichiers, avec ces noms :

LISEZMOI.txt
lecture.txt
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Ce que la machine vérifie
Avant qu'un correcteur voie votre rendu, la plateforme contrôle ceci et vous montre le résultat tout de suite. S'il manque un fichier, votre rendu n'est pas lu : corrigez et redéposez. Les autres contrôles vous préviennent, mais ils ne font pas la note : c'est le correcteur qui note.

les deux fichiers sont rendus, avec les noms exacts
LISEZMOI.txt porte un titre et dix lignes numérotées de 1 à 10, sans onzième, et sans les mots sérialiser, importer ou instance
lecture.txt porte le lecteur et le compte sur 10
lecture.txt porte les lignes relues, les récritures et ce qui change dans l'outil
Comment vous serez noté
Ce qui est vérifié	Points
les deux fichiers sont rendus	2
les dix lignes suivent l'ordre des gestes, et la dernière dit où chercher	5
aucun mot ne demande de savoir programmer	3
la lecture a eu lieu avec un lecteur neuf, et le compte est crédible	4
chaque ligne relue est récrite à partir d'un geste	3
ce qui change dans l'outil découle de la lecture	3
Total	20
Les pièges
Une onzième ligne se voit : le correcteur la cherche.
Un lecteur qui connaît déjà l'outil ne prouve rien.
Une ligne qui décrit une fonctionnalité au lieu d'un geste est presque toujours relue.
Déposer
Cette tâche est corrigée par une personne, pas par une machine : le verdict arrive après relecture.

Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo7-les_dix_lignes

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

La demi-page des manques
Exercice
Où déposer
ani-2053/chapitre-16/exo8-la_demi_page_des_manques/main.cpp

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo8-la_demi_page_des_manques
Les fichiers, au nom exactmain.cpp
La compilation, sans avertissementclang++ -std=c++17 -Wall main.cpp -o programme
Tu peux ajouter tes propres fichiers, mais seuls ceux nommés par la commande ci-dessus sont compilés
Le style du code — signalé, sans coûter de points
5 missions — 4 masquéesl'exemple de l'enonce, cinq lignes dont trois a revoir
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire un programme qui relit, ligne par ligne, la demi-page où l'on dit ce que l'outil ne fait pas. Il y repère les excuses, les promesses de date et le jargon de programmeur.

Pourquoi ça sert
La liste de ce qui manque s'écrit pour un lecteur qui ne programme pas. Sans excuse, sans promesse qu'on ne tiendra peut-être pas, et sans mot qu'il ne comprend pas. Une phrase honnête et courte vaut mieux qu'une page d'explications.

Ce que votre programme reçoit
Les lignes de la demi-page, jusqu'à la fin de l'entrée. Le texte est en français, accents compris. Une ligne vide ou faite d'espaces est ignorée et ne reçoit pas de numéro.

Exemple d'entrée :

L'outil ne sait pas recadrer une image.
Désolé, l'annulation ne remonte que de cinquante gestes.
Le recadrage arrivera dans la prochaine version.

Une texture de plus de 8192 pixels est refusée.
Les fichiers ne s'ouvrent que depuis le menu.
Ce que votre programme doit afficher
Une ligne par ligne non vide : son numéro, à partir de 1, puis OK, ou les fautes trouvées dans l'ordre EXCUSE, PROMESSE, JARGON.

Puis six lignes : LIGNES n, EXCUSES x, PROMESSES p, JARGONS j, LONGUEUR suivi de OK ou TROP_LONG, et VERDICT suivi de HONNETE, A_RECRIRE ou VIDE.

Pour l'exemple ci-dessus :

1 OK
2 EXCUSE
3 PROMESSE
4 JARGON
5 OK
LIGNES 5
EXCUSES 1
PROMESSES 1
JARGONS 1
LONGUEUR OK
VERDICT A_RECRIRE
La règle à appliquer
Les mots. Un mot est une suite de lettres et de chiffres. Tout autre caractère le coupe : espace, apostrophe, virgule, point, deux-points. Toute lettre accentuée fait partie du mot. On passe les lettres A à Z en minuscules avant de comparer.

Les trois listes. Un mot compte s'il est exactement dans la liste :

excuses : désolé, désolée, désolés, malheureusement, pardon, excusez, hélas ;
promesses : bientôt, prochaine, prochainement, futur, future, ultérieurement, et toute année écrite en quatre chiffres qui commence par 20 ;
jargon : texture, sérialiser, sérialisation, importer, instance, compiler, pointeur, mémoire, bibliothèque, shader.
Une ligne reçoit chaque faute au plus une fois.

Les totaux. EXCUSES, PROMESSES et JARGONS comptent les lignes qui portent cette faute. LONGUEUR vaut TROP_LONG au-delà de vingt lignes non vides : ce n'est plus une demi-page.

Le verdict. VIDE s'il n'y a aucune ligne. HONNETE si aucune ligne n'a de faute et que la longueur est OK. Sinon A_RECRIRE.

Un exemple déroulé
Reprenons l'exemple.

Ligne 1 : un fait, sans faute.
Ligne 2 : Désolé devient désolé, une excuse.
Ligne 3 : prochaine promet une date qu'on ne tiendra peut-être pas.
La ligne vide ne compte pas : la phrase sur la texture est la ligne 4. Le mot texture ne dit rien à un artiste qui ne programme pas. 8192 n'est pas une année : il ne commence pas par 20.
Ligne 5 : un fait.
Cinq lignes, trois fautives : la demi-page est à récrire.
Ce qui est attendu de vous
votre programme découpe les mots sur tout ce qui n'est ni lettre ni chiffre
votre programme compare des mots entiers, pas des morceaux
votre programme ne numérote pas les lignes vides
votre programme affiche les six lignes de fin, même pour une page vide
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo8-la_demi_page_des_manques/ et mettez-y exactement ces fichiers, avec ces noms :

main.cpp
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Les pièges
20270 a cinq chiffres : ce n'est pas une année.
TEXTURE en majuscules est le même mot que texture.
sérialise n'est pas dans la liste : seuls sérialiser et sérialisation y sont.
Vingt-deux lignes sans faute restent à récrire : elles sont trop longues.
Le format de sortie, et il est strict
Le rappel du format, le même à chaque exercice
Une valeur par ligne. Aucune espace en fin de ligne. Un saut de ligne après la dernière valeur, et un seul. Aucun autre texte : pas de message, pas d'invite, pas de titre.

La plateforme compare votre sortie à la sortie attendue, caractère par caractère. Une espace en trop fait échouer un programme juste.

Déposer
Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo8-la_demi_page_des_manques

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

La machine vierge
Exercice
Où déposer
ani-2053/chapitre-16/exo9-la_machine_vierge/main.cpp

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo9-la_machine_vierge
Les fichiers, au nom exactmain.cpp
La compilation, sans avertissementclang++ -std=c++17 -Wall main.cpp -o programme
Tu peux ajouter tes propres fichiers, mais seuls ceux nommés par la commande ci-dessus sont compilés
Le style du code — signalé, sans coûter de points
5 missions — 4 masquéesl'exemple de l'enonce, trois essais avant le double-clic
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire un programme qui rejoue l'installation d'un outil sur une machine qui n'a jamais servi à développer. Il note ce qui manque à chaque essai, l'ajoute, recommence, et dit ce que la séance n'a jamais vérifié.

Pourquoi ça sert
Ce qui manque ne se voit pas depuis la machine du développeur, où tout est installé. On le découvre sur une machine vierge, un manque à la fois. Et ce qu'aucun essai n'a touché reste inconnu.

Ce que votre programme reçoit
Des lignes jusqu'à la fin de l'entrée. Chacune a l'une de ces trois formes :

BESOIN nom moment : le fichier nom est demandé au moment donné. moment vaut LANCEMENT, ou le nom d'une action comme OUVRIR ;
LIVRE nom : le fichier nom est dans le dossier livré ;
SEANCE a1 a2 ... : les actions que la personne essaie après le lancement, dans l'ordre, zéro ou plus.
Il y a exactement une ligne SEANCE. L'ordre des lignes BESOIN est celui où le programme demande ses fichiers. Les noms sont des mots sans espace.

Exemple d'entrée :

BESOIN NKCore.dll LANCEMENT
BESOIN NKGui.dll LANCEMENT
BESOIN Antonio.ttf LANCEMENT
BESOIN theme.ini OUVRIR
BESOIN export.dll EXPORTER
LIVRE NKCore.dll
LIVRE theme.ini
SEANCE OUVRIR ENREGISTRER
Ce que votre programme doit afficher
Une ligne par essai : ESSAI i moment MANQUE nom, ou ESSAI i OK pour le dernier.

Puis trois lignes : ESSAIS e, AJOUTES a, et RISQUES suivi des noms, ou du mot AUCUN.

Pour l'exemple ci-dessus :

ESSAI 1 LANCEMENT MANQUE NKGui.dll
ESSAI 2 LANCEMENT MANQUE Antonio.ttf
ESSAI 3 OK
ESSAIS 3
AJOUTES 2
RISQUES export.dll
La règle à appliquer
Un essai. On parcourt les moments dans l'ordre : LANCEMENT, puis chaque action de la séance. Pour chaque moment, on parcourt les besoins de ce moment dans l'ordre des lignes BESOIN. Le premier fichier qui n'est pas dans le dossier arrête l'essai.

Après un essai qui s'arrête. On écrit le moment et le fichier, on ajoute ce fichier au dossier, et l'on recommence depuis le lancement. Un essai qui va jusqu'au bout est OK, et c'est le dernier.

Les totaux. ESSAIS compte tous les essais, le dernier compris. AJOUTES compte les fichiers ajoutés.

Les risques. Un besoin est un risque si son moment n'est ni LANCEMENT ni une action de la séance, et que son fichier n'a pas été livré. Aucun essai ne l'a vérifié. On les liste une fois chacun, dans l'ordre des lignes BESOIN. Sans risque, on écrit AUCUN.

Un exemple déroulé
Reprenons l'exemple.

Essai 1 : NKCore.dll est livré, NKGui.dll non. On l'ajoute.
Essai 2 : Antonio.ttf manque à son tour. On l'ajoute.
Essai 3 : le lancement passe, OUVRIR trouve theme.ini, et ENREGISTRER ne demande rien. L'essai est OK.
Trois essais, deux ajouts.
export.dll sert à EXPORTER, que personne n'a essayé. Il n'est pas livré : c'est un risque que la séance n'a pas vu.
Ce qui est attendu de vous
votre programme recommence depuis le lancement après chaque ajout
votre programme ne note qu'un seul manque par essai
votre programme calcule les risques sur les besoins jamais atteints
votre programme affiche au moins un essai et les trois lignes de fin, même sans aucun besoin
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo9-la_machine_vierge/ et mettez-y exactement ces fichiers, avec ces noms :

main.cpp
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Les pièges
Un fichier demandé à deux moments se vérifie aux deux : une fois ajouté, il est là pour la suite.
Une action répétée dans la séance se rejoue à chaque fois.
Un fichier livré n'est pas un risque, même si aucune action ne l'a demandé.
Sans aucun manque, il y a quand même un essai : ESSAI 1 OK.
Le format de sortie, et il est strict
Le rappel du format, le même à chaque exercice
Une valeur par ligne. Aucune espace en fin de ligne. Un saut de ligne après la dernière valeur, et un seul. Aucun autre texte : pas de message, pas d'invite, pas de titre.

La plateforme compare votre sortie à la sortie attendue, caractère par caractère. Une espace en trop fait échouer un programme juste.

Déposer
Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo9-la_machine_vierge

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici

Les notes de la séance
Exercice
Où déposer
ani-2053/chapitre-16/exo10-les_notes_de_la_seance/main.cpp

Ce qui sera vérifié
Ton dépôt et son dossierani-2053 / chapitre-16/exo10-les_notes_de_la_seance
Les fichiers, au nom exactmain.cpp
La compilation, sans avertissementclang++ -std=c++17 -Wall main.cpp -o programme
Tu peux ajouter tes propres fichiers, mais seuls ceux nommés par la commande ci-dessus sont compilés
Le style du code — signalé, sans coûter de points
5 missions — 4 masquéesl'exemple de l'enonce, une seance de huit notes
Les missions masquées ne sont pas montrées : leur nombre l'est, pour que tu n'écrives pas un programme taillé sur les seuls exemples visibles.

Énoncé
Ce que vous allez faire
Écrire un programme qui dépouille les notes d'une séance d'observation silencieuse. Il garde ce qui compte, compte chaque genre de note, puis range les corrections : celles de cinq minutes d'abord.

Pourquoi ça sert
Pendant l'heure de silence, on note au lieu de répondre. Après, on classe : les corrections qui coûtent cinq minutes se font le jour même, les autres par valeur. Et l'intention abandonnée en silence est la plus grave.

Ce que votre programme reçoit
Des lignes jusqu'à la fin de l'entrée, qui peut être vide, dans l'ordre du temps. Chacune a six champs :

mm:ss GENRE secondes valeur cout nom

mm:ss : l'heure de la note depuis le début de la séance ;
GENRE : HESITATION, QUESTION, CONTOURNEMENT, NON_ESSAYE, ABANDON ou ANNULATION (la personne cherche comment annuler) ;
secondes : la durée de l'arrêt, utile pour HESITATION seulement ;
valeur : de 1 à 3, ce que vaut la correction ;
cout : les minutes que coûte la correction, zéro ou plus ;
nom : la correction, un mot sans espace.
Plusieurs notes peuvent porter le même nom : c'est la même correction, et elles donnent toutes le même cout.

Exemple d'entrée :

02:10 HESITATION 5 2 3 phrase_ecran_vide
03:05 ANNULATION 0 3 30 annuler_visible
04:40 HESITATION 2 1 1 bouton_flou
07:15 QUESTION 0 2 5 raccourcis_visibles
12:30 CONTOURNEMENT 0 3 45 copier_coller
18:00 ABANDON 0 3 120 grouper_les_noeuds
25:00 NON_ESSAYE 0 1 20 menu_de_zoom
31:20 HESITATION 4 3 3 phrase_ecran_vide
Ce que votre programme doit afficher
Onze lignes : NOTES n, HESITATIONS h, QUESTIONS q, CONTOURNEMENTS c, NON_ESSAYES x, ABANDONS a, ANNULATIONS u, PREMIERE_ANNULATION suivi d'une heure ou de AUCUNE, puis LE_PLUS_GRAVE, JOUR_MEME et ENSUITE, chacun suivi de noms ou du mot AUCUN.

Pour l'exemple ci-dessus :

NOTES 7
HESITATIONS 2
QUESTIONS 1
CONTOURNEMENTS 1
NON_ESSAYES 1
ABANDONS 1
ANNULATIONS 1
PREMIERE_ANNULATION 03:05
LE_PLUS_GRAVE grouper_les_noeuds
JOUR_MEME phrase_ecran_vide raccourcis_visibles
ENSUITE annuler_visible copier_coller grouper_les_noeuds menu_de_zoom
La règle à appliquer
Ce qu'on garde. Une HESITATION de moins de 3 secondes n'est pas une note : on l'oublie entièrement, compteurs et corrections compris. Toute autre ligne est une note.

Les compteurs. NOTES compte les notes gardées, et chaque compteur les notes de son genre. PREMIERE_ANNULATION donne l'heure de la première ANNULATION, ou AUCUNE.

Le plus grave. LE_PLUS_GRAVE liste le nom de chaque ABANDON, dans l'ordre du temps.

Les corrections. Chaque nom de note gardée est une correction. Sa valeur est la plus grande valeur de ses notes, son coût celui de ses notes. Elle prend la place de sa première note gardée.

JOUR_MEME : les corrections de coût 5 ou moins, dans l'ordre de leur place.
ENSUITE : les autres, de la plus grande valeur à la plus petite. À valeur égale, du coût le plus petit au plus grand ; à coût égal, dans l'ordre de leur place.
Chaque correction n'apparaît qu'une fois.

Un exemple déroulé
Reprenons l'exemple.

L'arrêt de 2 secondes à 04:40 est oublié : bouton_flou n'est pas une correction. Il reste sept notes, dont deux hésitations.
La première annulation est cherchée à 03:05.
phrase_ecran_vide a deux notes : valeur 3, coût 3. Avec raccourcis_visibles, de coût 5, elle se fait le jour même.
Ensuite, par valeur : les trois de valeur 3, rangées par coût, 30, 45 puis 120, et enfin menu_de_zoom, de valeur 1.
L'abandon de grouper_les_noeuds est le plus grave.
Ce qui est attendu de vous
votre programme oublie les hésitations de moins de trois secondes
votre programme fusionne les notes d'une même correction
votre programme range ENSUITE par valeur, puis coût, puis place
votre programme affiche les onze lignes, même sans aucune note
Ce que vous rendez
Dans votre dépôt GitHub, créez le dossier chapitre-16/exo10-les_notes_de_la_seance/ et mettez-y exactement ces fichiers, avec ces noms :

main.cpp
Le chemin et les noms ne se négocient pas. La plateforme cherche vos fichiers là, et nulle part ailleurs.

N'écrivez ni votre nom ni votre matricule dans ces fichiers.

Les pièges
Une hésitation d'exactement 3 secondes est gardée.
Un coût de 5 minutes se fait le jour même.
La valeur d'une correction notée plusieurs fois est la plus grande de ses notes, pas la première.
Une correction dont la seule note est oubliée n'existe pas.
Le format de sortie, et il est strict
Le rappel du format, le même à chaque exercice
Une valeur par ligne. Aucune espace en fin de ligne. Un saut de ligne après la dernière valeur, et un seul. Aucun autre texte : pas de message, pas d'invite, pas de titre.

La plateforme compare votre sortie à la sortie attendue, caractère par caractère. Une espace en trop fait échouer un programme juste.

Déposer
Olivieraustinmani-PNG
Verrouillé

Où déposer ton travail

Olivieraustinmani-PNG/ani-2053 / chapitre-16/exo10-les_notes_de_la_seance

Ce dépôt doit être public, et c'est à toi de le créer, ainsi que le dossier. La plateforme lit ton code à cet endroit exact.

Évaluer
Le code lu est celui qui se trouve dans ton dépôt à cet instant. L'empreinte du commit évalué est conservée avec la note.

Un problème avec GitHub ? Écrire mon code ici
RIHEN Academy — modèle « cohorte et projets »
Rendre, être corrigé, savoir où l'on en est.