// =============================================================================
// main.cpp — exercice 8, chapitre 13 : le témoin, ligne par ligne
//
// Réduit un programme fautif à son témoin en enlevant une seule ligne à la
// fois, de la dernière à la première, et dit quelle ligne faisait la
// différence.
//
// Entrée : DEFAUT r l1..lr ; n ; n lignes « k AUTEUR d dep.. texte ».
// Sortie : k texte (lignes gardées), LIGNES, ESSAIS, REFUS, DECISIVES, VERDICT.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

struct Ligne {
	long long numero = 0;
	bool application = false; // true = APP, false = MOTEUR
	std::vector<long long> dependances;
	std::string texte;
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::string mot;
	long long r = 0;
	std::cin >> mot >> r; // DEFAUT r
	std::unordered_set<long long> lignesDefaut;
	for (long long i = 0; i < r; ++i) {
		long long l = 0;
		std::cin >> l;
		lignesDefaut.insert(l);
	}

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	std::vector<Ligne> lignes(static_cast<std::size_t>(n));
	for (long long i = 0; i < n; ++i) {
		Ligne &l = lignes[static_cast<std::size_t>(i)];
		std::string auteur;
		long long d = 0;
		std::cin >> l.numero >> auteur >> d;
		l.application = (auteur == "APP");
		l.dependances.reserve(static_cast<std::size_t>(d));
		for (long long j = 0; j < d; ++j) {
			long long dep = 0;
			std::cin >> dep;
			l.dependances.push_back(dep);
		}
		// Le texte est le reste de la ligne, espaces compris.
		std::getline(std::cin, l.texte);
		if (!l.texte.empty() && l.texte[0] == ' ') {
			l.texte.erase(0, 1); // un seul séparateur, pas les espaces du texte
		}
	}

	std::unordered_set<long long> gardees;
	for (const Ligne &l : lignes) {
		gardees.insert(l.numero);
	}

	long long essais = 0;
	long long refus = 0;
	std::vector<long long> decisives;

	for (auto it = lignes.rbegin(); it != lignes.rend(); ++it) {
		const Ligne &l = *it;
		++essais;
		gardees.erase(l.numero);

		// 1. Une ligne encore gardée dépend-elle d'une ligne enlevée ?
		bool compile = true;
		for (const Ligne &autre : lignes) {
			if (gardees.count(autre.numero) == 0) {
				continue;
			}
			for (long long dep : autre.dependances) {
				if (gardees.count(dep) == 0) {
					compile = false;
					break;
				}
			}
			if (!compile) {
				break;
			}
		}

		if (!compile) {
			gardees.insert(l.numero); // on remet k
			++refus;
			continue;
		}

		// 2. Le défaut a-t-il disparu ?
		bool defautPresent = true;
		for (long long d : lignesDefaut) {
			if (gardees.count(d) == 0) {
				defautPresent = false;
				break;
			}
		}
		if (!defautPresent) {
			gardees.insert(l.numero); // on remet k
			decisives.push_back(l.numero);
			continue;
		}
		// 3. Sinon : k reste enlevée.
	}

	for (const Ligne &l : lignes) {
		if (gardees.count(l.numero) != 0) {
			std::printf("%lld %s\n", l.numero, l.texte.c_str());
		}
	}

	std::printf("LIGNES %zu\n", gardees.size());
	std::printf("ESSAIS %lld\n", essais);
	std::printf("REFUS %lld\n", refus);
	std::printf("DECISIVES");
	for (const Ligne &l : lignes) {
		for (long long d : decisives) {
			if (d == l.numero) {
				std::printf(" %lld", d);
				break;
			}
		}
	}
	std::printf("\n");

	// Le verdict : la plus petite ligne décisive de l'application.
	long long plusPetiteApp = -1;
	for (const Ligne &l : lignes) {
		if (!l.application) {
			continue;
		}
		for (long long d : decisives) {
			if (d == l.numero && (plusPetiteApp < 0 || l.numero < plusPetiteApp)) {
				plusPetiteApp = l.numero;
			}
		}
	}
	if (plusPetiteApp >= 0) {
		std::printf("VERDICT REGARDEZ_LIGNE %lld\n", plusPetiteApp);
	} else {
		std::printf("VERDICT TEMOIN_A_ENVOYER\n");
	}
	return 0;
}
