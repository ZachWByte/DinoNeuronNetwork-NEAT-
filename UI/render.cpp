#include "UI.hpp"

// ====== Rendering Stuff ===== //
namespace Render {
    void DrawGround() {
        DrawLine(0, Config::GROUND_Y, SCREEN_WIDTH, Config::GROUND_Y, GRAY);
    }

    void DrawDino(const Dino& d, Color c) {
        Texture2D tex = d.ducking ? Assets::DuckDino : Assets::NormalDino;
        
        float scale = 1.0f;
        
        float drawW = tex.width * scale;
        float drawH = tex.height * scale;
        Rectangle source = {0, 0, static_cast<float>(tex.width), static_cast<float>(tex.height)};
        Rectangle destination = {
            roundf(d.x + (d.Dino_width - drawW) / 2.0f), roundf(d.y + d.Dino_height - drawH), drawW, drawH
        };
        DrawTexturePro(tex, source, destination, {0,0}, 0.f, c);
    }

    void DrawObstacle(const Obstacle& obj, Color c) {
        if (obj.ObType == ObstacleType::SPIKE) {
            Rectangle src = {0, 0, static_cast<float>(Assets::GroundSpike.width), static_cast<float>(Assets::GroundSpike.height)};
            Rectangle dest = {obj.position, Config::GROUND_Y - obj.height, obj.width, obj.height};
            DrawTexturePro(Assets::GroundSpike, src, dest, {0,0}, 0.f, WHITE);

            //DrawRectangle(obj.position, Config::GROUND_Y - obj.height, obj.width, obj.height, RED);
        }
        else if (obj.ObType == ObstacleType::FLOAT) {
            Rectangle src = {0, 0, static_cast<float>(Assets::HighSpike.width), static_cast<float>(Assets::HighSpike.height)};
            Rectangle dest = {obj.position, Config::GROUND_Y - obj.height - obj.position_y, obj.width, obj.height};
            DrawTexturePro(Assets::HighSpike, src, dest, {0,0}, 0.f, WHITE);
            //DrawRectangle(obj.position, Config::GROUND_Y - obj.height - obj.position_y, obj.width, obj.height, BLUE);
        }
        
    }

    void DrawAIStat(int alive, int gen) {
        DrawText(TextFormat("Gen: %d", gen), 520, 20, 20, DARKGRAY);
        DrawText(TextFormat("Alive: %d", alive), 520, 80, 20, DARKGRAY);
        // maybe more stats here drawn???
    }

    void DrawBestDino(const NEAT::EachNetwork& data) {

        
        const float startX = 800.f;
        const float startY = 20.f;

        const float CIRCLE_RADIUS = 6.f; // this one can change later
        const float DISTANCE = 3.f;

        // get teh value
        std::vector<int> val = data.GetDepth();

        Rectangle dimen = {startX, startY, 300, 120};

        // draw the inputs here:
        for (const NEAT::Node& n : data.NodeStorage ) {
            
        }


        DrawRectangleRec(dimen, BLUE);

        std::string text = "";
        for(const NEAT::Connection& conn : data.ConnectionStorage) {
            text.append(std::to_string(conn.FromNode));
            text.append(std::to_string(conn.ToNode));
        }
        for(const NEAT::Node& nod : data.NodeStorage) {
            text.append(std::to_string(nod.id));
        }

    }

    // i need to remember to memoised this...
}