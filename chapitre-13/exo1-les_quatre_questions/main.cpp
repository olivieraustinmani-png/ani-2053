// =============================================================================
// main.cpp — exercice 1, chapitre 13 : les quatre questions
//
// Situe l'étage de chaque défaut en posant quatre questions dans l'ordre, et
// s'arrête à la première qui tranche. Les minutes ne comptent que les
// questions réellement posées.
//
// Entrée : COUTS c1 c2 c3 c4 ; n ; n lignes
//          nom ARRIVE a LU l AILLEURS e TEMOIN t
// Sortie : nom ETAGE q m par défaut, puis CHEZ_VOUS, EN_DESSOUS, MINUTES,
//          PLUS_D_UNE_HEURE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::string mot;
	long long couts[4] = {0, 0, 0, 0};
	std::cin >> mot; // COUTS
	for (int i = 0; i < 4; ++i) {
		if (!(std::cin >> couts[i]) || couts[i] < 0) {
			couts[i] = 0;
		}
	}

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	long long chezVous = 0;
	long long enDessous = 0;
	long long minutes = 0;
	std::vector<std::string> plusDuneHeure;

	for (long long i = 0; i < n; ++i) {
		std::string nom;
		std::string a, l, e, t;
		// Les quatre réponses sont toujours lues, même celles qu'on n'utilise pas.
		std::cin >> nom;
		std::cin >> mot >> a; // ARRIVE
		std::cin >> mot >> l; // LU
		std::cin >> mot >> e; // AILLEURS
		std::cin >> mot >> t; // TEMOIN

		long long q = 0;
		long long m = 0;
		const char *etage = nullptr;

		// 1. La valeur arrive-t-elle en bas ?
		q = 1;
		m = couts[0];
		if (a != "OUI") {
			etage = "CHEZ_VOUS";
		} else {
			// 2. Quelqu'un lit-il cette valeur ?
			q = 2;
			m += couts[1];
			if (l != "OUI") {
				etage = "EN_DESSOUS";
			} else {
				// 3. Est-ce que ça marche ailleurs ?
				q = 3;
				m += couts[2];
				if (e == "ECHOUE") {
					etage = "EN_DESSOUS";
				} else {
					// 4. Puis-je le réduire ? Le témoin tranche.
					q = 4;
					m += couts[3];
					etage = (t == "REPRODUIT") ? "EN_DESSOUS" : "CHEZ_VOUS";
				}
			}
		}

		if (etage[0] == 'C') {
			++chezVous;
		} else {
			++enDessous;
		}
		minutes += m;
		if (m > 60) {
			plusDuneHeure.push_back(nom);
		}
		std::printf("%s %s %lld %lld\n", nom.c_str(), etage, q, m);
	}

	std::printf("CHEZ_VOUS %lld\n", chezVous);
	std::printf("EN_DESSOUS %lld\n", enDessous);
	std::printf("MINUTES %lld\n", minutes);
	std::printf("PLUS_D_UNE_HEURE");
	for (const std::string &nom : plusDuneHeure) {
		std::printf(" %s", nom.c_str());
	}
	if (plusDuneHeure.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	return 0;
}
