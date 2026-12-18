// =============================================================================
// NkRefHistorique.h — exercice 8, chapitre 15 : les onze tests
//
// Historique d'annulation par instantanés contre le vrai modèle de la planche
// de NkRef. Un instantané est une copie de items et de active (les octets des
// images ne sont pas dans le modèle). Pur : ni texture, ni fenêtre, ni fichier.
//
// Deux piles d'instantanés (passé et futur), profondeur maximale 50.
// Deux Avant d'un même geste non nul n'empilent qu'un instantané ; un nouvel
// instantané vide le futur ; au-delà de la profondeur, on oublie le plus vieux.
// =============================================================================
#pragma once

#include "NkRef/NkRefBoard.h"

namespace nkref {

class NkRefHistorique {
	public:
		struct Instantane {
			nkentseu::NkVector<NkRefItem> items;
			nkentseu::int32 active = -1;
		};

		explicit NkRefHistorique(nkentseu::usize profondeurMax = 50u) : mProfondeur(profondeurMax) {
			if (mProfondeur == 0u) {
				mProfondeur = 1u;
			}
		}

		/// À appeler AVANT de modifier la planche. Capture items et active.
		void Avant(NkRefBoard &planche, nkentseu::int32 geste) {
			// Deux Avant d'un même geste non nul n'empilent qu'un instantané.
			if (geste != 0 && geste == mDernierGeste && !mPasse.empty()) {
				return;
			}
			mDernierGeste = geste;
			Instantane i;
			i.items = planche.items;
			i.active = planche.active;
			mPasse.PushBack(i);
			mFutur.Clear(); // un instantané nouveau vide le futur
			while (mPasse.Size() > mProfondeur) {
				mPasse.Erase(mPasse.Begin()); // on oublie le plus vieux
			}
		}

		/// Le geste en cours se termine.
		void FinDuGeste() { mDernierGeste = 0; }

		bool PeutAnnuler() const { return !mPasse.Empty(); }
		bool PeutRefaire() const { return !mFutur.Empty(); }

		/// Annuler : la valeur courante va dans le futur, la plus récente du passé revient.
		bool Annuler(NkRefBoard &planche) {
			if (mPasse.Empty()) {
				return false;
			}
			Instantane courant;
			courant.items = planche.items;
			courant.active = planche.active;
			mFutur.PushBack(courant);
			const Instantane &i = mPasse.Back();
			planche.items = i.items;
			planche.active = i.active;
			mPasse.PopBack();
			mDernierGeste = 0;
			return true;
		}

		bool Refaire(NkRefBoard &planche) {
			if (mFutur.Empty()) {
				return false;
			}
			Instantane courant;
			courant.items = planche.items;
			courant.active = planche.active;
			mPasse.PushBack(courant);
			const Instantane &i = mFutur.Back();
			planche.items = i.items;
			planche.active = i.active;
			mFutur.PopBack();
			mDernierGeste = 0;
			return true;
		}

		void Vider() {
			mPasse.Clear();
			mFutur.Clear();
			mDernierGeste = 0;
		}

		nkentseu::usize TaillePasse() const { return mPasse.Size(); }
		nkentseu::usize TailleFutur() const { return mFutur.Size(); }

	private:
		nkentseu::NkVector<Instantane> mPasse;
		nkentseu::NkVector<Instantane> mFutur;
		nkentseu::usize mProfondeur = 50u;
		nkentseu::int32 mDernierGeste = 0;
};

} // namespace nkref
