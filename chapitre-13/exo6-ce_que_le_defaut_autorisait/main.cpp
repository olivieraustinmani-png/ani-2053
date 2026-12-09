// =============================================================================
// main.cpp — exercice 6, chapitre 13 : ce que le défaut autorisait
//
// Calcule où chaque objet est dessiné avant et après la correction d'une
// caméra morte, et dit ce que la correction répare et ce qu'elle casse.
//
// Entrée : FENETRE W H ; VUE cx cy ZOOM z ; n ; n lignes nom GENRE x y.
// Sortie : nom AVANT ax ay APRES bx by STATUT, puis REPARES, CASSES, INTACTS.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>

namespace {

long long ProjeterX(long long x, long long centre, long long zoom, long long taille) {
	return (x - centre) * zoom + taille / 2;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::string mot;
	long long largeur = 0;
	long long hauteur = 0;
	std::cin >> mot >> largeur >> hauteur; // FENETRE

	long long cx = 0;
	long long cy = 0;
	long long zoom = 1;
	std::cin >> mot >> cx >> cy; // VUE cx cy
	std::cin >> mot >> zoom;     // ZOOM z
	if (zoom <= 0) {
		zoom = 1;
	}

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	long long repares = 0;
	long long casses = 0;
	long long intacts = 0;

	for (long long i = 0; i < n; ++i) {
		std::string nom;
		std::string genre;
		long long x = 0;
		long long y = 0;
		std::cin >> nom >> genre >> x >> y;

		const long long px = ProjeterX(x, cx, zoom, largeur);
		const long long py = ProjeterX(y, cy, zoom, hauteur);

		// Ce que l'appelant donne au moteur, et ce qu'il voulait.
		long long donneX = 0, donneY = 0;
		long long vouluX = 0, vouluY = 0;
		if (genre == "MONDE") {
			donneX = x;
			donneY = y;
			vouluX = px;
			vouluY = py;
		} else if (genre == "MAIN") {
			donneX = px; // l'appelant a projeté lui-même
			donneY = py;
			vouluX = px;
			vouluY = py;
		} else { // ECRAN
			donneX = x;
			donneY = y;
			vouluX = x;
			vouluY = y;
		}

		// Avant : le moteur ignore la caméra. Après : il applique P à tout.
		const long long avantX = donneX, avantY = donneY;
		const long long apresX = ProjeterX(donneX, cx, zoom, largeur);
		const long long apresY = ProjeterX(donneY, cy, zoom, hauteur);

		const bool avantJuste = (avantX == vouluX && avantY == vouluY);
		const bool apresJuste = (apresX == vouluX && apresY == vouluY);

		const char *statut = nullptr;
		if (avantJuste && apresJuste) {
			statut = "INTACT";
			++intacts;
		} else if (!avantJuste && apresJuste) {
			statut = "REPARE";
			++repares;
		} else {
			statut = "CASSE";
			++casses;
		}

		std::printf("%s AVANT %lld %lld APRES %lld %lld %s\n", nom.c_str(), avantX, avantY, apresX, apresY,
		            statut);
	}

	std::printf("REPARES %lld\n", repares);
	std::printf("CASSES %lld\n", casses);
	std::printf("INTACTS %lld\n", intacts);
	return 0;
}
