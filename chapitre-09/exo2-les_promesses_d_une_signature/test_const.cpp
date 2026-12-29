#include "NkRef/NkRefView.h"

int main() {
    const nkref::NkRefView vue{};
    const nkentseu::math::NkVec2f taille{800.0f, 600.0f};
    const auto monde = vue.PixelToWorld({400.0f, 300.0f}, taille);
    const auto pas = vue.GridSpacing(20.0f);
    // vue.PanByPixels(1.0f, 0.0f); // Refuse : la méthode modifie le centre.
    return (monde.x == vue.center.x && pas > 0.0f) ? 0 : 1;
}
