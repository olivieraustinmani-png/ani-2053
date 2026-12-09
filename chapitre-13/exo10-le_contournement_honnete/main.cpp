// =============================================================================
// main.cpp — exercice 10, chapitre 13 : le contournement honnête
//
// Décide, pour chaque défaut du moteur, s'il faut descendre le corriger,
// chercher encore, ou contourner, puis juge chaque contournement.
//
// Entrée : n ; n lignes « nom DROIT dr TEMOIN te GENRE g CORRECTION c
//          LIVRAISON l FICHIERS f COMMENTAIRE co REVERSIBLE rv RETRAIT rt ».
// Sortie : nom DECISION [qualité] [ANNONCER], puis DESCENDRE, CONTOURNER,
//          CHERCHER, HONNETES.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>

namespace {

// Lit « MOT clé » et rend le mot qui suit.
std::string LireApresMot(std::istream &in, const char *motAttendu) {
	std::string mot;
	std::string valeur;
	in >> mot >> valeur;
	(void)motAttendu;
	return valeur;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	long long descendre = 0;
	long long contourner = 0;
	long long chercher = 0;
	long long honnetes = 0;

	for (long long i = 0; i < n; ++i) {
		std::string nom;
		std::cin >> nom;

		const std::string droit = LireApresMot(std::cin, "DROIT");
		const std::string temoin = LireApresMot(std::cin, "TEMOIN");
		const std::string genre = LireApresMot(std::cin, "GENRE");
		const std::string sCorrection = LireApresMot(std::cin, "CORRECTION");
		const std::string sLivraison = LireApresMot(std::cin, "LIVRAISON");
		const std::string sFichiers = LireApresMot(std::cin, "FICHIERS");
		const std::string commentaire = LireApresMot(std::cin, "COMMENTAIRE");
		const std::string reversible = LireApresMot(std::cin, "REVERSIBLE");
		const std::string retrait = LireApresMot(std::cin, "RETRAIT");

		const bool aDroit = (droit == "OUI");
		const bool aTemoin = (temoin == "OUI");

		long long c = 0;
		long long l = 0;
		long long f = 1;
		try {
			c = std::stoll(sCorrection);
			l = std::stoll(sLivraison);
			f = std::stoll(sFichiers);
		} catch (...) {
			c = 0;
			l = 0;
			f = 1;
		}

		std::string decision;
		if (!aDroit) {
			decision = "CONTOURNER";
			++contourner;
		} else if (!aTemoin) {
			decision = "CHERCHER";
			++chercher;
		} else if (c > l) {
			decision = "CONTOURNER_ET_TICKET";
			++contourner;
		} else {
			decision = "DESCENDRE";
			++descendre;
		}

		std::string ligne = nom + " " + decision;
		const bool contourne = (decision == "CONTOURNER" || decision == "CONTOURNER_ET_TICKET");

		// La qualité, seulement quand on contourne. Le commentaire d'abord.
		if (contourne) {
			if (commentaire != "OUI") {
				ligne += " SILENCIEUX";
			} else if (f > 1 || reversible != "OUI") {
				ligne += " DEUXIEME_COUCHE";
			} else if (retrait != "OUI") {
				ligne += " SANS_RETRAIT";
			} else {
				ligne += " HONNETE";
				++honnetes;
			}
		}

		// ANNONCER : genre CONCEPTION, sauf pour CHERCHER.
		if (genre == "CONCEPTION" && decision != "CHERCHER") {
			ligne += " ANNONCER";
		}

		std::printf("%s\n", ligne.c_str());
	}

	std::printf("DESCENDRE %lld\n", descendre);
	std::printf("CONTOURNER %lld\n", contourner);
	std::printf("CHERCHER %lld\n", chercher);
	std::printf("HONNETES %lld\n", honnetes);
	return 0;
}
