// =============================================================================
// main.cpp — exercice 6, chapitre 14 : le piège partagé
//
// Lit les commentaires d'avertissement de plusieurs applications, repère les
// pièges qui appartiennent à la bibliothèque, et choisit pour chacun la
// correction la moins coûteuse (le moins d'appelants cassés).
//
// Entrée : n (+n lignes « application lieu ETIQUETTE »), m (+m lignes
//          « ETIQUETTE endroit appelants »).
// Sortie : une ligne par étiquette (ordre de première apparition), puis
//          BIBLIOTHEQUE, LOCAUX, COMMENTAIRES_EVITES, CASSE_TOTAL.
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

struct Piege {
	std::vector<std::string> applications; // ordre + unicité
	std::unordered_set<std::string> vues;
	long long commentaires = 0;

	void AjouterApplication(const std::string &app) {
		if (vues.insert(app).second) {
			applications.push_back(app);
		}
	}
};

struct Correction {
	std::string endroit;
	long long appelants = 0;
	bool definie = false;
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	std::vector<std::string> ordre; // ordre de première apparition des étiquettes
	std::unordered_map<std::string, Piege> pieges;

	for (long long i = 0; i < n; ++i) {
		std::string application;
		std::string lieu;
		std::string etiquette;
		std::cin >> application >> lieu >> etiquette;
		auto it = pieges.find(etiquette);
		if (it == pieges.end()) {
			ordre.push_back(etiquette);
			it = pieges.emplace(etiquette, Piege{}).first;
		}
		it->second.AjouterApplication(application);
		++it->second.commentaires;
	}

	long long m = 0;
	if (!(std::cin >> m) || m < 0) {
		m = 0;
	}

	// La meilleure correction par étiquette : moins d'appelants, première en cas d'égalité.
	std::unordered_map<std::string, Correction> meilleures;
	for (long long i = 0; i < m; ++i) {
		std::string etiquette;
		std::string endroit;
		long long appelants = 0;
		std::cin >> etiquette >> endroit >> appelants;
		if (appelants < 0) {
			appelants = 0;
		}
		// Une correction pour une étiquette absente des commentaires est ignorée.
		if (pieges.find(etiquette) == pieges.end()) {
			continue;
		}
		auto it = meilleures.find(etiquette);
		if (it == meilleures.end()) {
			meilleures[etiquette] = Correction{endroit, appelants, true};
		} else if (appelants < it->second.appelants) {
			it->second = Correction{endroit, appelants, true};
		}
		// À égalité : on garde la première déjà enregistrée.
	}

	long long bibliotheque = 0;
	long long locaux = 0;
	long long commentairesEvites = 0;
	long long casseTotal = 0;

	for (const std::string &etiquette : ordre) {
		const Piege &piege = pieges[etiquette];
		const long long k = static_cast<long long>(piege.applications.size());
		if (k >= 2) {
			++bibliotheque;
			commentairesEvites += piege.commentaires;
			const auto it = meilleures.find(etiquette);
			if (it != meilleures.end() && it->second.definie) {
				casseTotal += it->second.appelants;
				std::printf("%s BIBLIOTHEQUE %lld CORRIGER %s CASSE %lld\n", etiquette.c_str(),
				            k, it->second.endroit.c_str(), it->second.appelants);
			} else {
				std::printf("%s BIBLIOTHEQUE %lld CORRIGER AUCUN\n", etiquette.c_str(), k);
			}
		} else {
			++locaux;
			std::printf("%s LOCAL %lld\n", etiquette.c_str(), k);
		}
	}

	std::printf("BIBLIOTHEQUE %lld\n", bibliotheque);
	std::printf("LOCAUX %lld\n", locaux);
	std::printf("COMMENTAIRES_EVITES %lld\n", commentairesEvites);
	std::printf("CASSE_TOTAL %lld\n", casseTotal);
	return 0;
}
