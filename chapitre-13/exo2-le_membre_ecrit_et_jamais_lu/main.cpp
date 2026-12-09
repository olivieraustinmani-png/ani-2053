// =============================================================================
// main.cpp — exercice 2, chapitre 13 : le membre écrit et jamais lu
//
// Lit les occurrences des membres d'un module, trouvées par une recherche
// textuelle, et dit lesquels sont écrits mais jamais lus. Les lignes
// commentées ne comptent jamais.
//
// Entrée : des lignes « fichier:ligne GENRE ... », dans n'importe quel ordre.
// Sortie : m VIVANT | m JAMAIS_ECRIT | m MORT lieu, puis MORTS et IGNORES.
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

struct Membre {
	bool ecrit = false;
	bool lu = false;
	std::string premiereEcriture;
	std::vector<std::string> getters; // getters de ce membre
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::vector<std::string> ordreDecl; // membres déclarés, dans l'ordre
	std::unordered_map<std::string, Membre> membres;
	std::unordered_multimap<std::string, std::string> getterVersMembre; // g -> m
	std::unordered_set<std::string> gettersAppeles;
	long long ignores = 0;

	std::string lieu;
	std::string genre;
	while (std::cin >> lieu >> genre) {
		if (genre == "COMMENTE") {
			// La ligne commentée est ignorée en entier : on ne lit pas la suite.
			++ignores;
			std::getline(std::cin, lieu);
			continue;
		}
		if (genre == "DECL") {
			std::string m;
			std::cin >> m;
			if (membres.find(m) == membres.end()) {
				membres.emplace(m, Membre{});
				ordreDecl.push_back(m);
			}
		} else if (genre == "ECRIT") {
			std::string m;
			std::cin >> m;
			Membre &e = membres[m];
			if (!e.ecrit) {
				e.ecrit = true;
				e.premiereEcriture = lieu; // la première écriture DANS L'ENTRÉE
			}
		} else if (genre == "LU") {
			std::string m;
			std::cin >> m;
			membres[m].lu = true;
		} else if (genre == "GETTER") {
			std::string g;
			std::string m;
			std::cin >> g >> m;
			if (membres.find(m) == membres.end()) {
				membres.emplace(m, Membre{});
			}
			membres[m].getters.push_back(g);
			getterVersMembre.emplace(g, m);
		} else if (genre == "APPEL") {
			std::string g;
			std::cin >> g;
			gettersAppeles.insert(g);
		}
	}

	long long morts = 0;
	for (const std::string &m : ordreDecl) {
		const Membre &e = membres[m];
		if (!e.ecrit) {
			std::printf("%s JAMAIS_ECRIT\n", m.c_str());
			continue;
		}
		bool vivant = e.lu;
		if (!vivant) {
			for (const std::string &g : e.getters) {
				if (gettersAppeles.count(g) != 0) {
					vivant = true;
					break;
				}
			}
		}
		if (vivant) {
			std::printf("%s VIVANT\n", m.c_str());
		} else {
			++morts;
			std::printf("%s MORT %s\n", m.c_str(), e.premiereEcriture.c_str());
		}
	}

	std::printf("MORTS %lld\n", morts);
	std::printf("IGNORES %lld\n", ignores);
	return 0;
}
