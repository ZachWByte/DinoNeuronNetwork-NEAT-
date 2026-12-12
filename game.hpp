#pragma once
#include "config.hpp"
#include "main.hpp"
#include <vector>
#include <cmath>
#include <algorithm>

// the information about the current robot
// again these can be tweak in the future

enum class ObstacleType { SPIKE, FLOAT, BOTH , MOVEBLOCK_Y };

struct Movement {
    float original_y;
    float original_x;
    float max_dy;
    float max_dx;
    float tick = 0.f; // time since spawning
    float x_speed = 1.f; // 
    float y_speed = 1.f;
    bool x_pos = true;
    bool y_pos = true;

    void update(float* x, float* y); // this has to be called if 

    Movement(float pos_x, float pos_y, float Max_dx, float Max_dy, float X_speed, float Y_speed); 
};

struct Obstacle {
    ObstacleType ObType = ObstacleType::SPIKE;
    float width;
    float height;
    float position; // this is the x-position

    float position_y;    // this is the y-position

    std::optional<Movement> MoveStructure;
    
    Obstacle(float pos, float w, float h, ObstacleType o = ObstacleType::SPIKE, float posy = 0.f) : 
        width(w), position(pos), height(h), ObType(o), position_y(posy) {};

    
};

struct ObstacleManager {
    // this is to store all the obstacle presents
    std::vector<Obstacle> Obstacles;
    float* points = nullptr;
    float* speed_mul = nullptr;
    float internal_clock = 0.0f;
    float previous_clock = 0.0f;

    // this is every tick that updates and the thing shifts
    void update();

    void create_object();

    // generates a random object based on some RNG
    ObstacleType Obstacle_RNG();

    // this will handle the difficulty scaling:
    float DifficultyCurve();

    ObstacleManager(float* speed_x) : speed_mul(speed_x) {};
};

// fix the dino thingy
struct Dino {
    // the dimension of the dino
    float Dino_width = Config::DINO_WIDTH;
    float Dino_height = Config::DINO_HEIGHT;

    float velocity_y = 0;

    float x = Config::DINO_X;
    float y = Config::GROUND_Y;

    // some stats about it:
    float score = 0; // every second that it is alive it will run it
    bool alive = true;
    bool ducking = false;

    float ducking_cooldown = Config::DUCKTIME_COOLDOWN;
    float ducking_duration = 0.f;
    
    bool duck_pressed = false; // this is for AI

    // functions of a dino
    bool jump();
    void duck(); // keep in mind only can duck 
    void unduck();
    bool onGround();

    bool _update(const ObstacleManager& obs, bool space_pressed, bool duckey_pressed);

    // check collision and update the status
    bool CheckCollision(const Obstacle& obj);
};


// the structure of the game
struct Game {
    float Point = 0.0f;
    float Speed_Multiplier = 1.f;
    std::vector<Dino> dino;
    ObstacleManager dino_obj{&Speed_Multiplier};
    
    bool space_pressed = false;
    bool duck_pressed = false;

    // find the nearest obstacle to you (that is either overlapping / in front of youi)
    const Obstacle* NearestObstacle() const;
    
    void _update();
    void init(int number);
    void Restart();

    Game() {dino_obj.points = &Point; }
};

// ==== helper functions here ==== // :)
float ramp(float points, float low, float high);



