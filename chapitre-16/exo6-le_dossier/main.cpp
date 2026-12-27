// =============================================================================
// main.cpp — exercice 6, chapitre 16 : le dossier
//
// Contrôle un dossier de livraison : les six éléments qu'un artiste doit y
// trouver, et les fichiers de code source qui n'ont rien à y faire.
//
// Entrée : n ; n lignes « chemin lignes » ; m ; m lignes « chemin » (besoins).
// Sortie : PROGRAMME, BESOINS, EXEMPLE, MODE_D_EMPLOI, MANQUES, CONTACT,
//          SOURCES, A_RETIRER, VERDICT.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

std::string Minuscules(std::string s) {
	for (char &c : s) {
		if (c >= 'A' && c <= 'Z') {
			c = static_cast<char>(c - 'A' + 'a');
		}
	}
	return s;
}

bool Contient(std::string s, const char *mot) {
	return Minuscules(s).find(mot) != std::string::npos;
}

bool FiniPar(const std::string &s, const std::string &suffixe) {
	return s.size() >= suffixe.size() &&
	       s.compare(s.size() - suffixe.size(), suffixe.size(), suffixe) == 0;
}

bool EstSource(const std::string &chemin) {
	// Extension .cpp, .h, .hpp, .inl.
	if (FiniPar(chemin, ".cpp") || FiniPar(chemin, ".h") || FiniPar(chemin, ".hpp") ||
	    FiniPar(chemin, ".inl")) {
		return true;
	}
	// Ou rangé sous un dossier nommé src, à n'importe quelle profondeur.
	std::size_t i = 0;
	while ((i = chemin.find('/', i)) != std::string::npos) {
		const std::string morceau = chemin.substr(0, i);
		const std::size_t barre = morceau.rfind('/');
		const std::string dossier = (barre == std::string::npos) ? morceau : morceau.substr(barre + 1);
		if (dossier == "src") {
			return true;
		}
		++i;
	}
	return false;
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	long long n = 0;
	if (!(std::cin >> n) || n < 0) {
		n = 0;
	}
	std::vector<std::string> chemins(static_cast<std::size_t>(n < 0 ? 0 : n));
	std::vector<long long> lignes(static_cast<std::size_t>(n < 0 ? 0 : n));
	for (long long i = 0; i < n; ++i) {
		std::cin >> chemins[static_cast<std::size_t>(i)] >> lignes[static_cast<std::size_t>(i)];
		if (lignes[static_cast<std::size_t>(i)] < 0) {
			lignes[static_cast<std::size_t>(i)] = 0;
		}
	}

	long long m = 0;
	if (!(std::cin >> m) || m < 0) {
		m = 0;
	}
	std::vector<std::string> besoins(static_cast<std::size_t>(m < 0 ? 0 : m));
	for (long long i = 0; i < m; ++i) {
		std::cin >> besoins[static_cast<std::size_t>(i)];
	}

	std::unordered_set<std::string> presents(chemins.begin(), chemins.end());

	// Le programme : premier .exe à la racine (sans /).
	std::string programme;
	for (long long i = 0; i < n; ++i) {
		const std::string &c = chemins[static_cast<std::size_t>(i)];
		if (c.find('/') == std::string::npos && FiniPar(c, ".exe")) {
			programme = c;
			break;
		}
	}

	std::string etatProgramme = "MANQUE";
	if (!programme.empty()) {
		const bool douteux = (programme == "a.exe") || Contient(programme, "debug");
		etatProgramme = douteux ? "DOUTEUX" : "OK";
	}

	// Les besoins.
	std::vector<std::string> absents;
	for (const std::string &b : besoins) {
		if (presents.find(b) == presents.end()) {
			absents.push_back(b);
		}
	}
	const bool besoinsOk = absents.empty();

	// L'exemple : au moins un fichier sous exemples/, sous un nom non vide.
	bool exemple = false;
	for (long long i = 0; i < n && !exemple; ++i) {
		const std::string &c = chemins[static_cast<std::size_t>(i)];
		if (c.rfind("exemples/", 0) == 0 && c.size() > std::string("exemples/").size()) {
			exemple = true;
		}
	}

	// Le mode d'emploi : LISEZMOI.txt à la racine, un titre et dix lignes, onze au plus.
	std::string mode = "MANQUE";
	for (long long i = 0; i < n; ++i) {
		if (chemins[static_cast<std::size_t>(i)] == "LISEZMOI.txt") {
			const long long l = lignes[static_cast<std::size_t>(i)];
			if (l == 0) {
				mode = "MANQUE";
			} else if (l > 11) {
				mode = "TROP_LONG";
			} else {
				mode = "OK";
			}
			break;
		}
	}

	// MANQUES.txt et CONTACT.txt à la racine, d'au moins une ligne.
	auto presentAvecLignes = [&](const std::string &nom) -> bool {
		for (long long i = 0; i < n; ++i) {
			if (chemins[static_cast<std::size_t>(i)] == nom &&
			    lignes[static_cast<std::size_t>(i)] > 0) {
				return true;
			}
		}
		return false;
	};
	const char *manques = presentAvecLignes("MANQUES.txt") ? "OK" : "MANQUE";
	const char *contact = presentAvecLignes("CONTACT.txt") ? "OK" : "MANQUE";

	// Les sources.
	std::vector<std::string> aRetirer;
	for (long long i = 0; i < n; ++i) {
		if (EstSource(chemins[static_cast<std::size_t>(i)])) {
			aRetirer.push_back(chemins[static_cast<std::size_t>(i)]);
		}
	}

	std::printf("PROGRAMME %s", etatProgramme.c_str());
	if (etatProgramme != "MANQUE") {
		std::printf(" %s", programme.c_str());
	}
	std::printf("\n");
	if (besoinsOk) {
		std::printf("BESOINS OK\n");
	} else {
		std::printf("BESOINS MANQUE");
		for (const std::string &a : absents) {
			std::printf(" %s", a.c_str());
		}
		std::printf("\n");
	}
	std::printf("EXEMPLE %s\n", exemple ? "OK" : "MANQUE");
	std::printf("MODE_D_EMPLOI %s\n", mode.c_str());
	std::printf("MANQUES %s\n", manques);
	std::printf("CONTACT %s\n", contact);
	std::printf("SOURCES %zu\n", aRetirer.size());
	std::printf("A_RETIRER");
	for (const std::string &s : aRetirer) {
		std::printf(" %s", s.c_str());
	}
	if (aRetirer.empty()) {
		std::printf(" AUCUN");
	}
	std::printf("\n");

	const bool livrable = (etatProgramme == "OK") && besoinsOk && exemple && (mode == "OK") &&
	                      (std::string(manques) == "OK") && (std::string(contact) == "OK") &&
	                      aRetirer.empty();
	std::printf("VERDICT %s\n", livrable ? "LIVRABLE" : "A_REPRENDRE");
	return 0;
}
