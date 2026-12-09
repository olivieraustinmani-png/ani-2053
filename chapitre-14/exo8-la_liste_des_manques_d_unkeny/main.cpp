// =============================================================================
// main.cpp — exercice 8, chapitre 14 : la liste des manques d'Unkeny
//
// Bâtit la liste des manques d'un moteur vue par qui veut faire un jeu : ne
// garde que les réponses NON, les classe par valeur et par coût, et écarte
// dettes, réécritures, envies et choix assumés.
//
// Entrée : n, puis n lignes QUESTION (nom RÉPONSE VALEUR COÛT) ou GENRE (nom).
// Sortie : manques regroupés par verdict, puis OFFERTS, MANQUES, DETTES,
//          ECARTES, LISTE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <array>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

enum class Verdict { MAINTENANT, DECOUPER, EN_PASSANT, JAMAIS, NB };

const char *NomVerdict(Verdict v) {
	switch (v) {
	case Verdict::MAINTENANT: return "MAINTENANT";
	case Verdict::DECOUPER: return "DECOUPER";
	case Verdict::EN_PASSANT: return "EN_PASSANT";
	case Verdict::JAMAIS: return "JAMAIS";
	default: return "?";
	}
}

Verdict Classer(const std::string &valeur, const std::string &cout) {
	const bool forte = (valeur == "FORTE");
	const bool faible = (cout == "FAIBLE");
	if (forte && faible) return Verdict::MAINTENANT;
	if (forte && !faible) return Verdict::DECOUPER;
	if (!forte && faible) return Verdict::EN_PASSANT;
	return Verdict::JAMAIS;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	std::array<std::vector<std::string>, static_cast<std::size_t>(Verdict::NB)> manques;
	long long offerts = 0;
	long long manquesTotal = 0;
	long long dettes = 0;
	long long ecartes = 0;
	bool aUnJamais = false;

	for (long long i = 0; i < n; ++i) {
		std::string type;
		std::cin >> type;
		if (type == "QUESTION") {
			std::string nom;
			std::string reponse;
			std::string valeur;
			std::string cout;
			std::cin >> nom >> reponse >> valeur >> cout;
			if (reponse == "OUI") {
				++offerts; // valeur et coût ignorés
			} else {
				const Verdict v = Classer(valeur, cout);
				manques[static_cast<std::size_t>(v)].push_back(nom);
				++manquesTotal;
				if (v == Verdict::JAMAIS) {
					aUnJamais = true;
				}
			}
		} else if (type == "DETTE") {
			std::string nom;
			std::cin >> nom;
			++dettes;
		} else { // REECRITURE, ENVIE, CHOIX
			std::string nom;
			std::cin >> nom;
			++ecartes;
		}
	}

	for (std::size_t v = 0; v < manques.size(); ++v) {
		for (const std::string &nom : manques[v]) {
			std::printf("%s %s\n", nom.c_str(), NomVerdict(static_cast<Verdict>(v)));
		}
	}

	const char *liste = "DECIDEE";
	if (manquesTotal == 0) {
		liste = "VIDE";
	} else if (manquesTotal >= 3 && !aUnJamais) {
		liste = "SANS_REFUS";
	}

	std::printf("OFFERTS %lld\n", offerts);
	std::printf("MANQUES %lld\n", manquesTotal);
	std::printf("DETTES %lld\n", dettes);
	std::printf("ECARTES %lld\n", ecartes);
	std::printf("LISTE %s\n", liste);
	return 0;
}
