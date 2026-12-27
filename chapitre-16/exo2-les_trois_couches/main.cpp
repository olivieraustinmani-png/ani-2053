// =============================================================================
// main.cpp — exercice 2, chapitre 16 : les trois couches
//
// Vérifie la séparation en trois couches d'un système de graphes : signale
// toute couche qui emploie une couche au-dessus d'elle (MONTEE) et tout test
// de type métier hors de la couche 3 (GARDE_FOU).
//
// Entrée : lignes COMPOSANT / UTILISE / TESTE, jusqu'à la fin.
// Sortie : une ligne par UTILISE ou TESTE, puis COUCHE1, COUCHE2, COUCHE3,
//          MONTEES, GARDE_FOU, INCONNUS, A_REVOIR.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct Ligne {
	std::string type; // UTILISE ou TESTE
	std::string a;
	std::string b; // pour UTILISE ; pour TESTE le mot testé
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::unordered_map<std::string, int> couche; // nom -> 1, 2 ou 3
	std::vector<Ligne> lignes;

	std::string mot;
	while (std::cin >> mot) {
		if (mot == "COMPOSANT") {
			std::string nom;
			int c = 0;
			std::cin >> nom >> c;
			if (c >= 1 && c <= 3) {
				couche[nom] = c;
			}
		} else if (mot == "UTILISE") {
			std::string a, b;
			std::cin >> a >> b;
			lignes.push_back(Ligne{"UTILISE", a, b});
		} else if (mot == "TESTE") {
			std::string a, b;
			std::cin >> a >> b;
			lignes.push_back(Ligne{"TESTE", a, b});
		}
	}

	long long nb[4] = {0, 0, 0, 0};
	for (const auto &p : couche) {
		if (p.second >= 1 && p.second <= 3) {
			++nb[p.second];
		}
	}

	long long montees = 0;
	long long gardeFou = 0;
	long long inconnus = 0;
	std::vector<std::string> aRevoir;
	std::unordered_set<std::string> vus;

	for (const Ligne &l : lignes) {
		const char *verdict = nullptr;
		if (l.type == "UTILISE") {
			const auto ia = couche.find(l.a);
			const auto ib = couche.find(l.b);
			if (ia == couche.end() || ib == couche.end()) {
				verdict = "INCONNU";
				++inconnus;
			} else if (ia->second < ib->second) {
				verdict = "MONTEE";
				++montees;
				if (vus.insert(l.a).second) {
					aRevoir.push_back(l.a);
				}
			} else {
				verdict = "OK";
			}
		} else { // TESTE
			const auto ia = couche.find(l.a);
			if (ia == couche.end()) {
				verdict = "INCONNU";
				++inconnus;
			} else if (ia->second == 1 || ia->second == 2) {
				verdict = "GARDE_FOU";
				++gardeFou;
				if (vus.insert(l.a).second) {
					aRevoir.push_back(l.a);
				}
			} else {
				verdict = "OK";
			}
		}
		std::printf("%s %s %s %s\n", l.type.c_str(), l.a.c_str(), l.b.c_str(), verdict);
	}

	std::printf("COUCHE1 %lld\n", nb[1]);
	std::printf("COUCHE2 %lld\n", nb[2]);
	std::printf("COUCHE3 %lld\n", nb[3]);
	std::printf("MONTEES %lld\n", montees);
	std::printf("GARDE_FOU %lld\n", gardeFou);
	std::printf("INCONNUS %lld\n", inconnus);
	std::printf("A_REVOIR");
	for (const std::string &nom : aRevoir) {
		std::printf(" %s", nom.c_str());
	}
	if (aRevoir.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	return 0;
}
