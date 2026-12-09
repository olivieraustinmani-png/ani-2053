// =============================================================================
// main.cpp — exercice 3, chapitre 11 : ce qu'on peut annuler
//
// Deux annulations en parallèle :
//   - celle que l'utilisateur ATTEND : une pile de toutes ses opérations ;
//   - celle que l'outil FAIT : il ne sait défaire que le dernier TRAIT.
// On compare les deux à chaque ANNULE, et l'on compte les trahisons : les cas
// où l'outil défait un trait que l'utilisateur ne visait pas.
//
// Entrée : DEPOSE/DEPLACE/SUPPRIME/MIROIR nom, RANGE, TRAIT, EFFACE, ANNULE.
// Sortie : ANNULE k ATTENDU ... OBTENU ... VERDICT ...
//          JUSTES j, RIENS r, TRAHIS t, ANNULABLES a SUR o.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {
	// Une entrée de la pile de l'utilisateur : la ligne telle qu'elle s'écrit,
	// avec TRAIT n pour un trait.
	struct Operation {
		std::string texte;
		bool estTrait = false;
		int numeroTrait = 0;
	};

	bool OperateurAvecNom(const std::string &op) {
		return op == "DEPOSE" || op == "DEPLACE" || op == "SUPPRIME" || op == "MIROIR";
	}
} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::vector<Operation> pileUtilisateur; // toutes les opérations hors ANNULE
	std::vector<int> traitsOutils;          // les traits présents, pour l'outil
	int prochainNumeroTrait = 1;

	long long justes = 0;
	long long riens = 0;
	long long trahis = 0;
	long long annulables = 0; // les TRAIT
	long long operations = 0; // toutes les opérations hors ANNULE
	long long numeroAnnule = 0;

	std::string op;
	while (std::cin >> op) {
		if (OperateurAvecNom(op)) {
			std::string nom;
			std::cin >> nom;
			Operation o;
			o.texte = op + " " + nom;
			pileUtilisateur.push_back(o);
			++operations;
		} else if (op == "RANGE") {
			Operation o;
			o.texte = "RANGE";
			pileUtilisateur.push_back(o);
			++operations;
		} else if (op == "TRAIT") {
			Operation o;
			o.estTrait = true;
			o.numeroTrait = prochainNumeroTrait;
			o.texte = "TRAIT " + std::to_string(prochainNumeroTrait);
			++prochainNumeroTrait;
			pileUtilisateur.push_back(o);
			traitsOutils.push_back(o.numeroTrait);
			++operations;
			++annulables;
		} else if (op == "EFFACE") {
			Operation o;
			o.texte = "EFFACE";
			pileUtilisateur.push_back(o);
			traitsOutils.clear(); // l'outil perd tous ses traits
			++operations;
		} else if (op == "ANNULE") {
			++numeroAnnule;

			// Ce que l'utilisateur attend.
			std::string attendu;
			if (pileUtilisateur.empty()) {
				attendu = "AUCUNE";
			} else {
				attendu = pileUtilisateur.back().texte;
				pileUtilisateur.pop_back();
			}

			// Ce que l'outil fait : retirer le dernier trait de sa liste.
			std::string obtenu;
			int traitDefait = 0;
			if (traitsOutils.empty()) {
				obtenu = "RIEN";
			} else {
				traitDefait = traitsOutils.back();
				traitsOutils.pop_back();
				obtenu = "TRAIT " + std::to_string(traitDefait);
			}

			// Le verdict.
			const char *verdict = nullptr;
			if (obtenu == "RIEN") {
				if (attendu == "AUCUNE") {
					verdict = "JUSTE";
					++justes;
				} else {
					verdict = "RIEN";
					++riens;
				}
			} else if (obtenu == attendu) {
				verdict = "JUSTE";
				++justes;
			} else {
				verdict = "TRAHI";
				++trahis;
			}

			std::printf("ANNULE %lld ATTENDU %s OBTENU %s %s\n", numeroAnnule, attendu.c_str(), obtenu.c_str(),
						verdict);
		}
	}

	std::printf("JUSTES %lld\n", justes);
	std::printf("RIENS %lld\n", riens);
	std::printf("TRAHIS %lld\n", trahis);
	std::printf("ANNULABLES %lld SUR %lld\n", annulables, operations);
	return 0;
}
