// =============================================================================
// main.cpp — exercice 5, chapitre 13 : le témoin devient un test
//
// Transforme le témoin des miroirs en test automatique : calcule l'image
// attendue, choisit le pixel qui distingue, et compare l'image obtenue.
//
// Entrée : TEXTURE W H (+H lignes de W texels) ; k ; k blocs
//          « nom FLIP » suivis de H lignes de W texels dessinés.
// Sortie : une ligne par test, puis AVEUGLES et ECHECS.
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
	long long w = 0;
	long long h = 0;
	std::cin >> mot >> w >> h; // TEXTURE
	if (w <= 0 || h <= 0) {
		return 0;
	}

	std::vector<long long> texture(static_cast<std::size_t>(w * h), 0);
	for (long long y = 0; y < h; ++y) {
		for (long long x = 0; x < w; ++x) {
			std::cin >> texture[static_cast<std::size_t>(y * w + x)];
		}
	}

	long long k = 0;
	if (!(std::cin >> k) || k < 0) {
		k = 0;
	}

	long long aveugles = 0;
	long long echecs = 0;

	for (long long t = 0; t < k; ++t) {
		std::string nom;
		std::string flip;
		std::cin >> nom >> flip;

		std::vector<long long> obtenue(static_cast<std::size_t>(w * h), 0);
		for (long long y = 0; y < h; ++y) {
			for (long long x = 0; x < w; ++x) {
				std::cin >> obtenue[static_cast<std::size_t>(y * w + x)];
			}
		}

		const bool selonX = (flip == "X" || flip == "XY");
		const bool selonY = (flip == "Y" || flip == "XY");

		// L'image attendue : le pixel (x, y) montre le texel (x', y').
		std::vector<long long> attendue(static_cast<std::size_t>(w * h), 0);
		for (long long y = 0; y < h; ++y) {
			for (long long x = 0; x < w; ++x) {
				const long long sx = selonX ? (w - 1 - x) : x;
				const long long sy = selonY ? (h - 1 - y) : y;
				attendue[static_cast<std::size_t>(y * w + x)] =
					texture[static_cast<std::size_t>(sy * w + sx)];
			}
		}

		// Le pixel qui distingue : premier, dans l'ordre de lecture, dont la
		// valeur attendue diffère du texel non retourné (x, y).
		long long distingue = -1;
		for (long long y = 0; y < h && distingue < 0; ++y) {
			for (long long x = 0; x < w; ++x) {
				const std::size_t i = static_cast<std::size_t>(y * w + x);
				if (attendue[i] != texture[i]) {
					distingue = static_cast<long long>(i);
					break;
				}
			}
		}

		if (distingue < 0) {
			std::printf("%s AVEUGLE\n", nom.c_str());
			++aveugles;
			continue;
		}

		long long differents = 0;
		for (std::size_t i = 0; i < obtenue.size(); ++i) {
			if (obtenue[i] != attendue[i]) {
				++differents;
			}
		}

		const long long px = distingue % w;
		const long long py = distingue / w;
		const long long valeurAttendue = attendue[static_cast<std::size_t>(distingue)];
		if (differents == 0) {
			std::printf("%s PIXEL %lld %lld ATTENDU %lld OK\n", nom.c_str(), px, py, valeurAttendue);
		} else {
			++echecs;
			std::printf("%s PIXEL %lld %lld ATTENDU %lld ECHEC %lld\n", nom.c_str(), px, py, valeurAttendue,
			            differents);
		}
	}

	std::printf("AVEUGLES %lld\n", aveugles);
	std::printf("ECHECS %lld\n", echecs);
	return 0;
}
