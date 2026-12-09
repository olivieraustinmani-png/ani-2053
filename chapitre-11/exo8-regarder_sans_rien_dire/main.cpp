// =============================================================================
// main.cpp — exercice 8, chapitre 11 : regarder sans rien dire
//
// Confronte les contournements observés pendant une séance de 20 minutes à ce
// que la personne dit ensuite. Ce qu'elle fait est une mesure ; ce qu'elle dit
// est un symptôme.
//
// Entrée : OBSERVE n (+n lignes mm:ss nom), puis DIT m (+m noms).
// Sortie : nom fois DIT|NON_DIT (triés), puis NON_DITS, PART_NON_DITE,
//          DIT_SANS_VU, HORS_SEANCE.
//
// Compilation : clang++ -std=c++17 -Wall main.cpp -o programme
// =============================================================================
#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

struct Observation {
	std::string nom;
	long long instant = 0;
	std::size_t ordre = 0;
};

// "mm:ss" -> secondes. Rend false si mal formé.
bool VersSecondes(const std::string &mmss, long long &secondes) {
	const std::size_t dp = mmss.find(':');
	if (dp == std::string::npos) {
		return false;
	}
	try {
		const long long minutes = std::stoll(mmss.substr(0, dp));
		const long long sec = std::stoll(mmss.substr(dp + 1));
		secondes = minutes * 60 + sec;
		return true;
	} catch (...) {
		return false;
	}
}

} // namespace

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);

	std::string mot;
	long long n = 0;
	std::cin >> mot >> n; // OBSERVE n
	if (n < 0) {
		n = 0;
	}

	long long horsSeance = 0;
	std::vector<Observation> dansSeance;
	std::unordered_map<std::string, long long> premierInstant;
	for (long long i = 0; i < n; ++i) {
		std::string mmss;
		std::string nom;
		std::cin >> mmss >> nom;
		long long instant = 0;
		if (!VersSecondes(mmss, instant)) {
			++horsSeance;
			continue;
		}
		if (instant > 1200) { // après 20:00 (une observation à 20:00 pile compte)
			++horsSeance;
			continue;
		}
		dansSeance.push_back(Observation{nom, instant, static_cast<std::size_t>(dansSeance.size())});
		const auto it = premierInstant.find(nom);
		if (it == premierInstant.end() || instant < it->second) {
			premierInstant[nom] = instant; // la plus PETITE observation, pas la première lue
		}
	}

	long long m = 0;
	std::cin >> mot >> m; // DIT m
	if (m < 0) {
		m = 0;
	}
	std::vector<std::string> cites;
	std::unordered_set<std::string> citesEnsemble;
	for (long long i = 0; i < m; ++i) {
		std::string nom;
		std::cin >> nom;
		cites.push_back(nom);
		citesEnsemble.insert(nom);
	}

	// Regroupement par nom, en gardant l'ordre de première apparition.
	std::vector<std::string> ordreNoms;
	std::unordered_map<std::string, long long> fois;
	for (const Observation &o : dansSeance) {
		if (fois.find(o.nom) == fois.end()) {
			ordreNoms.push_back(o.nom);
			fois[o.nom] = 0;
		}
		++fois[o.nom];
	}

	std::vector<std::string> tries = ordreNoms;
	std::stable_sort(tries.begin(), tries.end(), [&](const std::string &a, const std::string &b) {
		if (fois[a] != fois[b]) {
			return fois[a] > fois[b]; // fois décroissant
		}
		if (premierInstant[a] != premierInstant[b]) {
			return premierInstant[a] < premierInstant[b]; // observé le plus tôt d'abord
		}
		return false; // stable_sort garde l'ordre d'entrée
	});

	long long nonDits = 0;
	long long foisNonDites = 0;
	long long foisTotal = 0;
	for (const std::string &nom : tries) {
		const bool dit = citesEnsemble.count(nom) != 0;
		std::printf("%s %lld %s\n", nom.c_str(), fois[nom], dit ? "DIT" : "NON_DIT");
		if (!dit) {
			++nonDits;
			foisNonDites += fois[nom];
		}
		foisTotal += fois[nom];
	}

	long long part = 0;
	if (foisTotal > 0) {
		part = (100LL * foisNonDites) / foisTotal;
	}

	std::printf("NON_DITS %lld\n", nonDits);
	std::printf("PART_NON_DITE %lld\n", part);
	std::printf("DIT_SANS_VU");
	bool aucunSansVu = true;
	for (const std::string &nom : cites) {
		if (premierInstant.find(nom) == premierInstant.end()) {
			std::printf(" %s", nom.c_str());
			aucunSansVu = false;
		}
	}
	if (aucunSansVu) {
		std::printf(" AUCUN");
	}
	std::printf("\n");
	std::printf("HORS_SEANCE %lld\n", horsSeance);
	return 0;
}
