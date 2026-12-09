// temoin.cpp — exo 9, chapitre 13 : le rapport transmissible
// Verifie la promesse de l'en-tete de NkThreadPool : les taches haute priorite
// passent avant les basses. Un seul ouvrier et un "feu" (semaphore a zero)
// figent l'ordre : les taches suivantes s'empilent sans commencer.
#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"
#include <cstdio>
#include <cstring>
#include <string>

namespace {
struct Essai {
	std::string premier;
	std::string second;
	const char *attendu[2];
};

// Soumet les deux taches (basse/haut) dans l'ordre demande, puis libere le feu.
void Jouer(nkentseu::threading::NkThreadPool &pool, nkentseu::threading::NkSemaphore &feu, bool basseDAbord,
           std::string &obtenuPremier, std::string &obtenuSecond) {
	static char trace[2][16];
	std::memset(trace, 0, sizeof(trace));
	int index = 0;
	auto noter = [&](const char *nom) {
		if (index < 2) {
			std::strncpy(trace[index], nom, 15);
		}
		++index;
	};

	// La premiere tache attend le feu : elle bloque l'unique ouvrier.
	pool.Enqueue([&]() { feu.Acquire(); });

	const char *haute = "haute";
	const char *basse = "basse";
	if (basseDAbord) {
		pool.EnqueuePriority([&]() { noter(basse); }, -2);
		pool.EnqueuePriority([&]() { noter(haute); }, +2);
	} else {
		pool.EnqueuePriority([&]() { noter(haute); }, +2);
		pool.EnqueuePriority([&]() { noter(basse); }, -2);
	}

	feu.Release();
	pool.Join();
	obtenuPremier = trace[0];
	obtenuSecond = trace[1];
}

void Afficher(bool basseDAbord, const std::string &premier, const std::string &second) {
	const bool ok = (premier == "haute" && second == "basse");
	std::printf("%s soumise en premier : obtenu %s puis... %s, attendu haute puis basse %s\n",
	            basseDAbord ? "basse" : "haute", premier.c_str(), second.c_str(), ok ? "OK" : "ECHEC");
}
} // namespace

int main() {
	nkentseu::threading::NkThreadPool pool(1);
	nkentseu::threading::NkSemaphore feu(0u);

	std::string premier, second;
	Jouer(pool, feu, true, premier, second);
	Afficher(true, premier, second);

	nkentseu::threading::NkSemaphore feu2(0u);
	Jouer(pool, feu2, false, premier, second);
	Afficher(false, premier, second);
	return 0;
}
