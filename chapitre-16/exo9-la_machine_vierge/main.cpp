// =============================================================================
// main.cpp — exercice 9, chapitre 16 : la machine vierge
//
// Rejoue l'installation d'un outil sur une machine vierge : note ce qui manque
// à chaque essai, l'ajoute, recommence, et dit ce que la séance n'a jamais vu.
//
// Entrée : lignes BESOIN nom moment / LIVRE nom / SEANCE a1 a2 ...
// Sortie : une ligne par essai, puis ESSAIS, AJOUTES, RISQUES.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

struct Besoin {
	std::string nom;
	std::string moment;
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::vector<Besoin> besoins;
	std::unordered_set<std::string> livres;
	std::vector<std::string> seance;
	bool aSeance = false;

	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		if (!ligne.empty() && ligne.back() == '\r') {
			ligne.pop_back();
		}
		std::istringstream flux(ligne);
		std::string mot;
		if (!(flux >> mot)) {
			continue;
		}
		if (mot == "BESOIN") {
			std::string nom, moment;
			flux >> nom >> moment;
			besoins.push_back(Besoin{nom, moment});
		} else if (mot == "LIVRE") {
			std::string nom;
			flux >> nom;
			livres.insert(nom);
		} else if (mot == "SEANCE") {
			aSeance = true;
			std::string action;
			while (flux >> action) {
				seance.push_back(action);
			}
		}
	}
	(void)aSeance;

	// Les moments : LANCEMENT puis chaque action de la séance, dans l'ordre.
	std::vector<std::string> moments;
	moments.push_back("LANCEMENT");
	for (const std::string &a : seance) {
		moments.push_back(a);
	}

	std::unordered_set<std::string> presents = livres;
	long long essais = 0;
	long long ajoutes = 0;

	while (true) {
		++essais;
		bool arrete = false;
		for (const std::string &moment : moments) {
			for (const Besoin &b : besoins) {
				if (b.moment != moment) {
					continue;
				}
				if (presents.count(b.nom) == 0) {
					std::printf("ESSAI %lld %s MANQUE %s\n", essais, moment.c_str(), b.nom.c_str());
					presents.insert(b.nom); // on l'ajoute au dossier
					++ajoutes;
					arrete = true;
					break;
				}
			}
			if (arrete) {
				break;
			}
		}
		if (!arrete) {
			std::printf("ESSAI %lld OK\n", essais);
			break;
		}
	}

	// Risques : moment ni LANCEMENT ni une action de la séance, et non livré.
	std::unordered_set<std::string> actions;
	for (const std::string &a : seance) {
		actions.insert(a);
	}
	std::vector<std::string> risques;
	std::unordered_set<std::string> vus;
	for (const Besoin &b : besoins) {
		const bool momentVu = (b.moment == "LANCEMENT") || (actions.count(b.moment) != 0);
		if (!momentVu && livres.count(b.nom) == 0) {
			if (vus.insert(b.nom).second) {
				risques.push_back(b.nom);
			}
		}
	}

	std::printf("ESSAIS %lld\n", essais);
	std::printf("AJOUTES %lld\n", ajoutes);
	std::printf("RISQUES");
	for (const std::string &r : risques) {
		std::printf(" %s", r.c_str());
	}
	if (risques.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	return 0;
}
