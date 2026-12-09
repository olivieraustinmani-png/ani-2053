// =============================================================================
// main.cpp — exercice 10, chapitre 11 : la ligne la plus honnête
//
// Range une liste de manques de l'outil de planches d'images dans les quatre
// cases valeur/coût, écarte ce qui n'a rien à faire dans la liste, et dit si la
// liste ose refuser quelque chose (la case ON_NE_LE_FAIT_PAS).
//
// Entrée : N ; N lignes « nom valeur cout etiquette genre [cible] ».
// Sortie : CASE nom etiquette (entrées gardées), HORS_LISTE nom raison
//          (entrées écartées), puis VERDICT HONNETE | COMPLAISANT.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

struct Entree {
	std::string nom;
	long long valeur = 1;
	long long cout = 1;
	std::string etiquette;
	std::string genre;
	std::string cible;
	std::size_t ordre = 0;
};

// Ordre imposé des cases : MAINTENANT, DECOUPER, EN_PASSANT, ON_NE_LE_FAIT_PAS.
int RangCase(long long valeur, long long cout) {
	const bool valeurForte = (valeur >= 3);
	const bool coutEleve = (cout >= 3);
	if (valeurForte && !coutEleve) return 0;
	if (valeurForte && coutEleve) return 1;
	if (!valeurForte && !coutEleve) return 2;
	return 3;
}

const char *NomCase(int rang) {
	switch (rang) {
		case 0: return "MAINTENANT";
		case 1: return "DECOUPER";
		case 2: return "EN_PASSANT";
		default: return "ON_NE_LE_FAIT_PAS";
	}
}

int RangEtiquette(const std::string &e) {
	if (e == "MESUREE") return 0;
	if (e == "OBSERVEE") return 1;
	if (e == "SUPPOSEE") return 2;
	return 3;
}

bool EstEcartee(const Entree &e) {
	return e.genre == "REECRITURE" || e.genre == "CHOIX" || e.etiquette == "-";
}

const char *Raison(const Entree &e) {
	if (e.genre == "REECRITURE") return "reecriture";
	if (e.genre == "CHOIX") return "choix";
	return "sans_etiquette";
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);

	// La liste vient d'un fichier « matrice.txt » (ou, à défaut, de l'entrée
	// standard) : on lance la matrice sur son propre fichier.
	std::ifstream fichier("matrice.txt");
	std::istream &in = fichier ? static_cast<std::istream &>(fichier) : std::cin;
	in.tie(nullptr);

	long long n = 0;
	if (!(in >> n) || n < 0) {
		n = 0;
	}

	std::vector<Entree> entrees;
	entrees.reserve(static_cast<std::size_t>(n));
	for (long long i = 0; i < n; ++i) {
		Entree e;
		e.ordre = static_cast<std::size_t>(i);
		in >> e.nom >> e.valeur >> e.cout >> e.etiquette >> e.genre;
		if (e.genre == "SOCLE") {
			in >> e.cible;
		}
		entrees.push_back(e);
	}

	std::unordered_map<std::string, const Entree *> parNom;
	for (const Entree &e : entrees) {
		parNom[e.nom] = &e;
	}

	// Valeur effective : un SOCLE prend la plus grande de sa valeur et de celle
	// de sa cible, si la cible est une entrée MANQUE gardée.
	std::unordered_map<std::string, long long> valeur;
	for (const Entree &e : entrees) {
		valeur[e.nom] = e.valeur;
	}
	for (const Entree &e : entrees) {
		if (e.genre != "SOCLE") {
			continue;
		}
		const auto it = parNom.find(e.cible);
		if (it != parNom.end()) {
			const Entree &cible = *it->second;
			if (cible.genre == "MANQUE" && !EstEcartee(cible)) {
				valeur[e.nom] = std::max(e.valeur, cible.valeur);
			}
		}
	}

	std::vector<const Entree *> gardees;
	for (const Entree &e : entrees) {
		if (!EstEcartee(e)) {
			gardees.push_back(&e);
		}
	}

	std::stable_sort(gardees.begin(), gardees.end(), [&](const Entree *a, const Entree *b) {
		const int ca = RangCase(valeur[a->nom], a->cout);
		const int cb = RangCase(valeur[b->nom], b->cout);
		if (ca != cb) return ca < cb;
		if (RangEtiquette(a->etiquette) != RangEtiquette(b->etiquette)) {
			return RangEtiquette(a->etiquette) < RangEtiquette(b->etiquette);
		}
		if (valeur[a->nom] != valeur[b->nom]) return valeur[a->nom] > valeur[b->nom];
		if (a->cout != b->cout) return a->cout < b->cout;
		return a->ordre < b->ordre;
	});

	bool unRefus = false;
	for (const Entree *e : gardees) {
		const int rang = RangCase(valeur[e->nom], e->cout);
		if (rang == 3) {
			unRefus = true;
		}
		std::printf("%s %s %s\n", NomCase(rang), e->nom.c_str(), e->etiquette.c_str());
	}

	for (const Entree &e : entrees) {
		if (EstEcartee(e)) {
			std::printf("HORS_LISTE %s %s\n", e.nom.c_str(), Raison(e));
		}
	}

	std::printf("VERDICT %s\n", unRefus ? "HONNETE" : "COMPLAISANT");
	return 0;
}
