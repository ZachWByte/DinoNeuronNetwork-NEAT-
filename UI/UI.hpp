#pragma once
#include "../game.hpp"
#include "../assets.hpp"
#include "widgets.hpp"
#include "../learn.hpp"
#include <optional>

enum class Mode {MAIN_MENU, PLAYER, AI_SETUP, AI_WATCH, SETTINGS, DEATH};
namespace Render {
    struct Line;
}

// Player Mode (Mode::PLAYER)
struct PlayerUI {
    // this will consists of the game, and other player UI like main_menu
    // this is indepdent from where AI will train under
    Game MainGame;

    // this update in the PlayerUI will call the drawing or else it would not call
    bool _update();
    void _draw();

    bool death = false; // this keep tracks of the dead
};


// AI Watch
struct AIWatch {
    Game AIGame;

    NEAT::Population Brain;

    std::optional<NEAT::EachNetwork> BestNetwork;
    std::vector<std::vector<int>> Memo_NN_structure;
    std::vector<Vector2> Memo_NN_location; // this store each location to reduce calcualtion
    std::vector<Render::Line> Memo_NN_Connections;
    float HighestScorePrevious = 0.f;
    float HighestScoreAllTime = 0.f;

    int population;
    int generations;
    int current_gen = 0;
    int alive; // this is for the particular generation
    
    AIWatch(int pop, int gen);

    bool _update();
    void _draw();
};

struct MainMenu {
    Mode* current_mode = nullptr;

    WI::Button AIButton{{225, 100, 150, 45}, "Neural Network", WHITE, GRAY, DARKGRAY};
    WI::Button SettingsButton{{225, 170, 150, 45}, "Settings", WHITE, GRAY, DARKGRAY};

    WI::Button HomeButton{{50, 350, 200, 30}, "Back", WHITE, GRAY, DARKGRAY};

    void _draw();
    void _drawDeath(float score);
};

struct AdjustSettings {
    Mode* current_mode = nullptr;

    // whether to disable / enable moving objects
    WI::Tickbox MovingTick{{50, 140, 24, 24}, "Moving blocks", &Config::MovingObjects};
    // whether to 
    WI::Tickbox SpeedUpTick{{50, 170, 24, 24}, "Speed Increase", &Config::NaturalSpeedUp};

    WI::Button HomeButton{{50, 350, 200, 30}, "Back", WHITE, GRAY, DARKGRAY};

    void _draw();
    void _update();
};

struct AISetupMenu {
    int population = 100;
    int generations = 50;
    int simulation_speed = 1;
    bool show_sim = true;


    // this is the main AI that lvies
    std::optional<AIWatch> MainAI;
    

    
    Mode* current_mode = nullptr;

    bool _update();
    void _draw();

    WI::Slider<int> SpeedSlider{{50, 330, 200, 30}, "Speed", &simulation_speed, 1, 100, LIGHTGRAY, GRAY,
        BLUE, DARKBLUE, BLACK, true};

    WI::Slider<int> PopulationSlider{{50, 50, 200, 30}, "Population", &population, 10, 1000, 
        LIGHTGRAY, GRAY, BLUE, DARKBLUE, BLACK, true};

    WI::Slider<int> GenerationsSlider{{50, 150, 200, 30}, "Generation", &generations, 5, 1000, 
        LIGHTGRAY, GRAY, BLUE, DARKBLUE, BLACK, true};

    // this store the boolean stuff
    std::vector<WI::Tickbox> AIBooleanInputs;

    WI::Button AIStartButton{{50, 300, 200, 30}, "AI Play", WHITE, GRAY, DARKGRAY};

    WI::Button HomeButton{{50, 350, 200, 30}, "Back", WHITE, GRAY, DARKGRAY};

    AISetupMenu();
};

// the main app
struct App {
    Mode current_mode = Mode::MAIN_MENU;

    // if the Mode is PLAYER:
    PlayerUI screen_player;
    MainMenu screen_menu;
    AISetupMenu screen_AI;
    AdjustSettings screen_settings;

    void _update();
    void _draw();

    void init();
};

// to help with the rendering: (all located at render.cpp)
namespace Render {
    void DrawGround();

    void DrawDino(const Dino& d, Color c);

    void DrawObstacle(const Obstacle& obj, Color c);

    // these two handles the AI stats
    void DrawAIStat(int alive, int gen);
    void DrawBestDino(NEAT::EachNetwork& data, std::vector<std::vector<int>>& NeuronShape, 
        std::vector<Vector2>& NeuronPosition,
        std::vector<Line>& Lines);

    struct Line {
        Vector2 start;
        Vector2 end;
        float weight;
        // maybe i want to store more information next time?
        Line(Vector2 s, Vector2 e, float w) : start(s), end(e), weight(w) {};
    };

    std::vector<std::vector<int>> GetNeuronPlacing(std::vector<int>& depth);
    std::vector<Vector2> GetNeuronLocation(std::vector<std::vector<int>>& NeuronPosition, int NodeTotal);
    std::vector<Line> GetConnectionLocation(NEAT::EachNetwork& data, std::vector<Vector2>& NeuronLocation);
}




