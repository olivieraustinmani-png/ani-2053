#include "NkRefAutosave.h"
#include <cstdio>

int main() {
    using nkref::NkRefAutosave;
    using nkentseu::NkString;
    int failures = 0;
    auto check = [&](int n, const char* label, bool ok) {
        std::printf("%d. %s %s\n", n, label, ok ? "OK" : "ECHEC");
        if (!ok) ++failures;
    };
    NkRefAutosave a(60.0f);
    bool saved = false;
    for (int i = 0; i < 3600; ++i) saved |= a.Tick(1.0f);
    check(1, "sans modification", !saved);
    NkRefAutosave b(60.0f);
    b.Touch();
    saved = false;
    for (int i = 0; i < 59; ++i) saved |= b.Tick(1.0f);
    check(2, "avant intervalle", !saved);
    check(3, "a intervalle", b.Tick(1.0f));
    b.Saved();
    saved = false;
    for (int i = 0; i < 120; ++i) saved |= b.Tick(1.0f);
    check(4, "apres sauvegarde", !saved);
    b.Touch();
    check(5, "apres attente", b.Tick(1.0f));
    b.Saved();
    b.Touch();
    b.Saved();
    check(6, "annulation attente", !b.Tick(60.0f));
    NkString doc("D:/planches/perso.nkref");
    NkString backup = NkRefAutosave::BackupPath(doc);
    check(7, "chemin distinct", !(backup == doc));
    check(8, "chemin prefixe", backup.StartsWith(doc.CStr()));
    check(9, "sans nom", !NkRefAutosave::BackupPath(NkString()).Empty());
    NkRefAutosave c(60.0f);
    c.Touch();
    for (int i = 0; i < 60; ++i) c.Tick(1.0f);
    c.Saved();
    c.Touch();
    bool early = false;
    for (int i = 0; i < 59; ++i) early |= c.Tick(1.0f);
    check(10, "nouveau delai apres sauvegarde", !early && c.Tick(1.0f));
    if (!failures) std::puts("TOUS LES TESTS PASSENT");
    return failures ? 1 : 0;
}




