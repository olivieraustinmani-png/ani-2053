// =============================================================================
// main.cpp — exercice 3, chapitre 15 : ouvrir avec un éditeur de texte
//
// Lit un fichier OBJ comme dans un éditeur de texte : sommets, UV écrites,
// normales, faces, triangles (éventail), UV réellement employées (coins de
// face), et noms des objets.
//
// Entrée : les lignes d'un fichier OBJ, jusqu'à la fin (peut être vide).
// Sortie : SOMMETS, UV, NORMALES, FACES, TRIANGLES, UV_UTILISEES, OBJETS.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long sommets = 0;
	long long uv = 0;
	long long normales = 0;
	long long faces = 0;
	long long triangles = 0;
	bool uvUtilisees = false;
	std::vector<std::string> objets;

	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		if (!ligne.empty() && ligne.back() == '\r') {
			ligne.pop_back();
		}
		std::istringstream flux(ligne);
		std::string mot;
		if (!(flux >> mot)) {
			continue; // ligne vide
		}

		// Comparer le mot ENTIER : « v » ne doit pas confondre « vt » ni « vn ».
		if (mot == "v") {
			++sommets;
		} else if (mot == "vt") {
			++uv;
		} else if (mot == "vn") {
			++normales;
		} else if (mot == "o") {
			std::string nom;
			if (flux >> nom) {
				objets.push_back(nom);
			}
		} else if (mot == "f") {
			++faces;
			long long coins = 0;
			std::string coin;
			while (flux >> coin) {
				++coins;
				// Un coin s'écrit a, a/b, a//c ou a/b/c. b non vide = UV employée.
				const std::size_t p1 = coin.find('/');
				if (p1 != std::string::npos) {
					const std::size_t p2 = coin.find('/', p1 + 1);
					const std::size_t fin = (p2 == std::string::npos) ? coin.size() : p2;
					if (p2 != std::string::npos && fin > p1 + 1) {
						uvUtilisees = true; // il y a un b non vide
					}
				}
			}
			// Éventail : une face de k coins donne k-2 triangles.
			if (coins >= 3) {
				triangles += coins - 2;
			}
		}
		// Toute autre ligne est ignorée (commentaire, mtllib, usemtl, s, g...).
	}

	std::printf("SOMMETS %lld\n", sommets);
	std::printf("UV %lld\n", uv);
	std::printf("NORMALES %lld\n", normales);
	std::printf("FACES %lld\n", faces);
	std::printf("TRIANGLES %lld\n", triangles);
	std::printf("UV_UTILISEES %s\n", uvUtilisees ? "OUI" : "NON");
	std::printf("OBJETS %zu", objets.size());
	for (const std::string &nom : objets) {
		std::printf(" %s", nom.c_str());
	}
	std::printf("\n");
	return 0;
}
