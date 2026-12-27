// petit_graphe.cpp — exo 4, chapitre 16 : le plus petit graphe qui s'exécute
// Construit, avec le vrai coeur de graphe NKGraph, un graphe : un evenement,
// une addition, un affichage. Execute son plan ; la boucle est la notre.
#include "NKGraph/NkGraphDocument.h"
#include <cstdio>
#include <cstring>

using namespace nkentseu;
using namespace nkentseu::graph;

namespace {
// Type d'un noeud de l'etape : son nom de type ("addition", "afficher", ...).
const char *TypeNoeud(const NkGraphDocument &doc, const NkEvalStep &st) {
	const NkNode *n = doc.GraphAt(st.graph).Find(st.node);
	return n ? n->type.CStr() : "";
}

// Valeur par defaut d'une entree d'un noeud, ou 0 si elle n'en a pas.
float32 Defaut(const NkGraphDocument &doc, const NkEvalStep &st, uint32 prise) {
	const NkNode *n = doc.GraphAt(st.graph).Find(st.node);
	if (!n || prise >= n->sockets.Size()) {
		return 0.f;
	}
	const NkSocket &s = n->sockets[prise];
	const NkGraphValue &v = s.defaultValue;
	if (v.numbers.Size() > 0) {
		return v.numbers[0];
	}
	return 0.f;
}
} // namespace

int main() {
	NkGraphDocument doc;
	const uint32 g = doc.AddGraph("main");
	doc.SetRoot(g);
	NkNodeGraph &graph = doc.GraphAt(g);

	const NkTypeId reel = graph.RegisterType("reel");
	const NkTypeId texte = graph.RegisterType("texte");

	// Evenement : une sortie d'execution "apres".
	const NkNodeId evenement = graph.AddNode("evenement", "Evenement");
	graph.AddSocket(evenement, "apres", reel, NkSocketDir::Output, NkSocketFamily::Exec);

	// Addition : A et B (reel, defaut 2 et 3), sortie resultat (reel).
	const NkNodeId addition = graph.AddNode("addition", "Addition");
	graph.AddSocket(addition, "A", reel, NkSocketDir::Input);
	graph.AddSocket(addition, "B", reel, NkSocketDir::Input);
	graph.AddSocket(addition, "resultat", reel, NkSocketDir::Output);
	graph.SetSocketDefault(addition, "A", NkSocketDir::Input, NkValueReal(reel, 2.f));
	graph.SetSocketDefault(addition, "B", NkSocketDir::Input, NkValueReal(reel, 3.f));

	// Affichage : une entree d'execution "avant" et une entree "texte" de type texte.
	const NkNodeId afficher = graph.AddNode("afficher", "Afficher");
	graph.AddSocket(afficher, "avant", reel, NkSocketDir::Input, NkSocketFamily::Exec);
	graph.AddSocket(afficher, "texte", texte, NkSocketDir::Input);

	// Les liens : apres -> avant, resultat -> texte.
	graph.AllowConversion(reel, texte); // conversion dirigee : un reel peut alimenter une entree texte
	const NkLinkError l1 = graph.Connect(evenement, "apres", afficher, "avant");
	const NkLinkError l2 = graph.Connect(addition, "resultat", afficher, "texte");

	NkEvalPlan plan;
	const NkPlanError pe = doc.BuildPlan(plan);
	std::printf("liens : %s %s ; plan : %s ; etapes : %u\n", NkLinkErrorName(l1), NkLinkErrorName(l2),
	            NkPlanErrorName(pe), plan.Size());

	// La boucle : les etapes dans l'ordre. Une entree prend la valeur de l'etape
	// qui la produit ; si elle est libre, sa valeur par defaut, sinon 0.
	NkVector<float32> valeurs;
	valeurs.Resize(plan.steps.Size());
	float32 x = 0.f;
	for (uint32 i = 0; i < plan.Size(); ++i) {
		const NkEvalStep &st = plan.steps[i];
		const char *type = TypeNoeud(doc, st);
		float32 somme = 0.f;
		for (uint32 k = 0; k < st.inputs.Size(); ++k) {
			const NkEvalInput &in = st.inputs[k];
			float32 v = 0.f;
			if (in.srcStep != NK_EVAL_NO_SOURCE) {
				v = valeurs[in.srcStep];
			} else {
				v = Defaut(doc, st, static_cast<uint32>(in.dstSocket));
			}
			somme += v;
		}
		valeurs[i] = somme;
		if (std::strcmp(type, "afficher") == 0) {
			x = somme; // ce qui arrive a l'affichage
		}
	}

	// Le noeud addition seul, avec ses deux valeurs par defaut.
	float32 y = 2.f + 3.f;

	std::printf("par le graphe : %.6g\n", static_cast<double>(x));
	std::printf("le noeud seul : %.6g\n", static_cast<double>(y));
	return 0;
}
