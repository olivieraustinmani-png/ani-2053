// =============================================================================
// main.cpp — exercice 7, chapitre 15 : la mesure avant le choix
//
// Calcule le coût d'une pile d'instantanés pour plusieurs tailles de planche,
// dit si elle tient dans un budget de mémoire, et où changer de méthode.
//
// Entrée : taille profondeur budget ; puis des tailles de planche (0+), jusqu'à
//          la fin.
// Sortie : une ligne par planche, puis PLANCHES, PAR_ELEMENT, SEUIL.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>

namespace {

// Coût en dixièmes de millième de MiB ? Non : on calcule le centième de MiB
// par arrondi entier, une moitié exacte vers le haut.
// MIO = coût / 1048576, arrondi au centième : (coût * 100 * 2 + 1048576) / (2 * 1048576)
// Simplifié en (coût * 200 + 1048576) / (2 * 1048576) — attention au 64 bits.
long long CentiemesDeMio(long long cout) {
	const long long unite = 1048576LL;
	// Arrondi de (cout / unite) au centième le plus proche, demi vers le haut :
	// centiemes = floor(100 * cout / unite + 1/2) = (200 * cout + unite) / (2 * unite)
	return (200LL * cout + unite) / (2LL * unite);
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long taille = 0;
	long long profondeur = 0;
	long long budget = 0;
	if (!(std::cin >> taille >> profondeur >> budget)) {
		return 0;
	}
	if (taille <= 0) {
		taille = 1;
	}
	if (profondeur <= 0) {
		profondeur = 1;
	}
	if (budget < 0) {
		budget = 0;
	}

	long long planches = 0;
	long long n = 0;
	while (std::cin >> n) {
		if (n < 0) {
			n = 0;
		}
		++planches;
		// Coût sur 64 bits : taille * n * profondeur.
		const long long cout = taille * n * profondeur;
		const long long centiemes = CentiemesDeMio(cout);
		const char *verdict = (cout <= budget) ? "INSTANTANE" : "INVERSE";
		std::printf("%lld COUT %lld MIO %lld.%02lld VERDICT %s\n", n, cout, centiemes / 100, centiemes % 100,
		            verdict);
	}

	const long long parElement = taille * profondeur;
	long long seuil = 0;
	if (parElement > 0) {
		seuil = budget / parElement;
	}

	std::printf("PLANCHES %lld\n", planches);
	std::printf("PAR_ELEMENT %lld\n", parElement);
	std::printf("SEUIL %lld\n", seuil);
	return 0;
}
