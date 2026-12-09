// =============================================================================
// main.cpp — exercice 4, chapitre 13 : le témoin des miroirs
//
// Calcule les coordonnées de texture d'un sprite retourné, avec ou sans la
// correction du moteur, et dit si le témoin prouve le défaut.
//
// Entrée : MOTEUR SANS_CORRECTION | AVEC_CORRECTION ; n ; n lignes
//          nom x y w h fx fy
// Sortie : nom u0 v0 u1 v1 VERDICT, puis ECHECS, AVEUGLES, DEFAUT_PROUVE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::string mot;
	std::string etatMoteur;
	std::cin >> mot >> etatMoteur; // MOTEUR <etat>
	const bool corrige = (etatMoteur == "AVEC_CORRECTION");

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	long long echecs = 0;
	long long aveugles = 0;

	for (long long i = 0; i < n; ++i) {
		std::string nom;
		long long x = 0, y = 0, w = 1, h = 1, fx = 0, fy = 0;
		std::cin >> nom >> x >> y >> w >> h >> fx >> fy;
		if (w <= 0) {
			w = 1;
		}
		if (h <= 0) {
			h = 1;
		}

		// Ce que le témoin attend : échanger les coins DANS le rectangle du
		// sprite, jamais dans toute la texture.
		long long attenduU0 = x, attenduU1 = x + w;
		long long attenduV0 = y, attenduV1 = y + h;
		if (fx != 0) {
			attenduU0 = x + w;
			attenduU1 = x;
		}
		if (fy != 0) {
			attenduV0 = y + h;
			attenduV1 = y;
		}

		// Ce que le moteur donne : sans correction, il ignore fx et fy.
		long long donneU0 = x, donneU1 = x + w;
		long long donneV0 = y, donneV1 = y + h;
		if (corrige) {
			donneU0 = attenduU0;
			donneU1 = attenduU1;
			donneV0 = attenduV0;
			donneV1 = attenduV1;
		}

		const char *verdict = nullptr;
		if (fx == 0 && fy == 0) {
			verdict = "AVEUGLE";
			++aveugles;
		} else if (donneU0 == attenduU0 && donneU1 == attenduU1 && donneV0 == attenduV0 &&
		           donneV1 == attenduV1) {
			verdict = "OK";
		} else {
			verdict = "ECHEC";
			++echecs;
		}

		std::printf("%s %lld %lld %lld %lld %s\n", nom.c_str(), donneU0, donneV0, donneU1, donneV1, verdict);
	}

	std::printf("ECHECS %lld\n", echecs);
	std::printf("AVEUGLES %lld\n", aveugles);
	std::printf("DEFAUT_PROUVE %s\n", echecs > 0 ? "OUI" : "NON");
	return 0;
}
