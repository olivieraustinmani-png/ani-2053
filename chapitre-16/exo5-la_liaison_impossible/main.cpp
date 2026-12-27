// =============================================================================
// main.cpp — exercice 5, chapitre 16 : la liaison impossible
//
// Relie des nœuds par leurs prises typées : refuse ce qui n'a pas de sens,
// traite la faute de type selon la politique choisie, puis donne l'ordre
// d'évaluation du graphe.
//
// Entrée : politique ; puis NOEUD / ENTREE / SORTIE / CONVERSION / LIER.
// Sortie : une ligne par LIER, puis LIENS, FAUTIFS, SIGNALES, ORDRE, EXECUTION.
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

struct Prise {
	std::string nom;
	std::string type;
};

struct Noeud {
	std::string nom;
	std::vector<Prise> entrees;
	std::vector<Prise> sorties;
};

struct Lien {
	int source = -1;      // nœud source
	std::string sortie;   // nom de la sortie
	int cible = -1;       // nœud cible
	std::string entree;   // nom de l'entrée
	bool fautif = false;  // faute de type (rouge ou acceptée par IGNORER)
};

const Prise *Trouver(const std::vector<Prise> &prises, const std::string &nom) {
	for (const Prise &p : prises) {
		if (p.nom == nom) {
			return &p;
		}
	}
	return nullptr;
}

// Y a-t-il un chemin de liens de « depuis » jusqu'à « jusqua » ?
bool Chemin(const std::vector<Lien> &liens, int depuis, int jusqua) {
	std::unordered_set<int> vus;
	std::vector<int> pile;
	pile.push_back(depuis);
	vus.insert(depuis);
	while (!pile.empty()) {
		const int c = pile.back();
		pile.pop_back();
		for (const Lien &l : liens) {
			if (l.source == c) {
				if (l.cible == jusqua) {
					return true;
				}
				if (vus.insert(l.cible).second) {
					pile.push_back(l.cible);
				}
			}
		}
	}
	return false;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::string politique;
	if (!(std::cin >> politique)) {
		return 0;
	}

	std::vector<Noeud> noeuds;
	std::unordered_map<std::string, int> index;
	std::unordered_set<std::string> conversions; // "de>vers"
	std::vector<Lien> liens;

	std::string mot;
	while (std::cin >> mot) {
		if (mot == "NOEUD") {
			std::string nom;
			std::cin >> nom;
			if (index.find(nom) == index.end()) {
				index[nom] = static_cast<int>(noeuds.size());
				noeuds.push_back(Noeud{nom, {}, {}});
			}
		} else if (mot == "ENTREE") {
			std::string n, p, t;
			std::cin >> n >> p >> t;
			const auto it = index.find(n);
			if (it != index.end()) {
				noeuds[static_cast<std::size_t>(it->second)].entrees.push_back(Prise{p, t});
			}
		} else if (mot == "SORTIE") {
			std::string n, p, t;
			std::cin >> n >> p >> t;
			const auto it = index.find(n);
			if (it != index.end()) {
				noeuds[static_cast<std::size_t>(it->second)].sorties.push_back(Prise{p, t});
			}
		} else if (mot == "CONVERSION") {
			std::string de, vers;
			std::cin >> de >> vers;
			conversions.insert(de + ">" + vers);
		} else if (mot == "LIER") {
			std::string a, sortie, b, entree;
			std::cin >> a >> sortie >> b >> entree;

			const auto ia = index.find(a);
			const auto ib = index.find(b);
			if (ia == index.end() || ib == index.end()) {
				std::printf("LIER %s %s %s %s REFUSE NOEUD_INCONNU\n", a.c_str(), sortie.c_str(), b.c_str(),
				            entree.c_str());
				continue;
			}
			const int na = ia->second;
			const int nb = ib->second;
			if (na == nb) {
				std::printf("LIER %s %s %s %s REFUSE MEME_NOEUD\n", a.c_str(), sortie.c_str(), b.c_str(),
				            entree.c_str());
				continue;
			}

			const Prise *ps = Trouver(noeuds[static_cast<std::size_t>(na)].sorties, sortie);
			const Prise *pe = Trouver(noeuds[static_cast<std::size_t>(nb)].entrees, entree);
			if (ps == nullptr || pe == nullptr) {
				if (Trouver(noeuds[static_cast<std::size_t>(na)].entrees, sortie) != nullptr ||
				    Trouver(noeuds[static_cast<std::size_t>(nb)].sorties, entree) != nullptr) {
					std::printf("LIER %s %s %s %s REFUSE SENS\n", a.c_str(), sortie.c_str(), b.c_str(),
					            entree.c_str());
				} else {
					std::printf("LIER %s %s %s %s REFUSE PRISE_INCONNUE\n", a.c_str(), sortie.c_str(),
					            b.c_str(), entree.c_str());
				}
				continue;
			}

			const bool compatible = (ps->type == pe->type) || conversions.count(ps->type + ">" + pe->type) != 0;
			const bool fauteDeType = !compatible;
			if (fauteDeType && politique == "EMPECHER") {
				std::printf("LIER %s %s %s %s REFUSE TYPE\n", a.c_str(), sortie.c_str(), b.c_str(),
				            entree.c_str());
				continue;
			}

			if (Chemin(liens, nb, na)) {
				std::printf("LIER %s %s %s %s REFUSE BOUCLE\n", a.c_str(), sortie.c_str(), b.c_str(),
				            entree.c_str());
				continue;
			}

			// Une entrée n'a qu'une source : l'ancien lien vers (b, entree) disparaît.
			bool remplace = false;
			for (auto it = liens.begin(); it != liens.end(); ++it) {
				if (it->cible == nb && it->entree == entree) {
					liens.erase(it);
					remplace = true;
					break;
				}
			}
			liens.push_back(Lien{na, sortie, nb, entree, fauteDeType});

			const char *verdict =
			    (fauteDeType && politique == "SIGNALER") ? "ROUGE" : "ACCEPTE";
			if (remplace) {
				std::printf("LIER %s %s %s %s %s REMPLACE\n", a.c_str(), sortie.c_str(), b.c_str(), entree.c_str(),
				            verdict);
			} else {
				std::printf("LIER %s %s %s %s %s\n", a.c_str(), sortie.c_str(), b.c_str(), entree.c_str(), verdict);
			}
		}
	}

	long long fautifs = 0;
	for (const Lien &l : liens) {
		if (l.fautif) {
			++fautifs;
		}
	}
	const long long signales = (politique == "SIGNALER") ? fautifs : 0;

	// L'ordre : passes sur les nœuds, ordre de déclaration ; un nœud est écrit
	// quand toutes ses sources sont déjà écrites.
	std::vector<bool> ecrit(noeuds.size(), false);
	std::vector<int> ordre;
	while (true) {
		bool progression = false;
		for (std::size_t i = 0; i < noeuds.size(); ++i) {
			if (ecrit[i]) {
				continue;
			}
			bool pret = true;
			for (const Lien &l : liens) {
				if (l.cible == static_cast<int>(i) && !ecrit[static_cast<std::size_t>(l.source)]) {
					pret = false;
					break;
				}
			}
			if (pret) {
				ecrit[i] = true;
				ordre.push_back(static_cast<int>(i));
				progression = true;
			}
		}
		if (!progression) {
			break;
		}
	}

	std::printf("LIENS %zu\n", liens.size());
	std::printf("FAUTIFS %lld\n", fautifs);
	std::printf("SIGNALES %lld\n", signales);
	std::printf("ORDRE");
	for (int i : ordre) {
		std::printf(" %s", noeuds[static_cast<std::size_t>(i)].nom.c_str());
	}
	if (ordre.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	std::printf("EXECUTION %s\n", fautifs > 0 ? "ECHEC" : "OK");
	return 0;
}
