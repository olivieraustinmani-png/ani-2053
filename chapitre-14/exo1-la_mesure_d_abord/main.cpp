// =============================================================================
// main.cpp — exercice 1, chapitre 14 : la mesure d'abord
//
// Mesure un programme inconnu avant toute lecture : fichiers, lignes, rapport
// règles/glue, dossiers, et la manière de le lire qui s'en déduit.
//
// Entrée : n, puis n lignes « chemin lignes GENRE » (GENRE = REGLES | GLUE |
// PROJET). Les fichiers PROJET ne comptent nulle part.
// Sortie : FICHIERS, LIGNES, REGLES, GLUE, RAPPORT, DOSSIERS, LECTURE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

// Arrondi à l'entier le plus proche, une moitié exacte vers le haut.
// Calcul en entiers : (2*num + den) / (2*den) donne floor(num/den + 1/2).
long long ArrondirAuPlusProche(long long numerateur, long long denominateur) {
	return (2LL * numerateur + denominateur) / (2LL * denominateur);
}

// Le dossier d'un fichier : tout ce qui précède le dernier '/'. Sans '/', '.'
std::string Dossier(const std::string &chemin) {
	const std::size_t barre = chemin.rfind('/');
	if (barre == std::string::npos) {
		return ".";
	}
	return chemin.substr(0, barre);
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	long long fichiers = 0;
	long long regles = 0;
	long long glue = 0;
	std::unordered_set<std::string> dossiers;

	for (long long i = 0; i < n; ++i) {
		std::string chemin;
		long long lignes = 0;
		std::string genre;
		std::cin >> chemin >> lignes >> genre;
		if (lignes < 0) {
			lignes = 0;
		}

		// PROJET n'est pas du code : ni fichier, ni ligne, ni dossier.
		if (genre == "PROJET") {
			continue;
		}
		++fichiers;
		if (genre == "REGLES") {
			regles += lignes;
		} else if (genre == "GLUE") {
			glue += lignes;
		}
		dossiers.insert(Dossier(chemin));
	}

	const long long lignes = regles + glue;

	// Le rapport, petit côté à 1.
	std::string rapport;
	if (regles == 0 && glue == 0) {
		rapport = "AUCUN";
	} else if (regles == 0) {
		rapport = "SANS_REGLES";
	} else if (glue == 0) {
		rapport = "SANS_GLUE";
	} else if (glue >= regles) {
		rapport = "1:" + std::to_string(ArrondirAuPlusProche(glue, regles));
	} else {
		rapport = std::to_string(ArrondirAuPlusProche(regles, glue)) + ":1";
	}

	const long long nbDossiers = static_cast<long long>(dossiers.size());

	// La lecture : aucune, par dossiers, ou de bout en bout.
	const char *lecture = "BOUT_EN_BOUT";
	if (fichiers == 0) {
		lecture = "AUCUNE";
	} else if (nbDossiers >= 2) {
		lecture = "PAR_DOSSIERS";
	}

	std::printf("FICHIERS %lld\n", fichiers);
	std::printf("LIGNES %lld\n", lignes);
	std::printf("REGLES %lld\n", regles);
	std::printf("GLUE %lld\n", glue);
	std::printf("RAPPORT %s\n", rapport.c_str());
	std::printf("DOSSIERS %lld\n", nbDossiers);
	std::printf("LECTURE %s\n", lecture);
	return 0;
}
