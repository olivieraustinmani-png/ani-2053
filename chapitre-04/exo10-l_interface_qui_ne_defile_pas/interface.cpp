#include "NKWindow/NKMain.h"
#include "NKWindow/NKWindow.h"
#include "NKEvent/NkEventSystem.h"
#include "NKEvent/NkWindowEvent.h"
#include "NKCanvas/Core/NkContextDesc.h"
#include "NKCanvas/Core/NkGraphicsApi.h"
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"
#include "NKCanvas/Renderer/Targets/NkRenderWindow.h"
#include "NKCanvas/Renderer/Shapes/NkRectangleShape.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include <chrono>
#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

int nkmain(const NkEntryState &state) {
    bool reset = true;
    for (nkentseu::uint32 i = 0; i < state.args.Size(); ++i) {
        if (state.args[i] == "--sans-reset") reset = false;
    }

    NkWindowConfig cfg;
    cfg.title = reset ? "Interface avec ResetView" : "Interface sans ResetView";
    cfg.width = 800;
    cfg.height = 600;
    NkWindow window(cfg);
    if (!window.IsValid()) return -1;

    NkContextDesc desc;
    desc.api = NkGraphicsApi::NK_GFX_API_AUTO;
    NkRenderWindow target(window, desc);
    if (!target.IsValid()) return -1;

    renderer::NkFont font;
    const bool hasFont = font.LoadFromFile(*target.GetRenderer(), "Resources/Fonts/Roboto-Regular.ttf");
    NkView2D view;
    view.size = {800.f, 600.f};

    using Clock = std::chrono::steady_clock;
    const auto start = Clock::now();
    int lastSecond = -1;
    while (window.IsOpen()) {
        NkEvent *event = nullptr;
        while ((event = NkEvents().PollEvent()) != nullptr) {
            if (event->Is<NkWindowCloseEvent>()) window.Close();
        }
        if (!window.IsOpen()) break;

        const float elapsed = std::chrono::duration<float>(Clock::now() - start).count();
        view.center = {400.f + 200.f * elapsed, 300.f};
        target.SetView(view);
        target.Clear(NkColor2D{24, 28, 36, 255});

        for (int i = 0; i < 16; ++i) {
            NkRectangleShape square({70.f, 70.f});
            square.SetPosition({80.f + i * 180.f, 220.f});
            square.SetFillColor(NkColor2D{70, 130, 210, 255});
            target.Draw(square);
        }

        if (reset) target.ResetView();
        else {
            // target.ResetView(); // version fautive : la vue du monde reste active
        }

        NkRectangleShape bar({800.f, 72.f});
        bar.SetPosition({0.f, 0.f});
        bar.SetFillColor(NkColor2D{35, 38, 46, 255});
        target.Draw(bar);
        if (hasFont) {
            NkText label(font, reset ? "Document* | Barre d'interface fixe" : "Document* | Barre sans reset", 22);
            label.SetPosition({18.f, 44.f});
            label.SetFillColor(NkColor2D{245, 245, 245, 255});
            target.Draw(label);
        }
        target.Display();

        const int second = static_cast<int>(elapsed);
        if (second != lastSecond && second >= 1 && second <= 3) {
            const float centerX = 400.f + 200.f * static_cast<float>(second);
            const float barX = reset ? 0.f : 400.f - centerX;
            std::printf("reset : %s, centre_x : %.0f, barre_x : %.0f\n",
                        reset ? "oui" : "non", centerX, barX);
            lastSecond = second;
        }
    }
    return 0;
}


