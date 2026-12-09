// =============================================================================
// main.cpp — exercice 9, chapitre 14 : le premier consommateur
//
// Lit ce qu'un éditeur calcule lui-même et ce qu'il demande au moteur, puis
// déduit les manques du moteur, les doublons, et le manque le plus urgent.
//
// Entrée : lignes OFFRE nom / « lieu CALCULE nom » / « lieu APPELLE nom »,
//          dans n'importe quel ordre, jusqu'à la fin.
// Sortie : une ligne par nom calculé (MANQUE k / DOUBLON k), puis APPELS,
//          MANQUES, DOUBLONS, PREMIER_MANQUE.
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

struct Calcul {
	long long endroits = 0;
	std::size_t premiereApparition = 0;
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::unordered_set<std::string> offres;
	std::vector<std::string> ordre;         // noms calculés, ordre de première apparition
	std::unordered_map<std::string, Calcul> calculs;
	long long appels = 0;

	std::string premierMot;
	while (std::cin >> premierMot) {
		if (premierMot == "OFFRE") {
			std::string nom;
			std::cin >> nom;
			offres.insert(nom);
			continue;
		}
		// premierMot est ici un lieu.
		std::string action;
		std::string nom;
		std::cin >> action >> nom;
		if (action == "APPELLE") {
			++appels;
		} else if (action == "CALCULE") {
			auto it = calculs.find(nom);
			if (it == calculs.end()) {
				calculs.emplace(nom, Calcul{1, ordre.size()});
				ordre.push_back(nom);
			} else {
				++it->second.endroits;
			}
		}
	}

	long long manques = 0;
	long long doublons = 0;
	const std::string *premierManque = nullptr;
	long long meilleurEndroits = -1;

	for (const std::string &nom : ordre) {
		const Calcul &c = calculs[nom];
		const bool estDoublon = (offres.count(nom) != 0);
		if (estDoublon) {
			++doublons;
			std::printf("%s DOUBLON %lld\n", nom.c_str(), c.endroits);
		} else {
			++manques;
			std::printf("%s MANQUE %lld\n", nom.c_str(), c.endroits);
			// Plus grand nombre d'endroits ; à égalité, la première apparition.
			if (c.endroits > meilleurEndroits) {
				meilleurEndroits = c.endroits;
				premierManque = &nom;
			}
		}
	}

	std::printf("APPELS %lld\n", appels);
	std::printf("MANQUES %lld\n", manques);
	std::printf("DOUBLONS %lld\n", doublons);
	std::printf("PREMIER_MANQUE %s\n", premierManque != nullptr ? premierManque->c_str() : "AUCUN");
	return 0;
}
