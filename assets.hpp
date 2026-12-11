#pragma once
#include "raylib.h"

namespace Assets {
    inline Texture2D NormalDino{};
    inline Texture2D DuckDino{};

    inline Texture2D GroundSpike{};
    inline Texture2D HighSpike{};

    inline Texture2D MovingSpike{};

    void LoadText();
    void UnloadText();
}