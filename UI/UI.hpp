#pragma once
#include "../game.hpp"
#include "../assets.hpp"
#include "widgets.hpp"
#include "../learn.hpp"
#include <optional>

enum class Mode {MAIN_MENU, PLAYER, AI_SETUP, AI_WATCH, DEATH};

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

    int population;
    int generations;
    int current_gen = 0;
    int alive; // this is for the particular generation
    
    AIWatch(int pop, int gen);

    bool _update();
    void _draw();
};

struct MainMenu {
    WI::Button SettingsButtons{{225, 100, 150, 45}, "Settings", WHITE, GRAY, DARKGRAY};

    void _draw();
    void _drawDeath(float score);
};

struct AISetupMenu {
    int population = 100;
    int generations = 50;
    float simulation_speed = 1.f;
    bool show_sim = true;

    // this is the main AI that lvies
    std::optional<AIWatch> MainAI;
    
    
    Mode* current_mode = nullptr;

    bool _update();
    void _draw();

    WI::Slider PopulationSlider{{50, 50, 200, 30}, "Population", &population, 10, 1000, 
        LIGHTGRAY, GRAY, BLUE, DARKBLUE, BLACK, true};

    WI::Slider GenerationsSlider{{50, 150, 200, 30}, "Generation", &generations, 5, 1000, 
        LIGHTGRAY, GRAY, BLUE, DARKBLUE, BLACK, true};

    WI::Button AIStartButton{{50, 300, 200, 30}, "AI Play", WHITE, GRAY, DARKGRAY};
};

// the main app
struct App {
    Mode current_mode = Mode::MAIN_MENU;

    // if the Mode is PLAYER:
    PlayerUI screen_player;
    MainMenu screen_menu;
    AISetupMenu screen_AI;

    void _update();
    void _draw();

    void init();
};



// to help with the rendering:
namespace Render {
    void DrawGround();

    void DrawDino(const Dino& d, Color c);

    void DrawObstacle(const Obstacle& obj, Color c);

    // these two handles the AI stats
    void DrawAIStat(int alive, int gen);
    void DrawBestDino(NEAT::EachNetwork& data);
}


