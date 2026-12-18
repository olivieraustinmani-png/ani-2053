// test_historique.cpp — exo 8, chapitre 15 : les onze tests
// Onze vérifications de NkRefHistorique contre le vrai modèle NkRefBoard,
// sans fenêtre ni image. Chaque ligne finit par OK ou ECHEC.
#include "NkRefHistorique.h"
#include <cstdio>

using namespace nkref;
using namespace nkentseu;

namespace {

int gEchecs = 0;

void Ligne(int n, const char *nom, bool ok) {
	std::printf("%d %s %s\n", n, nom, ok ? "OK" : "ECHEC");
	if (!ok) {
		++gEchecs;
	}
}

// Une planche de n éléments : juste le modèle (items), pas d'octets d'image.
void Remplir(NkRefBoard &b, int n) {
	for (int i = 0; i < n; ++i) {
		b.AddItem(math::NkVec2f{static_cast<float32>(i * 10), 0.f}, 100u, 80u, NkString(""));
	}
}

} // namespace

int main() {
	// 1. Rien à annuler au départ.
	{
		NkRefBoard b;
		NkRefHistorique h;
		Ligne(1, "rien_a_annuler_au_depart", !h.PeutAnnuler() && !h.PeutRefaire());
	}
	// 2. Une suppression s'empile (et s'applique).
	{
		NkRefBoard b;
		Remplir(b, 3);
		NkRefHistorique h;
		h.Avant(b, 0);
		b.Select(0, false);
		NkVector<int32> enleves;
		b.RemoveSelected(enleves);
		Ligne(2, "suppression_empilee", h.PeutAnnuler() && b.items.Size() == 2);
	}
	// 3. Son annulation remet l'état.
	{
		NkRefBoard b;
		Remplir(b, 3);
		NkRefHistorique h;
		h.Avant(b, 0);
		b.items.PopBack();
		const bool ok = h.Annuler(b) && b.items.Size() == 3;
		Ligne(3, "annulation_la_ressuscite", ok);
	}
	// 4. Refaire redonne l'état supprimé.
	{
		NkRefBoard b;
		Remplir(b, 3);
		NkRefHistorique h;
		h.Avant(b, 0);
		b.items.PopBack();
		h.Annuler(b);
		const bool ok = h.Refaire(b) && b.items.Size() == 2;
		Ligne(4, "refaire_le_supprime", ok);
	}
	// 5. Un futur existe après une annulation.
	{
		NkRefBoard b;
		Remplir(b, 2);
		NkRefHistorique h;
		h.Avant(b, 0);
		b.items.PopBack();
		h.Annuler(b);
		Ligne(5, "futur_apres_annulation", h.PeutRefaire());
	}
	// 6. Une action nouvelle efface le futur.
	{
		NkRefBoard b;
		Remplir(b, 2);
		NkRefHistorique h;
		h.Avant(b, 0);
		b.items.PopBack();
		h.Annuler(b);
		h.Avant(b, 0); // action nouvelle
		b.items.PopBack();
		Ligne(6, "action_nouvelle_efface_le_futur", !h.PeutRefaire());
	}
	// 7. Un glisser de cent pas tient en une seule annulation.
	{
		NkRefBoard b;
		Remplir(b, 1);
		NkRefHistorique h;
		for (int pas = 0; pas < 100; ++pas) {
			h.Avant(b, 7); // même geste non nul : fusionné
			b.items[0].pos.x += 1.f;
		}
		h.FinDuGeste();
		const bool ok = h.TaillePasse() == 1 && h.Annuler(b);
		Ligne(7, "glisser_100_pas_une_annulation", ok);
	}
	// 8. La position de départ est rendue.
	{
		NkRefBoard b;
		Remplir(b, 1);
		const float32 depart = b.items[0].pos.x;
		NkRefHistorique h;
		for (int pas = 0; pas < 100; ++pas) {
			h.Avant(b, 7);
			b.items[0].pos.x += 1.f;
		}
		h.FinDuGeste();
		h.Annuler(b);
		Ligne(8, "position_de_depart_rendue", b.items[0].pos.x == depart);
	}
	// 9. Deux gestes en deux annulations.
	{
		NkRefBoard b;
		Remplir(b, 1);
		NkRefHistorique h;
		h.Avant(b, 1);
		b.items[0].pos.x = 10.f;
		h.FinDuGeste();
		h.Avant(b, 2);
		b.items[0].pos.x = 20.f;
		h.FinDuGeste();
		const bool ok = h.Annuler(b) && b.items[0].pos.x == 10.f && h.Annuler(b) && b.items[0].pos.x == 0.f;
		Ligne(9, "deux_gestes_deux_annulations", ok);
	}
	// 10. La pile est bornée : au-delà de la profondeur, on oublie le plus vieux.
	{
		NkRefBoard b;
		Remplir(b, 1);
		NkRefHistorique h(3u);
		for (int i = 1; i <= 5; ++i) {
			h.Avant(b, 0);
			b.items[0].pos.x = static_cast<float32>(i);
			h.FinDuGeste();
		}
		Ligne(10, "pile_bornee_3", h.TaillePasse() == 3u);
	}
	// 11. Annuler puis refaire redonne exactement l'état.
	{
		NkRefBoard b;
		Remplir(b, 4);
		b.active = 1;
		NkRefHistorique h;
		h.Avant(b, 0);
		b.items.PopBack();
		b.active = 2;
		h.Annuler(b);
		h.Refaire(b);
		const bool ok = (b.items.Size() == 3) && (b.active == 2);
		Ligne(11, "annuler_puis_refaire_etat_exact", ok);
	}

	if (gEchecs == 0) {
		std::printf("TOUS LES TESTS PASSENT\n");
	}
	return gEchecs == 0 ? 0 : 1;
}
