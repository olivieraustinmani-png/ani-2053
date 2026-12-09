// =============================================================================
// main.cpp — exercice 10, chapitre 14 : le quatrième outil
//
// Relit le journal minuté d'une séance sur un programme inconnu et dit si les
// quatre pas ont été tenus : dans l'ordre, en deux heures, sans ouvrir un
// source trop tôt.
//
// Entrée : lignes « minute ACTION » jusqu'à une ligne FIN.
// Sortie : durées par action, puis SOURCE_AVANT_CARTE, LIVRABLES, TEMPS, VERDICT.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Ligne {
	long long minute = 0;
	std::string action;
};

long long Duree(const std::vector<Ligne> &journal, std::size_t i) {
	return journal[i + 1].minute - journal[i].minute;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::vector<Ligne> journal;
	long long minute = 0;
	std::string action;
	while (std::cin >> minute >> action) {
		journal.push_back(Ligne{minute, action});
		if (action == "FIN") {
			break;
		}
	}

	long long mesure = 0;
	long long carte = 0;
	long long liste = 0;
	long long proposition = 0;
	long long source = 0;
	long long sourceAvantCarte = 0;

	// Premier indice de la première CARTE ; journal.size() si absente.
	std::size_t premiereCarte = journal.size();
	for (std::size_t i = 0; i < journal.size(); ++i) {
		if (journal[i].action == "CARTE") {
			premiereCarte = i;
			break;
		}
	}

	for (std::size_t i = 0; i + 1 < journal.size(); ++i) {
		const long long duree = Duree(journal, i);
		if (journal[i].action == "MESURE") {
			mesure += duree;
		} else if (journal[i].action == "CARTE") {
			carte += duree;
		} else if (journal[i].action == "LISTE") {
			liste += duree;
		} else if (journal[i].action == "PROPOSITION") {
			proposition += duree;
		} else if (journal[i].action == "SOURCE") {
			source += duree;
			// Avant la première CARTE ; sans aucune CARTE, toutes comptent.
			if (premiereCarte == journal.size() || i < premiereCarte) {
				sourceAvantCarte += duree;
			}
		}
	}

	// Premières apparitions et livrables.
	std::vector<std::string> etapes = {"MESURE", "CARTE", "LISTE", "PROPOSITION"};
	long long livrables = 0;
	bool ordreTenue = true;
	long long dernierePosition = -1;
	for (const std::string &etape : etapes) {
		long long position = -1;
		for (std::size_t i = 0; i < journal.size(); ++i) {
			if (journal[i].action == etape) {
				position = static_cast<long long>(i);
				break;
			}
		}
		if (position >= 0) {
			++livrables;
			if (position < dernierePosition) {
				ordreTenue = false;
			}
			dernierePosition = position;
		} else {
			ordreTenue = false; // au moins un pas manque déjà -> livrables < 4
		}
	}

	long long temps = 0;
	if (journal.size() >= 2) {
		temps = journal.back().minute - journal.front().minute;
	}

	const char *verdict = "METHODE_TENUE";
	if (livrables < 4) {
		verdict = "INCOMPLET";
	} else if (!ordreTenue) {
		verdict = "DESORDRE";
	} else if (sourceAvantCarte > 0) {
		verdict = "SOURCE_TROP_TOT";
	} else if (temps > 120) {
		verdict = "HORS_TEMPS";
	}

	std::printf("MESURE %lld\n", mesure);
	std::printf("CARTE %lld\n", carte);
	std::printf("LISTE %lld\n", liste);
	std::printf("PROPOSITION %lld\n", proposition);
	std::printf("SOURCE %lld\n", source);
	std::printf("SOURCE_AVANT_CARTE %lld\n", sourceAvantCarte);
	std::printf("LIVRABLES %lld\n", livrables);
	std::printf("TEMPS %lld\n", temps);
	std::printf("VERDICT %s\n", verdict);
	return 0;
}
