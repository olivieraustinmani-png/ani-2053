// =============================================================================
// main.cpp — exercice 10, chapitre 16 : les notes de la séance
//
// Dépouille les notes d'une séance d'observation silencieuse : garde ce qui
// compte, compte chaque genre, puis range les corrections (cinq minutes d'abord).
//
// Entrée : lignes « mm:ss GENRE secondes valeur cout nom », jusqu'à la fin.
// Sortie : NOTES, HESITATIONS, QUESTIONS, CONTOURNEMENTS, NON_ESSAYES,
//          ABANDONS, ANNULATIONS, PREMIERE_ANNULATION, LE_PLUS_GRAVE,
//          JOUR_MEME, ENSUITE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct Note {
	std::string heure;
	std::string genre;
	long long secondes = 0;
	long long valeur = 0;
	long long cout = 0;
	std::string nom;
};

struct Correction {
	std::string nom;
	long long valeur = 0;
	long long cout = 0;
	std::size_t place = 0; // place de sa première note gardée
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long hesitations = 0;
	long long questions = 0;
	long long contournements = 0;
	long long nonEssayes = 0;
	long long abandons = 0;
	long long annulations = 0;
	std::string premiereAnnulation;
	std::vector<std::string> plusGrave;

	std::vector<Correction> corrections;
	std::unordered_map<std::string, std::size_t> placeNom;
	std::size_t place = 0;

	std::string heure, genre, nom;
	long long secondes = 0, valeur = 0, cout = 0;
	while (std::cin >> heure >> genre >> secondes >> valeur >> cout >> nom) {
		// Une HESITATION de moins de 3 secondes est oubliée entièrement.
		if (genre == "HESITATION" && secondes < 3) {
			continue;
		}

		if (genre == "HESITATION") ++hesitations;
		else if (genre == "QUESTION") ++questions;
		else if (genre == "CONTOURNEMENT") ++contournements;
		else if (genre == "NON_ESSAYE") ++nonEssayes;
		else if (genre == "ABANDON") {
			++abandons;
			plusGrave.push_back(nom);
		} else if (genre == "ANNULATION") {
			++annulations;
			if (premiereAnnulation.empty()) {
				premiereAnnulation = heure;
			}
		}

		const auto it = placeNom.find(nom);
		if (it == placeNom.end()) {
			placeNom[nom] = place;
			Correction c;
			c.nom = nom;
			c.valeur = valeur;
			c.cout = cout;
			c.place = place;
			corrections.push_back(c);
			++place;
		} else {
			Correction &c = corrections[it->second];
			if (valeur > c.valeur) {
				c.valeur = valeur;
			}
		}
	}

	const long long notes = hesitations + questions + contournements + nonEssayes + abandons + annulations;

	// JOUR_MEME : coût <= 5, dans l'ordre de leur place.
	std::vector<Correction> jourMeme;
	std::vector<Correction> ensuite;
	for (const Correction &c : corrections) {
		if (c.cout <= 5) {
			jourMeme.push_back(c);
		} else {
			ensuite.push_back(c);
		}
	}
	std::sort(jourMeme.begin(), jourMeme.end(), [](const Correction &a, const Correction &b) {
		return a.place < b.place;
	});
	// ENSUITE : valeur décroissante, puis coût croissant, puis place.
	std::sort(ensuite.begin(), ensuite.end(), [](const Correction &a, const Correction &b) {
		if (a.valeur != b.valeur) return a.valeur > b.valeur;
		if (a.cout != b.cout) return a.cout < b.cout;
		return a.place < b.place;
	});

	std::printf("NOTES %lld\n", notes);
	std::printf("HESITATIONS %lld\n", hesitations);
	std::printf("QUESTIONS %lld\n", questions);
	std::printf("CONTOURNEMENTS %lld\n", contournements);
	std::printf("NON_ESSAYES %lld\n", nonEssayes);
	std::printf("ABANDONS %lld\n", abandons);
	std::printf("ANNULATIONS %lld\n", annulations);
	std::printf("PREMIERE_ANNULATION %s\n", premiereAnnulation.empty() ? "AUCUNE" : premiereAnnulation.c_str());
	std::printf("LE_PLUS_GRAVE");
	for (const std::string &g : plusGrave) {
		std::printf(" %s", g.c_str());
	}
	if (plusGrave.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	std::printf("JOUR_MEME");
	for (const Correction &c : jourMeme) {
		std::printf(" %s", c.nom.c_str());
	}
	if (jourMeme.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	std::printf("ENSUITE");
	for (const Correction &c : ensuite) {
		std::printf(" %s", c.nom.c_str());
	}
	if (ensuite.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	return 0;
}
