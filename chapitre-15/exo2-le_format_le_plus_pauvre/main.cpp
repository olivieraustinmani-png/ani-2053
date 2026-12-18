// =============================================================================
// main.cpp — exercice 2, chapitre 15 : le format le plus pauvre
//
// Reconnaît un STL binaire à sa seule taille, prédit la taille d'un export,
// et dit ce qu'un modèle garde et perd dans ce format.
//
// Entrée : lignes FICHIER nom taille n / EXPORT nom t / SOURCE p1 p2 ...
// Sortie : une ou deux lignes par entrée, puis BINAIRES, TEXTES, SOMMETS.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long binaires = 0;
	long long textes = 0;
	long long sommets = 0;

	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		if (!ligne.empty() && ligne.back() == '\r') {
			ligne.pop_back();
		}
		std::istringstream flux(ligne);
		std::string mot;
		if (!(flux >> mot)) {
			continue; // ligne vide
		}

		if (mot == "FICHIER") {
			std::string nom;
			long long taille = 0;
			long long n = 0;
			flux >> nom >> taille >> n;
			// Calcul sur 64 bits : 50 * n peut dépasser 2^32.
			const long long attendu = 84LL + 50LL * n;
			if (taille >= 84 && taille == attendu) {
				const long long s = 3LL * n; // un STL binaire ne partage aucun sommet
				sommets += s;
				++binaires;
				std::printf("%s BINAIRE %lld TRIANGLES %lld SOMMETS %lld\n", nom.c_str(), n, n, s);
			} else {
				++textes;
				std::printf("%s TEXTE\n", nom.c_str());
			}
		} else if (mot == "EXPORT") {
			std::string nom;
			long long t = 0;
			flux >> nom >> t;
			std::printf("%s TAILLE %lld\n", nom.c_str(), 84LL + 50LL * t);
		} else if (mot == "SOURCE") {
			std::vector<std::string> garde;
			std::vector<std::string> perdu;
			std::string p;
			while (flux >> p) {
				if (p == "POSITION" || p == "NORMALE") {
					garde.push_back(p);
				} else {
					perdu.push_back(p);
				}
			}
			std::printf("GARDE");
			for (const std::string &g : garde) {
				std::printf(" %s", g.c_str());
			}
			if (garde.empty()) {
				std::printf(" AUCUNE");
			}
			std::printf("\n");
			std::printf("PERDU");
			for (const std::string &g : perdu) {
				std::printf(" %s", g.c_str());
			}
			if (perdu.empty()) {
				std::printf(" AUCUNE");
			}
			std::printf("\n");
		}
	}

	std::printf("BINAIRES %lld\n", binaires);
	std::printf("TEXTES %lld\n", textes);
	std::printf("SOMMETS %lld\n", sommets);
	return 0;
}
