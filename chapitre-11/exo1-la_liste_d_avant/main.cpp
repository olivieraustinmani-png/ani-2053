// =============================================================================
// main.cpp — exercice 1, chapitre 11 : la liste d'avant
//
// Reprend la première liste des manques d'un outil (écrite avant de lire son
// code) et classe chacune de ses lignes : encore vraie, devenue fausse parce
// que l'outil a changé, ou oubliée — le manque existe toujours, mais on ne le
// voit plus. PART_OUBLIEE mesure cet aveuglement.
//
// Entrée : AVANT n (+n clés), CORRIGE c (+c clés), APRES a (+a clés).
// Sortie : une ligne k cle CATEGORIE par clé de AVANT, puis cinq compteurs.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

std::vector<std::string> LireListe(std::istream &in) {
	std::string mot;
	in >> mot; // le mot de la liste (AVANT, CORRIGE, APRES)
	long long taille = 0;
	in >> taille;
	std::vector<std::string> cles;
	if (taille < 0) {
		taille = 0;
	}
	cles.reserve(static_cast<std::size_t>(taille));
	for (long long i = 0; i < taille; ++i) {
		std::string cle;
		in >> cle;
		cles.push_back(cle);
	}
	return cles;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	const std::vector<std::string> avant = LireListe(std::cin);
	const std::vector<std::string> corrige = LireListe(std::cin);
	const std::vector<std::string> apres = LireListe(std::cin);

	const std::unordered_set<std::string> corrigees(corrige.begin(), corrige.end());
	const std::unordered_set<std::string> vues(apres.begin(), apres.end());

	long long vraies = 0;
	long long fausses = 0;
	long long oubliees = 0;

	for (std::size_t i = 0; i < avant.size(); ++i) {
		const std::string &cle = avant[i];
		const char *categorie = nullptr;
		// Priorité : corrigée d'abord, puis encore dans APRES, sinon oubliée.
		if (corrigees.count(cle) != 0) {
			categorie = "DEVENUE_FAUSSE";
			++fausses;
		} else if (vues.count(cle) != 0) {
			categorie = "ENCORE_VRAIE";
			++vraies;
		} else {
			categorie = "OUBLIEE";
			++oubliees;
		}
		std::printf("%zu %s %s\n", i + 1, cle.c_str(), categorie);
	}

	// Les nouvelles : clés de APRES absentes de AVANT.
	const std::unordered_set<std::string> dansAvant(avant.begin(), avant.end());
	long long nouvelles = 0;
	for (const std::string &cle : apres) {
		if (dansAvant.count(cle) == 0) {
			++nouvelles;
		}
	}

	// Arrondi à l'entier inférieur, et 0 si le dénominateur est nul.
	long long part = 0;
	if (vraies + oubliees > 0) {
		part = (100LL * oubliees) / (vraies + oubliees);
	}

	std::printf("VRAIES %lld\n", vraies);
	std::printf("FAUSSES %lld\n", fausses);
	std::printf("OUBLIEES %lld\n", oubliees);
	std::printf("NOUVELLES %lld\n", nouvelles);
	std::printf("PART_OUBLIEE %lld\n", part);
	return 0;
}
