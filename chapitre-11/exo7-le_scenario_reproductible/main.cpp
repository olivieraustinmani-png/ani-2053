// =============================================================================
// main.cpp — exercice 7, chapitre 11 : le scénario reproductible
//
// Lit les variables NK_AGENT_* d'un scénario de test, les découpe comme l'outil
// piloté, et déroule sa boucle : au tour t les actions de numéro t, puis le
// compteur passe à t+1 et les captures de numéro t+1, puis la sortie éventuelle.
//
// Entrée : des lignes NOM=valeur jusqu'à la fin.
// Sortie : une ligne TOUR t ... par action qui a lieu, ARRET t ou SANS_ARRET,
//          JAMAIS j, IGNORES i.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace {
	enum class Type { Pan, Zoom, Drop, Click, Move, Pack, Grid };

	struct Action {
		Type type = Type::Pack;
		long long n = 0;
		std::string a; // pan: dx ; zoom: f ; drop: chemin ; click: px ; move: dx ; grid: v
		std::string b; // pan: dy ; zoom: px ; drop: px ; click: py ; move: dy
		std::string c; // zoom: py ; drop: py
		bool aLieu = false;
	};

	struct Capture {
		long long n = 0;
		bool aLieu = false;
	};

	// Découpe une valeur sur le séparateur donné (';' pour DROP/CLICK, ',' pour
	// SHOT) : au plus 8 éléments retenus, les autres comptent comme ignorés.
	std::vector<std::string> Decouper(const std::string &valeur, long long &ignores, long long maxi,
	                                  char sep = ';') {
		std::vector<std::string> elements;
		std::size_t debut = 0;
		while (debut <= valeur.size()) {
			std::size_t fin = valeur.find(sep, debut);
			if (fin == std::string::npos) {
				fin = valeur.size();
			}
			const std::string elem = valeur.substr(debut, fin - debut);
			if (!elem.empty()) {
				if (static_cast<long long>(elements.size()) < maxi) {
					elements.push_back(elem);
				} else {
					++ignores; // au-delà de 8 : ignoré
				}
			}
			if (fin == valeur.size()) {
				break;
			}
			debut = fin + 1;
		}
		return elements;
	}

	// Découpe "a:b:c" en champs ; rend false si moins de minChamps.
	bool DecouperChamps(const std::string &elem, char sep, int minChamps, std::vector<std::string> &champs) {
		champs.clear();
		std::size_t debut = 0;
		while (debut <= elem.size()) {
			std::size_t fin = elem.find(sep, debut);
			if (fin == std::string::npos) {
				fin = elem.size();
			}
			champs.push_back(elem.substr(debut, fin - debut));
			if (fin == elem.size()) {
				break;
			}
			debut = fin + 1;
		}
		return static_cast<int>(champs.size()) >= minChamps;
	}

	bool EstEntier(const std::string &s, long long &v) {
		if (s.empty()) {
			return false;
		}
		std::size_t i = 0;
		if (s[0] == '-' || s[0] == '+') {
			i = 1;
		}
		if (i >= s.size()) {
			return false;
		}
		for (std::size_t k = i; k < s.size(); ++k) {
			if (s[k] < '0' || s[k] > '9') {
				return false;
			}
		}
		v = std::strtoll(s.c_str(), nullptr, 10);
		return true;
	}
} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::vector<Action> actions;
	std::vector<Capture> captures;
	bool aExit = false;
	long long exitN = 0;
	long long ignores = 0;

	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		if (!ligne.empty() && ligne.back() == '\r') {
			ligne.pop_back();
		}
		const std::size_t eq = ligne.find('=');
		if (eq == std::string::npos) {
			continue;
		}
		const std::string nom = ligne.substr(0, eq);
		const std::string valeur = ligne.substr(eq + 1);

		if (nom == "NK_AGENT_SHOT") {
			for (const std::string &elem : Decouper(valeur, ignores, 8, ',')) {
				Capture c;
				if (!EstEntier(elem, c.n)) {
					++ignores;
					continue;
				}
				captures.push_back(c);
			}
		} else if (nom == "NK_AGENT_EXIT") {
			if (!EstEntier(valeur, exitN)) {
				++ignores;
				continue;
			}
			aExit = true;
		} else if (nom == "NK_AGENT_PACK") {
			Action a;
			a.type = Type::Pack;
			if (!EstEntier(valeur, a.n)) {
				++ignores;
				continue;
			}
			actions.push_back(a);
		} else if (nom == "NK_AGENT_PAN" || nom == "NK_AGENT_MOVE" || nom == "NK_AGENT_ZOOM" ||
				   nom == "NK_AGENT_GRID") {
			const int minChamps = (nom == "NK_AGENT_ZOOM") ? 4 : ((nom == "NK_AGENT_GRID") ? 2 : 3);
			std::vector<std::string> ch;
			long long n = 0;
			if (!DecouperChamps(valeur, ':', minChamps, ch) || !EstEntier(ch[0], n)) {
				++ignores;
				continue;
			}
			Action a;
			a.n = n;
			a.type = (nom == "NK_AGENT_PAN")    ? Type::Pan
					 : (nom == "NK_AGENT_MOVE") ? Type::Move
					 : (nom == "NK_AGENT_ZOOM") ? Type::Zoom
												: Type::Grid;
			a.a = ch[1];
			a.b = (ch.size() > 2) ? ch[2] : "";
			a.c = (ch.size() > 3) ? ch[3] : "";
			actions.push_back(a);
		} else if (nom == "NK_AGENT_DROP" || nom == "NK_AGENT_CLICK") {
			const bool estDrop = (nom == "NK_AGENT_DROP");
			// CLICK = n:px:py (3 champs) ; DROP est traité à part (n:px:py:chemin).
			const int minChamps = 3;
			long long retenus = 0;
			for (const std::string &elem : Decouper(valeur, ignores, 8)) {
				// Pour DROP, le chemin est tout ce qui suit le troisième
				// deux-points : on ne découpe donc qu'en trois morceaux.
					std::vector<std::string> ch;
					std::size_t p1 = elem.find(':');
				std::size_t p2 = (p1 == std::string::npos) ? std::string::npos : elem.find(':', p1 + 1);
				std::size_t p3 = (p2 == std::string::npos) ? std::string::npos : elem.find(':', p2 + 1);
				if (estDrop) {
					// Pour DROP, la forme est n:px:py:chemin — le chemin est tout ce
					// qui suit le troisième deux-points, deux-points compris.
					if (p1 == std::string::npos || p2 == std::string::npos || p3 == std::string::npos) {
						++ignores;
						continue;
					}
					ch.push_back(elem.substr(0, p1));               // n
					ch.push_back(elem.substr(p1 + 1, p2 - p1 - 1)); // px
					ch.push_back(elem.substr(p2 + 1, p3 - p2 - 1)); // py
					ch.push_back(elem.substr(p3 + 1));              // chemin = le reste
				} else {
					if (!DecouperChamps(elem, ':', minChamps, ch)) {
						++ignores;
						continue;
					}
				}
				Action a;
				long long n = 0;
				long long pxTemp = 0;
				long long pyTemp = 0;
				// n doit être un entier ; pour CLICK, px et py aussi.
				bool valide = EstEntier(ch[0], n) && EstEntier(ch[1], pxTemp) && EstEntier(ch[2], pyTemp);
				if (!valide) {
					++ignores;
					continue;
				}
				a.n = n;
				a.type = estDrop ? Type::Drop : Type::Click;
				if (estDrop) {
					// ch = { n, px, py, chemin }
					a.a = ch[3]; // chemin
					a.b = ch[1]; // px
					a.c = ch[2]; // py
				} else {
					// ch = { n, px, py }
					a.a = ch[1]; // px
					a.b = ch[2]; // py
				}
				actions.push_back(a);
				++retenus;
				if (retenus >= 8) {
					break;
				}
			}
		}
	}

	// Déroulé de la boucle.
	long long arret = -1;
	long long tour = 0;
	const long long limiteBoucle = 1000000000LL; // garde-fou : jamais atteint si la sortie est valide
	while (tour <= limiteBoucle) {
		// Capture de numéro t : le compteur de trames a atteint t EN FIN de tour
		// précédent, donc la capture a lieu avant les actions du tour t.
		if (tour > 0) {
			for (Capture &c : captures) {
				if (!c.aLieu && c.n == tour) {
					c.aLieu = true;
					std::printf("TOUR %lld CAPTURE\n", tour - 1);
				}
			}
		}

		// Actions du tour t, n = t > 0, dans l'ordre : PAN, ZOOM, DROP, CLICK, MOVE, PACK, GRID.
		const Type ordre[7] = {Type::Pan, Type::Zoom, Type::Drop, Type::Click, Type::Move, Type::Pack, Type::Grid};
		for (const Type t : ordre) {
			for (Action &a : actions) {
				if (a.aLieu || a.type != t || a.n != tour || a.n <= 0) {
					continue;
				}
				a.aLieu = true;
				switch (a.type) {
					case Type::Pan:
						std::printf("TOUR %lld PAN %s %s\n", tour, a.a.c_str(), a.b.c_str());
						break;
					case Type::Zoom:
						std::printf("TOUR %lld ZOOM %s %s %s\n", tour, a.a.c_str(), a.b.c_str(), a.c.c_str());
						break;
					case Type::Drop:
						std::printf("TOUR %lld DEPOT %s %s %s\n", tour, a.a.c_str(), a.b.c_str(), a.c.c_str());
						break;
					case Type::Click:
						std::printf("TOUR %lld CLIC %s %s\n", tour, a.a.c_str(), a.b.c_str());
						break;
					case Type::Move:
						std::printf("TOUR %lld MOVE %s %s\n", tour, a.a.c_str(), a.b.c_str());
						break;
					case Type::Pack:
						std::printf("TOUR %lld RANGE\n", tour);
						break;
					case Type::Grid:
						std::printf("TOUR %lld GRILLE %s\n", tour, a.a.c_str());
						break;
				}
			}
		}

		// Le compteur passe à t + 1 : la capture de t + 1 a lieu tout de suite,
		// au tour t, avant l'arrêt éventuel et avant les actions du tour suivant.
		const long long suivant = tour + 1;
		for (Capture &c : captures) {
			if (!c.aLieu && c.n == suivant) {
				c.aLieu = true;
				std::printf("TOUR %lld CAPTURE\n", tour);
			}
		}

		// Sortie : plus grande que zéro, atteinte par t + 1.
		if (aExit && exitN > 0 && suivant >= exitN) {
			arret = tour;
			break;
		}
		++tour;

		// Sans sortie, la boucle s'arrête quand plus rien ne peut avoir lieu.
		if (!aExit || exitN <= 0) {
			bool resteAction = false;
			for (const Action &a : actions) {
				if (!a.aLieu && a.n > 0) {
					resteAction = true;
					break;
				}
			}
			bool resteCapture = false;
			for (const Capture &c : captures) {
				if (!c.aLieu && c.n > 0) {
					resteCapture = true;
					break;
				}
			}
			if (!resteAction && !resteCapture) {
				break;
			}
		}
	}

	if (arret >= 0) {
		std::printf("ARRET %lld\n", arret);
	} else {
		std::printf("SANS_ARRET\n");
	}

	// JAMAIS : les actions et captures gardées qui n'ont jamais eu lieu.
	long long jamais = 0;
	for (const Action &a : actions) {
		if (!a.aLieu) {
			++jamais;
		}
	}
	for (const Capture &c : captures) {
		if (!c.aLieu) {
			++jamais;
		}
	}
	std::printf("JAMAIS %lld\n", jamais);
	std::printf("IGNORES %lld\n", ignores);
	return 0;
}
