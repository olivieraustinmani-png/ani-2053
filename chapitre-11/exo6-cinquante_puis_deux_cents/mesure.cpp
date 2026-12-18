// mesure.cpp — exo 6, chapitre 11 : cinquante, puis deux cents
// Mesure le cout d'enregistrement et de relecture d'une planche de N images
// avec le vrai format NkRef (NKRF), sans fenetre ni interface. 20 appels.
// Usage : mesure.exe <N>
#include "NkRef/NkRefFile.h"
#include "NKTime/NkChrono.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

using namespace nkref;

int main(int argc, char **argv) {
	const int n = (argc > 1) ? std::atoi(argv[1]) : 50;
	if (n <= 0) {
		return 1;
	}

	NkRefBoard board;
	NkRefView view; // vue par defaut : centre (0, 0), zoom 1

	// Une planche de N images de 100x80, chacune avec 1000 octets source
	// inventes. Le stockage des octets reste stable (reserve, jamais realloue).
	std::vector<nkentseu::NkVector<uint8>> sources(static_cast<std::size_t>(n));
	std::vector<NkRefFileImage> images(static_cast<std::size_t>(n));
	for (int i = 0; i < n; ++i) {
		board.AddItem(nkentseu::math::NkVec2f{static_cast<nkentseu::float32>((i % 10) * 120),
		                                     static_cast<nkentseu::float32>((i / 10) * 100)},
		              100u, 80u, nkentseu::NkString(""));
		nkentseu::NkVector<uint8> &src = sources[static_cast<std::size_t>(i)];
		src.Reserve(1000u);
		for (int k = 0; k < 1000; ++k) {
			src.PushBack(static_cast<nkentseu::uint8>((i + k) & 0xFF));
		}
		images[static_cast<std::size_t>(i)].data = src.Data();
		images[static_cast<std::size_t>(i)].size = src.Size();
	}

	// 20 ecritures chronometrees.
	nkentseu::NkVector<uint8> octets;
	nkentseu::NkChrono chrono;
	for (int i = 0; i < 20; ++i) {
		NkRefSerialize(octets, board, images.data(), view, false, true);
	}
	const double ecrire = chrono.Elapsed().milliseconds / 20.0;

	// 20 relectures faites sur les octets ecrits par la derniere ecriture.
	NkVector<NkRefLoadedItem> itemsLus;
	NkVector<NkRefStroke> traitsLus;
	NkRefView vueLue;
	bool sombreLu = false;
	bool grilleLue = true;
	chrono.Reset();
	for (int i = 0; i < 20; ++i) {
		NkRefDeserialize(octets.Data(), octets.Size(), itemsLus, traitsLus, vueLue, sombreLu, grilleLue);
	}
	const double relire = chrono.Elapsed().milliseconds / 20.0;

	std::printf("images : %d, octets : %zu, ecrire : %.3f ms, relire : %.3f ms\n", n,
	            static_cast<std::size_t>(octets.Size()), ecrire, relire);
	return 0;
}
