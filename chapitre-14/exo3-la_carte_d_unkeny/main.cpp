// =============================================================================
// main.cpp — exercice 3, chapitre 14 : la carte d'Unkeny
//
// Dresse la carte d'un module à partir de la seule liste de ses fichiers :
// les dossiers (premier niveau), leur taille, et celui qui a débordé.
//
// Entrée : des chemins de fichiers, un par ligne, jusqu'à la fin (peut être vide).
// Sortie : une ligne « dossier k » par dossier trié ASCII, puis RACINE,
//          DOSSIERS, FICHIERS et DEBORDE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long racine = 0;
	long long fichiers = 0;
	std::vector<std::pair<std::string, long long>> dossiers; // nom, compte

	std::string chemin;
	while (std::cin >> chemin) {
		++fichiers;
		const std::size_t barre = chemin.find('/');
		if (barre == std::string::npos) {
			++racine; // à la racine, pas un dossier
			continue;
		}
		// Le dossier est le premier élément du chemin : Scene/Detail/x.h -> Scene.
		const std::string nom = chemin.substr(0, barre);
		bool trouve = false;
		for (auto &paire : dossiers) {
			if (paire.first == nom) {
				++paire.second;
				trouve = true;
				break;
			}
		}
		if (!trouve) {
			dossiers.emplace_back(nom, 1);
		}
	}

	// Ordre des codes ASCII : std::string compare octet par octet.
	std::sort(dossiers.begin(), dossiers.end(),
	          [](const std::pair<std::string, long long> &a,
	             const std::pair<std::string, long long> &b) {
		          return a.first < b.first;
	          });

	for (const auto &paire : dossiers) {
		std::printf("%s %lld\n", paire.first.c_str(), paire.second);
	}

	// Le débordement : plus gros dossier, trois conditions, et pas d'égalité en tête.
	std::string deborde = "AUCUN";
	if (dossiers.size() >= 2) {
		long long maxi = 0;
		std::size_t premierMax = 0;
		bool egaliteEnTete = false;
		for (std::size_t i = 0; i < dossiers.size(); ++i) {
			const long long c = dossiers[i].second;
			if (c > maxi) {
				maxi = c;
				premierMax = i;
				egaliteEnTete = false;
			} else if (c == maxi) {
				egaliteEnTete = true;
			}
		}
		if (!egaliteEnTete && maxi >= 6) {
			bool troisFois = true;
			for (std::size_t i = 0; i < dossiers.size(); ++i) {
				if (i != premierMax && dossiers[i].second * 3 > maxi) {
					troisFois = false;
					break;
				}
			}
			if (troisFois) {
				deborde = dossiers[premierMax].first;
			}
		}
	}

	std::printf("RACINE %lld\n", racine);
	std::printf("DOSSIERS %zu\n", dossiers.size());
	std::printf("FICHIERS %lld\n", fichiers);
	std::printf("DEBORDE %s\n", deborde.c_str());
	return 0;
}
