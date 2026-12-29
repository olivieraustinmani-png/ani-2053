#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"
#include <cstdio>

template<class T> bool distingue() {
    T a(60.0f);
    for (int i=0;i<600;i++) a.Tick(1.0f);
    a.Touch();
    return a.Tick(1.0f);
}
template<class T> int secours() {
    T a(60.0f);
    for (int i=1;i<=3600;i++) {
        if (i==150) a.Touch();
        if (a.Tick(1.0f)) {
            a.Saved();
            if (i>=150) return i;
        }
    }
    return -1;
}
int main() {
    using nkref::NkRefAutosave;
    using nkref::NkRefAutosaveModif;
    bool save=distingue<NkRefAutosave>();
    bool change=distingue<NkRefAutosaveModif>();
    std::printf("distingue : sauvegarde %s, modification %s\n",save?"OK":"ECHEC",change?"OK":"ECHEC");
    int s=secours<NkRefAutosave>(),m=secours<NkRefAutosaveModif>();
    std::printf("depuis la sauvegarde : touche 150, secours %d, fenetre %d, avant le depart : %s\n",s,s-150,s<=170?"oui":"non");
    std::printf("depuis la modification : touche 150, secours %d, fenetre %d, avant le depart : %s\n",m,m-150,m<=170?"oui":"non");
}
