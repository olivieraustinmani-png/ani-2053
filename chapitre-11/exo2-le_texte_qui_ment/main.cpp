// =============================================================================
// main.cpp — exercice 2, chapitre 11 : le texte qui ment
//
// Confronte les annonces écrites dans l'interface d'un outil à l'historique de
// son code : lesquelles sont devenues fausses, et depuis quel commit.
//
// Entrée : H, puis H lignes "hash AJOUTE|RETIRE k f1..fk" du plus ancien au
//          plus récent ; puis A, puis A lignes "hash A_VENIR|DISPONIBLE f".
// Sortie : ANNONCE k VRAI | ANNONCE k MENT h, puis MENSONGES m.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {
	struct Commit {
		std::string hash;
		std::string action; // AJOUTE ou RETIRE
		std::vector<std::string> fonctions;
	};

	struct Annonce {
		std::string hash;
		std::string etat; // A_VENIR ou DISPONIBLE
		std::string fonction;
	};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long h = 0;
	if (!(std::cin >> h)) {
		return 0;
	}
	std::vector<Commit> commits;
	commits.reserve(static_cast<std::size_t>(h));
	for (long long i = 0; i < h; ++i) {
		Commit c;
		long long k = 0;
		std::cin >> c.hash >> c.action >> k;
		for (long long j = 0; j < k; ++j) {
			std::string f;
			std::cin >> f;
			c.fonctions.push_back(f);
		}
		commits.push_back(c);
	}

	// etats[i] = ensemble des fonctions présentes APRÈS le commit i.
	// etatsAvant[i] = ensemble présent AVANT le commit i.
	std::vector<std::unordered_set<std::string>> etats;
	std::vector<std::unordered_set<std::string>> etatsAvant;
	std::unordered_set<std::string> courant;
	etats.reserve(static_cast<std::size_t>(h));
	for (const Commit &c : commits) {
		etatsAvant.push_back(courant);
		for (const std::string &f : c.fonctions) {
			if (c.action == "AJOUTE") {
				courant.insert(f); // ajouter une fonction déjà là ne change rien
			} else if (c.action == "RETIRE") {
				courant.erase(f);  // retirer une fonction absente ne change rien
			}
		}
		etats.push_back(courant);
	}

	long long a = 0;
	if (!(std::cin >> a)) {
		a = 0;
	}
	std::vector<Annonce> annonces;
	annonces.reserve(static_cast<std::size_t>(a));
	for (long long i = 0; i < a; ++i) {
		Annonce an;
		std::cin >> an.hash >> an.etat >> an.fonction;
		annonces.push_back(an);
	}

	// Pour retrouver l'index d'un commit par son hash.
	auto indexDe = [&commits](const std::string &hash) -> long long {
		for (std::size_t i = 0; i < commits.size(); ++i) {
			if (commits[i].hash == hash) {
				return static_cast<long long>(i);
			}
		}
		return -1;
	};

	auto estVraie = [](const Annonce &an, const std::unordered_set<std::string> &etat) -> bool {
		const bool presente = etat.count(an.fonction) != 0;
		return (an.etat == "A_VENIR") ? !presente : presente;
	};

	long long mensonges = 0;
	for (long long k = 0; k < a; ++k) {
		const Annonce &an = annonces[static_cast<std::size_t>(k)];
		const long long ecrit = indexDe(an.hash);
		const long long dernier = static_cast<long long>(commits.size()) - 1;

		if (estVraie(an, etats[static_cast<std::size_t>(dernier)])) {
			std::printf("ANNONCE %lld VRAI\n", k + 1);
			continue;
		}

		// On remonte depuis le dernier commit tant que l'annonce est fausse,
		// sans jamais dépasser le commit où elle a été écrite.
		long long fauxDepuis = dernier;
		while (fauxDepuis - 1 >= ecrit && !estVraie(an, etats[static_cast<std::size_t>(fauxDepuis - 1)])) {
			--fauxDepuis;
		}
		std::printf("ANNONCE %lld MENT %s\n", k + 1, commits[static_cast<std::size_t>(fauxDepuis)].hash.c_str());
		++mensonges;
	}

	std::printf("MENSONGES %lld\n", mensonges);
	return 0;
}
