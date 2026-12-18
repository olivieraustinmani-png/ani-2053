// =============================================================================
// main.cpp — exercice 1, chapitre 15 : le contrat des sept
//
// Lit le contrat de plusieurs chargeurs de fichiers 3D. Pour chaque propriété
// demandée, dit si elle passe (PORTE), si sa perte est définitive
// (FORMAT_NON) ou révisable (CHARGEUR_NON), ou si le contrat se tait (MUET).
//
// Entrée : n ; n lignes « FORMAT PROPRIETE ETAT » ; m ; m lignes
//          « FORMAT PROPRIETE ».
// Sortie : une ligne par demande, puis PORTEES, DEFINITIVES, REVISABLES,
//          MUETTES, A_DOCUMENTER.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	// Clé « FORMAT PROPRIETE » -> état du contrat.
	std::unordered_map<std::string, std::string> contrat;
	for (long long i = 0; i < n; ++i) {
		std::string format, propriete, etat;
		std::cin >> format >> propriete >> etat;
		contrat[format + " " + propriete] = etat;
	}

	long long m = 0;
	if (!(std::cin >> m) || m < 0) {
		m = 0;
	}

	long long portees = 0;
	long long definitives = 0;
	long long revisables = 0;
	long long muettes = 0;
	std::vector<std::string> aDocumenter;
	std::unordered_set<std::string> formatsVus;

	for (long long i = 0; i < m; ++i) {
		std::string format, propriete;
		std::cin >> format >> propriete;
		const auto it = contrat.find(format + " " + propriete);
		const char *verdict = nullptr;
		if (it == contrat.end()) {
			verdict = "MUET";
			++muettes;
			if (formatsVus.insert(format).second) {
				aDocumenter.push_back(format); // une seule fois, ordre de première demande muette
			}
		} else if (it->second == "LU") {
			verdict = "PORTE";
			++portees;
		} else if (it->second == "FORMAT_NON") {
			verdict = "PERDU_DEFINITIF";
			++definitives;
		} else { // CHARGEUR_NON
			verdict = "PERDU_REVISABLE";
			++revisables;
		}
		std::printf("%s %s %s\n", format.c_str(), propriete.c_str(), verdict);
	}

	std::printf("PORTEES %lld\n", portees);
	std::printf("DEFINITIVES %lld\n", definitives);
	std::printf("REVISABLES %lld\n", revisables);
	std::printf("MUETTES %lld\n", muettes);
	std::printf("A_DOCUMENTER");
	for (const std::string &f : aDocumenter) {
		std::printf(" %s", f.c_str());
	}
	if (aDocumenter.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	return 0;
}
