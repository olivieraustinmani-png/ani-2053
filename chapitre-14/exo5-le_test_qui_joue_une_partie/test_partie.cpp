// test_partie.cpp — exo 5, chapitre 14 : le test qui joue une partie
// Joue une partie entiere contre les vraies regles NkDames, sans fenetre.
// Strategie imposee : chaque camp joue le PREMIER coup legal ; Jouer passe le trait.
#include "Dames/NkDamesRegles.h"
#include <cstdio>

using namespace nkentseu::jeux;

namespace {
struct Issue {
	bool ok = false;
	int coups = 0;
	int blancs = 0;
	int noirs = 0;
	NkDamesCamp gagnant = NkDamesCamp::NK_BLANC;
};

Issue JouerPartie() {
	Issue r;
	NkDamesPartie p;
	while (true) {
		NkDamesCamp g = NkDamesCamp::NK_BLANC;
		if (p.EstTerminee(g)) {
			r.gagnant = g;
			break;
		}
		nkentseu::NkVector<NkDamesCoup> coups;
		p.CoupsLegaux(coups);
		if (coups.Size() == 0 || r.coups >= 1000) {
			return r;
		}
		if (!p.Jouer(coups[0])) {
			return r;
		}
		++r.coups;
	}
	r.blancs = p.CompterPieces(NkDamesCamp::NK_BLANC);
	r.noirs = p.CompterPieces(NkDamesCamp::NK_NOIR);
	const NkDamesCamp perdant = p.Trait();
	nkentseu::NkVector<NkDamesCoup> coups;
	p.CoupsLegaux(coups);
	r.ok = (coups.Size() == 0 && r.gagnant != perdant);
	return r;
}
} // namespace

int main() {
	const Issue a = JouerPartie();
	const Issue b = JouerPartie();
	if (!a.ok) {
		std::printf("ECHEC\n");
		return 1;
	}
	std::printf("partie : %d coups, blancs %d pieces, noirs %d pieces, gagnant %s OK\n", a.coups,
	            a.blancs, a.noirs, a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR");
	const bool identique = (b.ok && b.coups == a.coups && b.blancs == a.blancs && b.noirs == a.noirs &&
	                        b.gagnant == a.gagnant);
	std::printf("rejouee : %s\n", identique ? "identique OK" : "differente ECHEC");
	if (!identique) {
		return 1;
	}
	std::printf("TOUS LES TESTS PASSENT\n");
	return 0;
}
