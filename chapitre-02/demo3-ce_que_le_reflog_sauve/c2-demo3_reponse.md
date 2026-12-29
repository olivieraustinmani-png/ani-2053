Après git reset --hard bbfb120667f78e74273aa7e5c273a28f777a687b, le commit 19f0d30d99af3f62e5ab3dac43a6316b417f6fa6 disparaît du journal courant. git reflog : 
bbfb120 HEAD@{0}: reset: moving to bbfb120667f78e74273aa7e5c273a28f777a687b
19f0d30 HEAD@{1}: commit: Travail a retrouver
bbfb120 HEAD@{2}: reset: moving to HEAD
Récupération : git branch recupere 19f0d30d99af3f62e5ab3dac43a6316b417f6fa6.
Selon git-gc(1), gc.reflogExpire vaut 90 jours et gc.reflogExpireUnreachable 30 jours par défaut. La configuration peut les modifier.
Une modification non validée n'est pas dans le reflog. Dans l'essai, reset --hard l'a remplacée.
