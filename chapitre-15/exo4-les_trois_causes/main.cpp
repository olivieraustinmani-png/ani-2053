// =============================================================================
// main.cpp — exercice 4, chapitre 15 : les trois causes
//
// Pour chaque perte signalée par un artiste, pose les trois questions dans
// l'ordre, s'arrête à la première qui n'est pas OUI, et dit la cause et
// l'action.
//
// Entrée : n ; n lignes « propriete R1 R2 R3 » (OUI, NON ou ?).
// Sortie : une ligne par perte, puis FORMAT, EXPORTATEUR, CHARGEUR,
//          INEXPLIQUE, A_VERIFIER, QUESTIONS, CHARGEUR_HORS_DE_CAUSE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	long long format = 0;
	long long exportateur = 0;
	long long chargeur = 0;
	long long inexplicable = 0;
	long long aVerifier = 0;
	long long questions = 0;
	long long chargeurHorsDeCause = 0;

	for (long long i = 0; i < n; ++i) {
		std::string propriete, r1, r2, r3;
		std::cin >> propriete >> r1 >> r2 >> r3;

		const char *cause = nullptr;
		const char *action = nullptr;
		long long q = 0;

		// On lit R1, puis R2, puis R3, et l'on s'arrête à la première
		// réponse qui n'est pas OUI.
		if (r1 != "OUI") {
			q = 1;
			if (r1 == "NON") {
				cause = "FORMAT";
				action = "CHANGER_DE_FORMAT";
			} else {
				cause = "A_VERIFIER";
				action = "LIRE_LA_NORME";
			}
		} else if (r2 != "OUI") {
			q = 2;
			if (r2 == "NON") {
				cause = "EXPORTATEUR";
				action = "PARLER_A_L_ARTISTE";
			} else {
				cause = "A_VERIFIER";
				action = "OUVRIR_LES_OCTETS";
			}
		} else if (r3 != "OUI") {
			q = 3;
			if (r3 == "NON") {
				cause = "CHARGEUR";
				action = "CORRIGER_LE_CHARGEUR";
			} else {
				cause = "A_VERIFIER";
				action = "LIRE_LE_CHARGEUR";
			}
		} else {
			q = 3;
			cause = "INEXPLIQUE";
			action = "CHERCHER_AILLEURS";
		}

		questions += q;
		if (cause == std::string("FORMAT") || cause == std::string("EXPORTATEUR")) {
			++chargeurHorsDeCause;
		}
		if (cause == std::string("FORMAT")) ++format;
		else if (cause == std::string("EXPORTATEUR")) ++exportateur;
		else if (cause == std::string("CHARGEUR")) ++chargeur;
		else if (cause == std::string("INEXPLIQUE")) ++inexplicable;
		else ++aVerifier;

		std::printf("%s %s %s %lld\n", propriete.c_str(), cause, action, q);
	}

	std::printf("FORMAT %lld\n", format);
	std::printf("EXPORTATEUR %lld\n", exportateur);
	std::printf("CHARGEUR %lld\n", chargeur);
	std::printf("INEXPLIQUE %lld\n", inexplicable);
	std::printf("A_VERIFIER %lld\n", aVerifier);
	std::printf("QUESTIONS %lld\n", questions);
	std::printf("CHARGEUR_HORS_DE_CAUSE %lld\n", chargeurHorsDeCause);
	return 0;
}
