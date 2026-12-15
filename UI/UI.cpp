#include "UI.hpp"
#include "../config.hpp"
#include <string>

// ==== THIS IS FOR THE MAIN UI ====== //
void App::_update() {
    if(current_mode == Mode::MAIN_MENU) {
        screen_menu._draw();
        if(IsKeyPressed(KEY_ENTER)) {
            screen_player.death = false;
            screen_player.MainGame.Restart(); // reset the game
            current_mode = Mode::PLAYER;
        }
        if(screen_menu.AIButton.Update()) {
            current_mode = Mode::AI_SETUP;
        }
        if(screen_menu.SettingsButton.Update()) {
            current_mode = Mode::SETTINGS;
        }
    }
    else if(current_mode == Mode::DEATH) {
        screen_menu._drawDeath(screen_player.MainGame.Point);
        if(IsKeyPressed(KEY_ENTER)) {
            // reset the game
            screen_player.death = false;
            screen_player.MainGame.Restart();
            current_mode = Mode::PLAYER;
        }
    }

    else if (current_mode == Mode::PLAYER) {
        if (!screen_player._update()) {
            current_mode = Mode::DEATH;
        }
    }
    else if (current_mode == Mode::AI_SETUP) {
        screen_AI._update();
        screen_AI._draw();
    }
    else if (current_mode == Mode::AI_WATCH) {
        screen_AI._update();
        screen_AI._draw();
    }
    else if (current_mode == Mode::SETTINGS) {
        screen_settings._update();
        screen_settings._draw();
    }
}

void App::init() {
    screen_AI.current_mode = &current_mode;
    screen_settings.current_mode = &current_mode;
    screen_menu.current_mode = &current_mode;
}


// ====== THIS IS FOR THE MAIN MENU ===== //
void MainMenu::_draw() {
    DrawText("DINO GAME", 600, 200, 30, BLACK);
    DrawText("Press ENTER to Play", 600, 300, 30, BLACK);
    SettingsButton.Draw();
    AIButton.Draw();
}

// draw the death screen
void MainMenu::_drawDeath(float score) {
    DrawText("You Died.", 600, 150, 30, BLACK);
    DrawText(TextFormat("%.0f", score), 600, 225, 30, DARKBROWN);
    DrawText("Press ENTER to Play", 600, 300, 30, BLACK);

    HomeButton.Draw();

    // i will leave the update here because its better:
    if (HomeButton.Update()) *current_mode = Mode::MAIN_MENU;
}



// ======= THIS IS FOR Playing MODE ======== //
void PlayerUI::_draw() {
    Render::DrawGround();

    // the texutre
    const Dino& d = MainGame.dino[0];
    Render::DrawDino(d, WHITE);

    // this draws out the scoreboard:
    DrawText(TextFormat("Score: %.0f", MainGame.Point), 350, 130, 20, DARKGRAY);

    for(Obstacle& obj : MainGame.dino_obj.Obstacles) {
        Render::DrawObstacle(obj, WHITE);
    }

    
}

void AIWatch::_draw() {
    Render::DrawGround();

    // render the entire dino
    // DO NOT draw the unalive dinos
    for (const Dino& d : AIGame.dino) {
        if(!d.alive) continue;
        Render::DrawDino(d, WHITE);
    }

    // this draws the 
    DrawText(TextFormat("Score: %.0f", AIGame.Point), 350, 130, 20, DARKGRAY);

    for(Obstacle& obj : AIGame.dino_obj.Obstacles) {
        Render::DrawObstacle(obj, WHITE);
    }
}


bool PlayerUI::_update() {
    if (IsKeyPressed(KEY_SPACE)) MainGame.space_pressed = true;
    else MainGame.space_pressed = false;
    if (IsKeyDown(KEY_M)) MainGame.duck_pressed = true;
    else MainGame.duck_pressed = false;
    
    MainGame._update();
    _draw();

    // check if the player has died:
    if(!MainGame.dino[0].alive) {
        death = true;
        return false;
    }
    return true;
}

bool AIWatch::_update() {
    // the training is complete:
    if (current_gen >= generations) return false; 

    // if all the AI are dead
    if(Brain.checkAllDead(AIGame)) {
        current_gen++;
        alive = population; // this resets the alive counter
        BestNetwork.emplace(Brain.NextGeneration());

        // this is to memoised the network
        std::vector<int> temp = BestNetwork->GetDepth();
        Memo_NN_structure = Render::GetNeuronPlacing(temp); // this is to get the shape of NN
        Memo_NN_location = Render::GetNeuronLocation(Memo_NN_structure, temp.size()); // this is the get the location of each neuron
        Memo_NN_Connections = Render::GetConnectionLocation(*BestNetwork, Memo_NN_location);

        // keep tracks of the highest score recently
        HighestScorePrevious = BestNetwork->fitness;
        HighestScoreAllTime = std::max(HighestScoreAllTime, HighestScorePrevious);

        Brain.startGen(AIGame);
    }
    // if not all the AI are dead
    else {
        Brain.updateGen(AIGame);
    }

    return true;
}

// this is for the AI Settings and the AI display:
bool AISetupMenu::_update() {   
    // this is watching the simulation of the AI game
    if (*current_mode == Mode::AI_WATCH) {
        SpeedSlider.Update();

        if(IsKeyPressed(KEY_UP)) simulation_speed = std::min(simulation_speed * 2, 100);
        if(IsKeyPressed(KEY_DOWN)) simulation_speed = std::max(simulation_speed / 2, 1);
        if(IsKeyPressed(KEY_H)) show_sim = !show_sim;

        bool running = true;
        for (int i = 0; i < simulation_speed && running; i++) {
            running = MainAI->_update();
        }
        if (!running) {
            *current_mode = Mode::MAIN_MENU;
            MainAI.reset();
            return true;
        }
        // draw once every frame.
        if (show_sim) MainAI->_draw();
    }
    else {
        PopulationSlider.Update();
        GenerationsSlider.Update();
        if (AIStartButton.Update()) {
            *current_mode = Mode::AI_WATCH;
            MainAI.emplace(population, generations);
        }
        if(HomeButton.Update()) {
            *current_mode = Mode::MAIN_MENU;
        }
    }
    return true;
}

void AISetupMenu::_draw() {
    if(*current_mode == Mode::AI_WATCH) {
        // draw something here to tell me which generation and how many are alive
        if (!MainAI) return;

        Render::DrawAIStat(MainAI->alive, MainAI->current_gen);

        SpeedSlider.Draw();

        // TODO THE "TEST"
        DrawText(TextFormat("Best Score (All Time): %.0f", MainAI->HighestScoreAllTime), 350, 290, 20, DARKGRAY);
        DrawText(TextFormat("Best Score (Previous): %.0f", MainAI->HighestScorePrevious), 350, 330, 20, DARKGRAY);
        
        HomeButton.Draw();
        if (HomeButton.Update()) {
            *current_mode = Mode::MAIN_MENU;
            MainAI.reset();
            return;
        }

        // i should probably keep track of the best fitness level the previous one have

        if(MainAI && MainAI->BestNetwork) {
            Render::DrawBestDino(*MainAI->BestNetwork, MainAI->Memo_NN_structure, 
                MainAI->Memo_NN_location,
                MainAI->Memo_NN_Connections);
        }
    }
    else {
        PopulationSlider.Draw();
        GenerationsSlider.Draw();
        AIStartButton.Draw();
        HomeButton.Draw();

        for(auto& x : AIBooleanInputs) {
            x.Draw();
            if(x.Update()) Config::AI_INPUTS.count_input(); // again shouldnt update here but i dont care
        }
    } 
}

// AIWatch 
AIWatch::AIWatch(int pop, int gen) : population(pop), generations(gen), Brain(pop, 69) {
    // the seed number i can give it later
    Brain.startGen(AIGame);
    Brain.aliveptr = &alive;
    alive = population;
};

// Adjust the settings:
void AdjustSettings::_draw() {
    MovingTick.Draw();
    HomeButton.Draw();
    SpeedUpTick.Draw();
}

void AdjustSettings::_update() {
    MovingTick.Update();
    SpeedUpTick.Update();
    if(HomeButton.Update()) *current_mode = Mode::MAIN_MENU;
}



// this is to initialise the boolean "checkboxes"
AISetupMenu::AISetupMenu() {
    float x = 500.f; float size = 35.f;
    Color tick = GRAY; Color ticked = BLUE;
    
    struct Entry {const char* label; bool* flag_ptr; };
    const Entry entries[] = {
        {"Map Speed", &Config::AI_INPUTS.map_speed},
        {"Dino's y-Position", &Config::AI_INPUTS.dino_y},
        {"Time to Obstacle", &Config::AI_INPUTS.time},
        {"Width of Obstacle", &Config::AI_INPUTS.width},
        {"Height of Obstacle", &Config::AI_INPUTS.height},
        {"Gap of Obstacle", &Config::AI_INPUTS.gap},
        {"Ducked Duration", &Config::AI_INPUTS.ducked_duration},
        {"Ducked Cooldown", &Config::AI_INPUTS.duck_cooldown_duration},
        {"Is Ducking", &Config::AI_INPUTS.ducking}
    };

    const float gap = 12.f;
    float y = 20.f;
    for(const auto& entry : entries) {
        AIBooleanInputs.push_back({{x, y, size, size}, entry.label, entry.flag_ptr, 
            tick, ticked, BLACK});
        y += gap + size;
    }

    Config::AI_INPUTS.count_input(); // this is just for safety.
}   


