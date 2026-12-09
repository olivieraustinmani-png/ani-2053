// =============================================================================
// main.cpp — exercice 4, chapitre 14 : les trois questions sur la scène
//
// Répond aux trois questions posées à un en-tête inconnu : que possède-t-il,
// qui l'appelle, que promet-il. Compte aussi les lignes de corps évitées.
//
// Entrée : lignes MEMBRE / METHODE / CORPS / APPEL, jusqu'à la fin.
// Sortie : POSSEDE, APPELE_PAR, APPELANTS, PROMET, CORPS_EVITES, VERDICT.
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

// Une liste sans doublon, gardant l'ordre de première apparition.
struct Ordre {
	std::vector<std::string> elements;
	std::unordered_set<std::string> vus;

	void Ajouter(const std::string &nom) {
		if (vus.insert(nom).second) {
			elements.push_back(nom);
		}
	}
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	Ordre membres;
	Ordre publiques;
	std::unordered_set<std::string> prometteuses; // citées publiques au moins une fois
	std::unordered_set<std::string> appelants;     // fichiers appelants différents
	long long corpsEvites = 0;

	std::string genre;
	while (std::cin >> genre) {
		if (genre == "MEMBRE") {
			std::string nom;
			std::cin >> nom;
			membres.Ajouter(nom);
		} else if (genre == "METHODE") {
			std::string nom;
			std::string acces;
			std::cin >> nom >> acces;
			if (acces == "PUBLIQUE") {
				prometteuses.insert(nom);
				publiques.Ajouter(nom);
			}
		} else if (genre == "CORPS") {
			std::string nom;
			long long lignes = 0;
			std::cin >> nom >> lignes;
			if (lignes < 0) {
				lignes = 0;
			}
			corpsEvites += lignes;
		} else if (genre == "APPEL") {
			std::string chemin;
			std::cin >> chemin;
			appelants.insert(chemin);
		}
	}

	// Qui l'appelle ?
	std::string verdictAppelants = "PERSONNE";
	std::unordered_set<std::string> applications;
	bool moteur = false;
	for (const std::string &chemin : appelants) {
		if (chemin.rfind("Engine/", 0) == 0 || chemin.rfind("Kernel/", 0) == 0) {
			moteur = true;
		} else if (chemin.rfind("Applications/", 0) == 0) {
			// Applications/<nom>/...
			const std::size_t debut = std::string("Applications/").size();
			const std::size_t barre = chemin.find('/', debut);
			applications.insert(chemin.substr(debut, barre - debut));
		}
	}
	if (!appelants.empty()) {
		if (moteur) {
			verdictAppelants = "MOTEUR";
		} else if (applications.size() == 1) {
			verdictAppelants = "UNE_APPLICATION " + *applications.begin();
		} else {
			verdictAppelants = "APPLICATIONS " + std::to_string(applications.size());
		}
	}

	std::printf("POSSEDE %zu", membres.elements.size());
	for (const std::string &nom : membres.elements) {
		std::printf(" %s", nom.c_str());
	}
	std::printf("\n");
	std::printf("APPELE_PAR %s\n", verdictAppelants.c_str());
	std::printf("APPELANTS %zu\n", appelants.size());
	std::printf("PROMET %zu", publiques.elements.size());
	for (const std::string &nom : publiques.elements) {
		std::printf(" %s", nom.c_str());
	}
	std::printf("\n");
	std::printf("CORPS_EVITES %lld\n", corpsEvites);
	std::printf("%s\n", membres.elements.size() <= 3 ? "VERDICT SIMPLE" : "VERDICT RICHE");
	return 0;
}
