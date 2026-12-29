#include "NKWindow/NKMain.h"
#include "NKWindow/NKWindow.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKEvent/NkKeyboardEvent.h"

using namespace nkentseu;

static void Desactiver(NkWindowConfig &cfg, int droit) {
    switch (droit) {
        case 0: cfg.frame = false; break;
        case 1: cfg.resizable = false; break;
        case 2: cfg.minimizable = false; break;
        case 3: cfg.movable = false; break;
        case 4: cfg.closable = false; break;
        case 5: cfg.maximizable = false; break;
        case 6: cfg.canFullscreen = false; break;
        default: break;
    }
}

static const char *NomDroit(int droit) {
    switch (droit) {
        case 0: return "frame";
        case 1: return "resizable";
        case 2: return "minimizable";
        case 3: return "movable";
        case 4: return "closable";
        case 5: return "maximizable";
        case 6: return "canFullscreen";
        default: return "inconnu";
    }
}

int nkmain(const NkEntryState &state) {
    (void)state;

    for (int droit = 0; droit < 7; ++droit) {
        NkWindowConfig cfg;
        cfg.title = NkString("Droit désactivé : ") + NomDroit(droit) + " (Échap pour continuer)";
        cfg.width = 720;
        cfg.height = 480;
        Desactiver(cfg, droit);

        NkWindow window;
        if (!window.Create(cfg))
            continue;

        while (window.IsOpen()) {
            NkEvent *event = nullptr;
            while ((event = NkEvents().PollEvent()) != nullptr) {
                if (event->GetWindowId() != window.GetId())
                    continue;
                if (event->Is<NkWindowCloseEvent>()) {
                    window.Close();
                } else if (event->Is<NkKeyPressEvent>() &&
                           static_cast<NkKeyPressEvent &>(*event).GetKey() == NkKey::NK_ESCAPE) {
                    window.Close();
                }
            }
        }
    }
    return 0;
}
