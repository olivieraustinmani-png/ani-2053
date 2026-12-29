Deux clones ont modifié la même ligne. Le deuxième push est refusé.
To C:\Users\Austin\Desktop\ani-2053\a faire\git-lab\run2\distant.git
 ! [rejected]        main -> main (fetch first)
error: failed to push some refs to 'C:\Users\Austin\Desktop\ani-2053\a faire\git-lab\run2\distant.git'
hint: Updates were rejected because the remote contains work that you do not
hint: have locally. This is usually caused by another repository pushing to
hint: the same ref. If you want to integrate the remote changes, use
hint: 'git pull' before pushing again.
hint: See the 'Note about fast-forwards' in 'git push --help' for details.
git pull --no-rebase --no-edit origin main
From C:\Users\Austin\Desktop\ani-2053\a faire\git-lab\run2\distant
 * branch            main       -> FETCH_HEAD
   0de6fa2..65b4cd8  main       -> origin/main
Auto-merging document.txt
CONFLICT (content): Merge conflict in document.txt
Automatic merge failed; fix conflicts and then commit the result.
Fichier avec marqueurs : 
<<<<<<< HEAD
Version B
=======
Version A
>>>>>>> 65b4cd8895b2c4ddfe19886fea330e116a107fb5
Ligne 2 : base
Ligne 3 : base
Ligne 4 : base
Ligne 5 : base
Ligne 6 : base
Ligne 7 : base
Ligne 8 : base
Ligne 9 : base
Ligne 10 : base
Ligne 11 : base
Ligne 12 : base
Ligne 13 : base
Ligne 14 : base
Ligne 15 : base
Ligne 16 : base
Ligne 17 : base
Ligne 18 : base
Ligne 19 : base
Ligne 20 : base
Ligne 21 : base
Ligne 22 : base
Ligne 23 : base
Ligne 24 : base
Ligne 25 : base
Ligne 26 : base
Ligne 27 : base
Ligne 28 : base
Ligne 29 : base
Ligne 30 : base
Ligne 31 : base
Ligne 32 : base
Ligne 33 : base
Ligne 34 : base
Ligne 35 : base

Résolution : réunir les deux versions, puis git add, git commit et git push.
[main 82ce85e] Resout le conflit
