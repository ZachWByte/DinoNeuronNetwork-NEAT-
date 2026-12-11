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
        else if (obj.ObType == ObstacleType::MOVEBLOCK_Y) {
            Rectangle src = {0, 0, static_cast<float>(Assets::MovingSpike.width),
                static_cast<float>(Assets::MovingSpike.height)};
            Rectangle dest = {obj.position, Config::GROUND_Y - obj.height - obj.position_y,
                      obj.width, obj.height};
            DrawTexturePro(Assets::MovingSpike, src, dest, {0, 0}, 0.f, WHITE);
        }
    }

    void DrawAIStat(int alive, int gen) {
        DrawText(TextFormat("Gen: %d", gen), 520, 20, 20, DARKGRAY);
        DrawText(TextFormat("Alive: %d", alive), 520, 80, 20, DARKGRAY);
        // maybe more stats here drawn???
    }

    const float startX = 800.f;
    const float startY = 20.f;

    const float CIRCLE_RADIUS = 10.f; // this one can change later
    const float DISTANCEX = 10.f;
    const float DISTANCEY = 3.f;
    const float STEP_X = CIRCLE_RADIUS * 2 + DISTANCEX;
    const float STEP_Y = CIRCLE_RADIUS * 2 + DISTANCEY;

    Rectangle dimen = {startX, startY, 300, 120}; 

    const float CENTER_X = dimen.x + dimen.width / 2;
    const float CENTER_Y = dimen.y + dimen.height / 2;

    std::vector<std::vector<int>> GetNeuronPlacing(std::vector<int>& depth) {
        int maxDepth = *(std::max_element(depth.begin(), depth.end()));
        std::vector<std::vector<int>> NeuronPlacing(maxDepth + 1);

        for(int i = 0; i < depth.size(); i++) {
            NeuronPlacing[depth[i]].push_back(i);
        }

        return NeuronPlacing;
    }

    std::vector<Vector2> GetNeuronLocation(std::vector<std::vector<int>>& NeuronPosition, int NodeTotal) {
        std::vector<Vector2> position(NodeTotal);

        float networkWidth = (NeuronPosition.size() - 1) * STEP_X;
        float leftX = CENTER_X - networkWidth / 2;
        for(int d = 0; d < NeuronPosition.size(); d++) {
            float topY = CENTER_Y - (NeuronPosition[d].size() - 1) * STEP_Y / 2;
            for(int c = 0; c < NeuronPosition[d].size(); c++) {
                float x = leftX + d * STEP_X;
                float y = topY + c * STEP_Y;
                position[NeuronPosition[d][c]] = {x,y};
            }
        }
        return position;
    }
    
    // obtain the position of each of the connection
    std::vector<Line> GetConnectionLocation(NEAT::EachNetwork& data, std::vector<Vector2>& NeuronLocation) {
        std::vector<Line> LinesVector;

        for (int i = 0; i < data.ConnectionStorage.size(); i++) {
            NEAT::Connection& c = data.ConnectionStorage[i];
            if (!c.Enabled) continue;

            int from = data.get_index(c.FromNode);
            int to = data.get_index(c.ToNode);

            if (from == -1 || to == -1) continue;

            LinesVector.push_back({NeuronLocation[from], NeuronLocation[to], c.Weight});
        }
        return LinesVector;
    }

    void DrawBestDino(NEAT::EachNetwork& data, std::vector<std::vector<int>>& NeuronShape, 
        std::vector<Vector2>& NeuronPosition,
        std::vector<Line>& Lines) {
        
            // to draw the circle
        for (const Line& l : Lines) {
            // can adjust thickness, colour alter
            DrawLineEx(l.start, l.end, 2.1f, Fade(GREEN, 0.8f));
        }

        for (const Vector2& pos : NeuronPosition) {
            DrawCircleV(pos, CIRCLE_RADIUS, BLACK);
        }
        
    }

    // i need to remember to memoised this...
}