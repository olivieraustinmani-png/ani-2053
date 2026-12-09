// =============================================================================
// main.cpp — exercice 9, chapitre 11 : la matrice
//
// Range une liste de manques dans les quatre cases valeur/coût, écarte ce qui
// n'a rien à faire dans la liste, et dit si la liste ose refuser quelque chose.
//
// Entrée : N ; N lignes « nom valeur cout etiquette genre [cible] ».
// Sortie : CASE nom etiquette (entrées gardées), HORS_LISTE nom raison
//          (entrées écartées), puis VERDICT HONNETE | COMPLAISANT.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <algorithm>
#include <cstdio>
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
	if (valeurForte && !coutEleve) return 0; // MAINTENANT
	if (valeurForte && coutEleve) return 1;  // DECOUPER
	if (!valeurForte && !coutEleve) return 2; // EN_PASSANT
	return 3;                                 // ON_NE_LE_FAIT_PAS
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

const char *Raison(const Entree &e) {
	if (e.genre == "REECRITURE") return "reecriture";
	if (e.genre == "CHOIX") return "choix";
	return "sans_etiquette"; // etiquette "-"
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}

	std::vector<Entree> entrees;
	entrees.reserve(static_cast<std::size_t>(n));
	for (long long i = 0; i < n; ++i) {
		Entree e;
		e.ordre = static_cast<std::size_t>(i);
		std::cin >> e.nom >> e.valeur >> e.cout >> e.etiquette >> e.genre;
		if (e.genre == "SOCLE") {
			std::cin >> e.cible;
		}
		entrees.push_back(e);
	}

	// Valeur effective : un SOCLE prend la plus grande de sa valeur et de celle
	// de sa cible, si la cible est une entrée MANQUE gardée.
	std::unordered_map<std::string, const Entree *> parNom;
	for (const Entree &e : entrees) {
		parNom[e.nom] = &e;
	}
	std::unordered_map<std::string, long long> valeurEffective;
	for (const Entree &e : entrees) {
		valeurEffective[e.nom] = e.valeur;
	}
	for (const Entree &e : entrees) {
		if (e.genre != "SOCLE") {
			continue;
		}
		const auto it = parNom.find(e.cible);
		if (it != parNom.end()) {
			const Entree &cible = *it->second;
			const bool cibleGardee = (cible.genre != "REECRITURE" && cible.genre != "CHOIX" &&
			                          cible.etiquette != "-" && cible.genre == "MANQUE");
			if (cibleGardee) {
				valeurEffective[e.nom] = std::max(e.valeur, cible.valeur);
			}
		}
	}

	std::vector<const Entree *> gardees;
	for (const Entree &e : entrees) {
		const bool ecartee = (e.genre == "REECRITURE" || e.genre == "CHOIX" || e.etiquette == "-");
		if (!ecartee) {
			gardees.push_back(&e);
		}
	}

	std::stable_sort(gardees.begin(), gardees.end(), [&](const Entree *a, const Entree *b) {
		const int caseA = RangCase(valeurEffective[a->nom], a->cout);
		const int caseB = RangCase(valeurEffective[b->nom], b->cout);
		if (caseA != caseB) {
			return caseA < caseB;
		}
		if (RangEtiquette(a->etiquette) != RangEtiquette(b->etiquette)) {
			return RangEtiquette(a->etiquette) < RangEtiquette(b->etiquette);
		}
		const long long va = valeurEffective[a->nom];
		const long long vb = valeurEffective[b->nom];
		if (va != vb) {
			return va > vb; // plus forte valeur d'abord
		}
		if (a->cout != b->cout) {
			return a->cout < b->cout; // plus faible coût d'abord
		}
		return a->ordre < b->ordre;
	});

	bool unRefus = false;
	for (const Entree *e : gardees) {
		const int rang = RangCase(valeurEffective[e->nom], e->cout);
		if (rang == 3) {
			unRefus = true;
		}
		std::printf("%s %s %s\n", NomCase(rang), e->nom.c_str(), e->etiquette.c_str());
	}

	for (const Entree &e : entrees) {
		const bool ecartee = (e.genre == "REECRITURE" || e.genre == "CHOIX" || e.etiquette == "-");
		if (ecartee) {
			std::printf("HORS_LISTE %s %s\n", e.nom.c_str(), Raison(e));
		}
	}

	std::printf("VERDICT %s\n", unRefus ? "HONNETE" : "COMPLAISANT");
	return 0;
}
