// test_identite.cpp — exo 7, chapitre 13 : l'identite par defaut
// Verifie, contre la vraie NkView2D du moteur, que la projection ajoutee avec
// la vue par defaut et un viewport plein cadre est l'identite (a 1/1000 px).
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include <cmath>
#include <cstdio>

using namespace nkentseu;
using nkentseu::renderer::NkView2D;

namespace {
// Projection du dorsal logiciel, recopiee telle quelle de l'enonce.
float32 VersPixelX(const float32 m[16], float32 x, float32 y, float32 vx, float32 vw) {
	const float32 nx = m[0] * x + m[4] * y + m[12];
	return vx + (nx + 1.f) * 0.5f * vw;
}
float32 VersPixelY(const float32 m[16], float32 x, float32 y, float32 vy, float32 vh) {
	const float32 ny = m[1] * x + m[5] * y + m[13];
	return vy + (1.f - ny) * 0.5f * vh;
}

bool Mesurer(int width, int height, float32 centreX, float32 centreY, float32 tailleX, float32 tailleY,
             float32 *ecartMax, long long *exacts, long long *total) {
	NkView2D vue;
	vue.center = {centreX, centreY};
	vue.size = {tailleX, tailleY};
	vue.rotation = 0.f;
	float32 m[16] = {0};
	vue.ToProjectionMatrix(m);

	*ecartMax = 0.f;
	*exacts = 0;
	*total = 0;
	for (int y = 0; y <= height; ++y) {
		for (int x = 0; x <= width; ++x) {
			const float32 px = VersPixelX(m, static_cast<float32>(x), static_cast<float32>(y), 0.f,
			                              static_cast<float32>(width));
			const float32 py = VersPixelY(m, static_cast<float32>(x), static_cast<float32>(y), 0.f,
			                              static_cast<float32>(height));
			const float32 ecartX = std::fabs(px - static_cast<float32>(x));
			const float32 ecartY = std::fabs(py - static_cast<float32>(y));
			const float32 ecart = ecartX > ecartY ? ecartX : ecartY;
			if (ecart > *ecartMax) {
				*ecartMax = ecart;
			}
			if (ecart == 0.f) {
				++*exacts;
			}
			++*total;
		}
	}
	return *ecartMax < 0.001f;
}
} // namespace

int main() {
	bool toutOk = true;
	const int tailles[4][2] = {{800, 600}, {1280, 720}, {1920, 1080}, {333, 217}};
	for (const auto &t : tailles) {
		const float32 w = static_cast<float32>(t[0]);
		const float32 h = static_cast<float32>(t[1]);
		float32 ecartMax = 0.f;
		long long exacts = 0;
		long long total = 0;
		const bool ok =
			Mesurer(t[0], t[1], w * 0.5f, h * 0.5f, w, h, &ecartMax, &exacts, &total);
		if (!ok) {
			toutOk = false;
		}
		std::printf("identite %dx%d : ecart max %.9g pixel, %lld exacts sur %lld %s\n", t[0], t[1],
		            static_cast<double>(ecartMax), exacts, total, ok ? "OK" : "ECHEC");
	}

	// Temoin : une vue zoomee x2 doit s'ecarter de plus d'un pixel.
	float32 ecartMax = 0.f;
	long long exacts = 0;
	long long total = 0;
	Mesurer(800, 600, 400.f, 300.f, 400.f, 300.f, &ecartMax, &exacts, &total);
	const bool ok = ecartMax > 1.f;
	if (!ok) {
		toutOk = false;
	}
	std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n", static_cast<double>(ecartMax),
	            ok ? "OK" : "ECHEC");

	if (toutOk) {
		std::printf("TOUS LES TESTS PASSENT\n");
	}
	return toutOk ? 0 : 1;
}
