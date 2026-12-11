#include "assets.hpp"

namespace Assets {
    void LoadText() {
        NormalDino = LoadTexture("assets/DinoStand.png");
        DuckDino = LoadTexture("assets/DinoDuck.png");
        GroundSpike = LoadTexture("assets/Cactus.png");
        HighSpike = LoadTexture("assets/SawBlade.png");
        MovingSpike = LoadTexture("assets/Moving.png");

        SetTextureFilter(NormalDino, TEXTURE_FILTER_POINT);
        SetTextureFilter(DuckDino, TEXTURE_FILTER_POINT);
        SetTextureFilter(GroundSpike, TEXTURE_FILTER_POINT);
        SetTextureFilter(HighSpike, TEXTURE_FILTER_POINT);
        SetTextureFilter(MovingSpike, TEXTURE_FILTER_POINT);
    }

    void UnloadText() {
        UnloadTexture(NormalDino);
        UnloadTexture(DuckDino);
        UnloadTexture(GroundSpike);
        UnloadTexture(HighSpike);
        UnloadTexture(MovingSpike);
    }
}