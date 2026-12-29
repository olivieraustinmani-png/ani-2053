Mesure du dépôt Nkentseu au commit 987304dae.
Commande de sélection : git ls-files -- "*.cpp" "*.h" "*.hpp" "*.inl", puis exclusion de Build et linuxkit. Les fichiers absents du disque sont ignorés. Les lignes sont comptées avec File.ReadLines.
CPP hors tests et sandbox : 1035 fichiers, 579699 lignes.
En-têtes hors tests et sandbox : 1947 fichiers, 851539 lignes.
INL hors tests et sandbox : 9 fichiers, 6023 lignes.
Tests et sandbox : 287 fichiers, 105239 lignes.
Total : 3278 fichiers, 1542500 lignes. Le cours donnait 2641 fichiers et 1193385 lignes. La sélection inclut les en-têtes et les tests, et porte sur une révision différente. Les fichiers générés de Build et les copies linuxkit sont exclus.
