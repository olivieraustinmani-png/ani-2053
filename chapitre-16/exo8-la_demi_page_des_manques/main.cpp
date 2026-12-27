// =============================================================================
// main.cpp — exercice 8, chapitre 16 : la demi-page des manques
//
// Relit, ligne par ligne, la demi-page où l'on dit ce que l'outil ne fait pas :
// y repère les excuses, les promesses de date et le jargon de programmeur.
//
// Entrée : les lignes de la demi-page, jusqu'à la fin (UTF-8, accents compris).
// Sortie : une ligne par ligne non vide (numéro + OK ou fautes), puis LIGNES,
//          EXCUSES, PROMESSES, JARGONS, LONGUEUR, VERDICT.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

// Le texte est en UTF-8 : on découpe sur les octets (le caractère accentué
// n'est jamais coupé par accident s'il est bien formé), et on compare des mots.
bool EstLettreOuChiffre(unsigned char c) {
	return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c >= 0x80;
}

std::string Minuscules(std::string s) {
	for (char &c : s) {
		if (c >= 'A' && c <= 'Z') {
			c = static_cast<char>(c - 'A' + 'a');
		}
	}
	return s;
}

struct Listes {
	std::unordered_set<std::string> excuses;
	std::unordered_set<std::string> promesses;
	std::unordered_set<std::string> jargon;
};

bool EstAnnee(const std::string &mot) {
	if (mot.size() != 4) {
		return false;
	}
	if (mot[0] != '2' || mot[1] != '0') {
		return false;
	}
	for (int i = 2; i < 4; ++i) {
		if (mot[static_cast<std::size_t>(i)] < '0' || mot[static_cast<std::size_t>(i)] > '9') {
			return false;
		}
	}
	return true;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	Listes L;
	for (const char *w : {"désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"}) {
		L.excuses.insert(w);
	}
	for (const char *w : {"bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"}) {
		L.promesses.insert(w);
	}
	for (const char *w : {"texture", "sérialiser", "sérialisation", "importer", "instance", "compiler", "pointeur",
	                      "mémoire", "bibliothèque", "shader"}) {
		L.jargon.insert(w);
	}

	long long lignesNonVides = 0;
	long long excuses = 0;
	long long promesses = 0;
	long long jargons = 0;

	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		if (!ligne.empty() && ligne.back() == '\r') {
			ligne.pop_back();
		}
		// Ligne vide ou faite d'espaces : ignorée, pas numérotée.
		bool vide = true;
		for (char c : ligne) {
			if (c != ' ' && c != '\t') {
				vide = false;
				break;
			}
		}
		if (vide) {
			continue;
		}
		++lignesNonVides;

		bool aExcuse = false;
		bool aPromesse = false;
		bool aJargon = false;

		// Découpage sur tout ce qui n'est ni lettre ni chiffre.
		std::string courant;
		auto traiter = [&](const std::string &brut) {
			if (brut.empty()) {
				return;
			}
			const std::string mot = Minuscules(brut);
			if (L.excuses.count(mot) != 0) {
				aExcuse = true;
			}
			if (L.promesses.count(mot) != 0 || EstAnnee(mot)) {
				aPromesse = true;
			}
			if (L.jargon.count(mot) != 0) {
				aJargon = true;
			}
		};
		for (unsigned char c : ligne) {
			if (EstLettreOuChiffre(c)) {
				courant.push_back(static_cast<char>(c));
			} else {
				traiter(courant);
				courant.clear();
			}
		}
		traiter(courant);

		if (aExcuse) ++excuses;
		if (aPromesse) ++promesses;
		if (aJargon) ++jargons;

		std::printf("%lld", lignesNonVides);
		if (aExcuse) std::printf(" EXCUSE");
		if (aPromesse) std::printf(" PROMESSE");
		if (aJargon) std::printf(" JARGON");
		if (!aExcuse && !aPromesse && !aJargon) {
			std::printf(" OK");
		}
		std::printf("\n");
	}

	const bool tropLong = lignesNonVides > 20;
	const char *longueur = tropLong ? "TROP_LONG" : "OK";

	const bool aucuneFaute = (excuses == 0 && promesses == 0 && jargons == 0);
	const char *verdict = "A_RECRIRE";
	if (lignesNonVides == 0) {
		verdict = "VIDE";
	} else if (aucuneFaute && !tropLong) {
		verdict = "HONNETE";
	}

	std::printf("LIGNES %lld\n", lignesNonVides);
	std::printf("EXCUSES %lld\n", excuses);
	std::printf("PROMESSES %lld\n", promesses);
	std::printf("JARGONS %lld\n", jargons);
	std::printf("LONGUEUR %s\n", longueur);
	std::printf("VERDICT %s\n", verdict);
	return 0;
}
