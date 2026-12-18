// =============================================================================
// main.cpp — exercice 9, chapitre 15 : le douzième test
//
// Rejoue exactement un historique d'annulation par instantanés : gestes
// fusionnés, pile bornée, annuler/refaire, vider.
//
// Entrée : « profondeur valeur » puis des ordres (AVANT g, POSER v, FIN,
//          ANNULER, REFAIRE, VIDER) jusqu'à la fin.
// Sortie : une ligne par ANNULER / REFAIRE, puis VALEUR, PASSES, FUTURS,
//          EMPILES, FUSIONNES, OUBLIES.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <deque>
#include <iostream>
#include <string>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long profondeur = 1;
	long long valeur = 0;
	if (!(std::cin >> profondeur >> valeur)) {
		return 0;
	}
	if (profondeur < 1) {
		profondeur = 1;
	}

	std::deque<long long> passe; // le plus récent à la fin
	std::deque<long long> futur; // le plus récent à la fin
	long long dernierGeste = 0;

	long long empiles = 0;
	long long fusionnes = 0;
	long long oublies = 0;

	std::string ordre;
	while (std::cin >> ordre) {
		if (ordre == "AVANT") {
			long long g = 0;
			std::cin >> g;
			// Fusion : g non nul, égal au dernier geste, passé non vide.
			if (g != 0 && g == dernierGeste && !passe.empty()) {
				++fusionnes;
			} else {
				dernierGeste = g;
				passe.push_back(valeur);
				++empiles;
				futur.clear();
				while (static_cast<long long>(passe.size()) > profondeur) {
					passe.pop_front(); // on oublie le plus vieux
					++oublies;
				}
			}
		} else if (ordre == "POSER") {
			long long v = 0;
			std::cin >> v;
			valeur = v;
		} else if (ordre == "FIN") {
			dernierGeste = 0;
		} else if (ordre == "ANNULER") {
			if (passe.empty()) {
				std::printf("ANNULER RIEN\n");
			} else {
				futur.push_back(valeur);       // la valeur courante va dans le futur
				valeur = passe.back();        // la plus récente valeur du passé sort
				passe.pop_back();
				dernierGeste = 0;
				std::printf("ANNULER %lld\n", valeur);
			}
		} else if (ordre == "REFAIRE") {
			if (futur.empty()) {
				std::printf("REFAIRE RIEN\n");
			} else {
				passe.push_back(valeur);
				valeur = futur.back();
				futur.pop_back();
				dernierGeste = 0;
				std::printf("REFAIRE %lld\n", valeur);
			}
		} else if (ordre == "VIDER") {
			passe.clear();
			futur.clear();
			dernierGeste = 0;
		}
	}

	std::printf("VALEUR %lld\n", valeur);
	std::printf("PASSES %zu\n", passe.size());
	std::printf("FUTURS %zu\n", futur.size());
	std::printf("EMPILES %lld\n", empiles);
	std::printf("FUSIONNES %lld\n", fusionnes);
	std::printf("OUBLIES %lld\n", oublies);
	return 0;
}
