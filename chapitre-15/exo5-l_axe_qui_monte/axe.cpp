// axe.cpp — exo 5, chapitre 15 : l'axe qui monte
// Charge zup.dae (Z_UP) et sa copie yup.dae (Y_UP) avec le vrai chargeur
// NkDAELoader, et affiche les sommets rendus par le chargeur.
#include "NKRenderer/Mesh/NkDAELoader.h"
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

namespace {
void ChargerEtAfficher(const char *nom, const char *chemin) {
	NkGLTFMeshData mesh;
	const bool ok = LoadDAE(NkString(chemin), mesh);
	if (!ok) {
		std::printf("%s : REFUSE\n", nom);
		return;
	}
	std::printf("%s : %d sommets\n", nom, static_cast<int>(mesh.vertices.Size()));
	for (std::size_t i = 0; i < mesh.vertices.Size(); ++i) {
		const NkVec3f &p = mesh.vertices[i].pos;
		std::printf("(%.6g, %.6g, %.6g)\n", static_cast<double>(p.x), static_cast<double>(p.y),
		            static_cast<double>(p.z));
	}
}
} // namespace

int main() {
	ChargerEtAfficher("zup.dae", "zup.dae");
	ChargerEtAfficher("yup.dae", "yup.dae");
	return 0;
}
