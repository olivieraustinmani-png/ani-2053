Graphe prévu avant lecture du journal : gauche et droite divergent du commit initial, puis fusion sur droite.
git log --graph --oneline --all
*   67417fd Merge branch 'gauche' into droite
|\  
| * 4336ff7 Modifie une ligne haute
* | 894e0b0 Modifie une ligne basse
|/  
* 0de6fa2 Initialise le document
Le journal confirme la fusion et montre aussi la branche main et la référence du distant.
