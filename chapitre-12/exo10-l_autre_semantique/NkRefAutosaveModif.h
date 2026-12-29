#pragma once
#include "NKContainers/String/NkString.h"
#include "NKCore/NkTypes.h"

namespace nkref {
class NkRefAutosaveModif {
public:
    explicit NkRefAutosaveModif(nkentseu::float32 interval) : mInterval(interval) {}
    void Touch() { mDirty = true; mElapsed = 0.0f; }
    bool Tick(nkentseu::float32 dt) {
        if (dt > 0.0f) mElapsed += dt;
        return mDirty && mElapsed >= mInterval;
    }
    void Saved() { mDirty = false; mElapsed = 0.0f; }
    static nkentseu::NkString BackupPath(const nkentseu::NkString& doc) {
        return doc.Empty() ? nkentseu::NkString("planche-sans-nom.nkref.auto") : doc + ".auto";
    }
private:
    nkentseu::float32 mInterval;
    nkentseu::float32 mElapsed = 0.0f;
    bool mDirty = false;
};
}

