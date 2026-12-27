// =============================================================================
// main.cpp — exercice 1, chapitre 16 : la mesure du terrain
//
// Mesure un système de fichiers de code : lignes de chaque point d'entrée,
// seul et avec ce qu'il inclut ; lignes par lieu ; par où commencer à lire.
//
// Entrée : n ; n lignes « nom lieu lignes » ; m ; m lignes « a b » (a inclut b).
// Sortie : une ligne par point d'entrée, une par lieu, puis TOTAL, ENTREES,
//          CACHEES, COMMENCER_PAR, PART.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct Fichier {
	std::string nom;
	std::string lieu;
	long long lignes = 0;
	std::vector<int> inclus; // indices des fichiers que celui-ci inclut
};

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	std::vector<Fichier> fichiers(static_cast<std::size_t>(n));
	std::unordered_map<std::string, int> index;
	for (long long i = 0; i < n; ++i) {
		Fichier &f = fichiers[static_cast<std::size_t>(i)];
		std::cin >> f.nom >> f.lieu >> f.lignes;
		if (f.lignes < 0) {
			f.lignes = 0;
		}
		index[f.nom] = static_cast<int>(i);
	}

	long long m = 0;
	if (!(std::cin >> m) || m < 0) {
		m = 0;
	}
	std::vector<bool> estInclus(static_cast<std::size_t>(n), false);
	for (long long i = 0; i < m; ++i) {
		std::string a, b;
		std::cin >> a >> b;
		const auto ia = index.find(a);
		const auto ib = index.find(b);
		if (ia == index.end() || ib == index.end()) {
			continue;
		}
		fichiers[static_cast<std::size_t>(ia->second)].inclus.push_back(ib->second);
		estInclus[static_cast<std::size_t>(ib->second)] = true;
	}

	// Points d'entrée : fichiers que personne n'inclut, dans l'ordre de l'entrée.
	std::vector<int> entrees;
	for (long long i = 0; i < n; ++i) {
		if (!estInclus[static_cast<std::size_t>(i)]) {
			entrees.push_back(static_cast<int>(i));
		}
	}

	// AVEC : le fichier et tous ceux qu'il atteint, chacun une seule fois.
	std::vector<long long> avec(static_cast<std::size_t>(n), 0);
	for (int e : entrees) {
		std::unordered_set<int> vus;
		std::vector<int> pile;
		pile.push_back(e);
		vus.insert(e);
		long long totalAvec = 0;
		while (!pile.empty()) {
			const int c = pile.back();
			pile.pop_back();
			totalAvec += fichiers[static_cast<std::size_t>(c)].lignes;
			for (int suivant : fichiers[static_cast<std::size_t>(c)].inclus) {
				if (vus.insert(suivant).second) {
					pile.push_back(suivant);
				}
			}
		}
		avec[static_cast<std::size_t>(e)] = totalAvec;
	}

	for (int e : entrees) {
		const Fichier &f = fichiers[static_cast<std::size_t>(e)];
		std::printf("%s SEUL %lld AVEC %lld\n", f.nom.c_str(), f.lignes, avec[static_cast<std::size_t>(e)]);
	}

	// Les lieux, dans l'ordre de leur première apparition.
	std::vector<std::string> ordreLieux;
	std::unordered_map<std::string, long long> totalLieu;
	long long total = 0;
	for (const Fichier &f : fichiers) {
		total += f.lignes;
		if (totalLieu.find(f.lieu) == totalLieu.end()) {
			ordreLieux.push_back(f.lieu);
			totalLieu[f.lieu] = 0;
		}
		totalLieu[f.lieu] += f.lignes;
	}
	for (const std::string &lieu : ordreLieux) {
		std::printf("LIEU %s %lld\n", lieu.c_str(), totalLieu[lieu]);
	}

	long long entreesLignes = 0;
	for (int e : entrees) {
		entreesLignes += fichiers[static_cast<std::size_t>(e)].lignes;
	}
	const long long cachees = total - entreesLignes;

	// COMMENCER_PAR : plus grand AVEC ; à égalité, le premier de l'entrée.
	int meilleur = -1;
	for (int e : entrees) {
		if (meilleur < 0 || avec[static_cast<std::size_t>(e)] > avec[static_cast<std::size_t>(meilleur)]) {
			meilleur = e;
		}
	}
	long long part = 0;
	if (meilleur >= 0 && total > 0) {
		part = (100LL * avec[static_cast<std::size_t>(meilleur)]) / total;
	}

	std::printf("TOTAL %lld\n", total);
	std::printf("ENTREES %lld\n", entreesLignes);
	std::printf("CACHEES %lld\n", cachees);
	if (meilleur >= 0) {
		std::printf("COMMENCER_PAR %s\n", fichiers[static_cast<std::size_t>(meilleur)].nom.c_str());
	} else {
		std::printf("COMMENCER_PAR AUCUN\n");
	}
	std::printf("PART %lld\n", part);
	return 0;
}
