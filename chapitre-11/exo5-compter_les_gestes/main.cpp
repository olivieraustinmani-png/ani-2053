// =============================================================================
// main.cpp — exercice 5, chapitre 11 : compter les gestes
//
// Lit le journal d'une séance de travail et rend des nombres : gestes de
// chaque tâche, gestes en trop par rapport au minimum logique, durée, attente,
// et ce que cette attente coûte sur une journée (attente * parjour).
//
// Entrée : des lignes "t DEBUT nom min parjour", "t FIN nom", "t CLIC",
//          "t TOUCHE x", "t MOLETTE", "t GLISSE", "t ATTENTE d".
// Sortie : une ligne par tâche terminée, [nom INACHEVEE], puis TOTAL_JOUR.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>

namespace {
	// Secondes entières, vers "m:ss" : les minutes peuvent dépasser 59,
	// les secondes s'écrivent sur deux chiffres.
	void EcrireMinSec(long long secondes) {
		if (secondes < 0) {
			secondes = 0;
		}
		const long long minutes = secondes / 60;
		const long long reste = secondes % 60;
		std::printf("%lld:%02lld", minutes, reste);
	}

	struct Tache {
		bool enCours = false;
		std::string nom;
		long long minGestes = 0;
		long long parJour = 0;
		long long gestes = 0;
		long long attendu = 0;
		long long debut = 0;
	};
} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	Tache tache;
	long long totalSecondesJour = 0;

	long long instant = 0;
	std::string motCle;
	bool luQuelqueChose = false;

	while (std::cin >> instant >> motCle) {
		luQuelqueChose = true;
		if (motCle == "DEBUT") {
			tache.enCours = true;
			std::cin >> tache.nom >> tache.minGestes >> tache.parJour;
			tache.gestes = 0;
			tache.attendu = 0;
			tache.debut = instant;
		} else if (motCle == "FIN") {
			std::string nom;
			std::cin >> nom;
			if (tache.enCours && nom == tache.nom) {
				const long long duree = instant - tache.debut;
				const long long enTrop = (tache.gestes > tache.minGestes) ? (tache.gestes - tache.minGestes) : 0;
				// Attente sur une journée : millisecondes, puis secondes entières.
				const long long secondesJour = (tache.attendu * tache.parJour) / 1000;
				totalSecondesJour += secondesJour;

				std::printf("%s GESTES %lld EN_TROP %lld DUREE %lld ATTENTE %lld JOUR ", tache.nom.c_str(),
							tache.gestes, enTrop, duree, tache.attendu);
				EcrireMinSec(secondesJour);
				std::printf("\n");

				tache.enCours = false;
			}
		} else if (motCle == "CLIC" || motCle == "MOLETTE") {
			if (tache.enCours) {
				++tache.gestes;
			}
		} else if (motCle == "TOUCHE") {
			std::string x;
			std::cin >> x;
			if (tache.enCours) {
				++tache.gestes;
			}
		} else if (motCle == "GLISSE") {
			if (tache.enCours) {
				++tache.gestes;
			}
		} else if (motCle == "ATTENTE") {
			long long d = 0;
			std::cin >> d;
			if (tache.enCours) {
				tache.attendu += d; // une attente n'est PAS un geste
			}
		}
	}

	if (tache.enCours) {
		std::printf("%s INACHEVEE\n", tache.nom.c_str());
	}

	std::printf("TOTAL_JOUR ");
	EcrireMinSec(totalSecondesJour);
	std::printf("\n");
	(void)luQuelqueChose;
	return 0;
}
