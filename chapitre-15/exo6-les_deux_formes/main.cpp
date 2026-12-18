// =============================================================================
// main.cpp — exercice 6, chapitre 15 : les deux formes
//
// Chiffre, pour chaque opération d'une planche d'images, le coût de son
// annulation en commande inverse et en instantané, et dit laquelle retenir.
//
// Entrée : n taille ; m ; m lignes d'opération (DEPLACER k, TOURNER k,
//          REORDONNER, SUPPRIMER k, RANGER k, AJOUTER k).
// Sortie : une ligne par opération, puis TOTAL_INVERSE, TOTAL_INSTANTANE,
//          INVERSES_A_ECRIRE, PLUS_CHERES, ELEMENTS.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	long long taille = 0;
	if (!(std::cin >> n >> taille) || n < 0) {
		n = 0;
	}
	if (taille < 0) {
		taille = 0;
	}

	long long m = 0;
	if (!(std::cin >> m) || m < 0) {
		m = 0;
	}

	long long elements = n;
	long long totalInverse = 0;
	long long totalInstantane = 0;
	long long plusCheres = 0;
	std::unordered_set<std::string> genres;

	for (long long i = 0; i < m; ++i) {
		std::string op;
		std::cin >> op;
		long long k = 0;
		if (op == "DEPLACER" || op == "TOURNER" || op == "SUPPRIMER" || op == "RANGER" || op == "AJOUTER") {
			std::cin >> k;
		}
		genres.insert(op);

		// L'instantané copie l'état d'AVANT l'opération.
		const long long instantane = elements * taille;

		long long inverse = 0;
		if (op == "DEPLACER") {
			inverse = 8 + 4 * k;
		} else if (op == "TOURNER") {
			inverse = 4 + 4 * k;
		} else if (op == "REORDONNER") {
			inverse = 8;
		} else if (op == "SUPPRIMER") {
			inverse = k * (taille + 4);
		} else if (op == "RANGER") {
			inverse = 12 * k;
		} else if (op == "AJOUTER") {
			inverse = 4 * k;
		}

		// INVERSE si strictement moins cher ; à égalité, l'instantané (sans code).
		const char *retenu = (inverse < instantane) ? "INVERSE" : "INSTANTANE";
		if (inverse >= instantane) {
			++plusCheres;
		}

		totalInverse += inverse;
		totalInstantane += instantane;

		std::printf("%s INVERSE %lld INSTANTANE %lld RETENU %s\n", op.c_str(), inverse, instantane, retenu);

		// Après SUPPRIMER ou AJOUTER, le nombre d'éléments change.
		if (op == "SUPPRIMER") {
			elements -= k;
			if (elements < 0) {
				elements = 0;
			}
		} else if (op == "AJOUTER") {
			elements += k;
		}
	}

	std::printf("TOTAL_INVERSE %lld\n", totalInverse);
	std::printf("TOTAL_INSTANTANE %lld\n", totalInstantane);
	std::printf("INVERSES_A_ECRIRE %zu\n", genres.size());
	std::printf("PLUS_CHERES %lld\n", plusCheres);
	std::printf("ELEMENTS %lld\n", elements);
	return 0;
}
