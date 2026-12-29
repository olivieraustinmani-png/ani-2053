Sur le dépôt d'essai : 
Modification : git restore document.txt.
Index : git restore --staged document.txt.
Commit local : git reset --soft HEAD~1.
Commit poussé : git revert --no-edit HEAD.
Travail en cours : git stash push -m « Travail en cours ».
Commit perdu : git reset --hard, puis git reflog et git branch recupere 19f0d30d99af3f62e5ab3dac43a6316b417f6fa6.
bbfb120 HEAD@{0}: reset: moving to bbfb120667f78e74273aa7e5c273a28f777a687b
19f0d30 HEAD@{1}: commit: Travail a retrouver
bbfb120 HEAD@{2}: reset: moving to HEAD
