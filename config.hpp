// this is to store all the variables
#pragma once

namespace Config {
    // all these can be changed in the settings:
    inline float GRAVITY = 1.0f; 
    inline float GROUND_Y = 250.0f;
    inline float JUMP = 13.0f;

    // object size that could spawn
    inline float MIN_OBJECT_WIDTH = 20.0f;
    inline float MAX_OBJECT_WIDTH = 50.0f;
    inline float MIN_OBJECT_HEIGHT = 30.0f;
    inline float MAX_OBJECT_HEIGHT = 70.0f;

    // object size for the floating 
    inline float MIN_FLOAT_WIDTH = 20.0f;
    inline float MAX_FLOAT_WIDTH = 50.0f;
    inline float MIN_FLOAT_HEIGHT = 30.0f;
    inline float MAX_FLOAT_HEIGHT = 70.0f;
    inline float MIN_FLOAT_DISTANCEFROMGROUND = 35.0f; // note this cannot go below the height of the (ducked) dino
    inline float MAX_FlOAT_DISTANCEFROMGROUND = 45.0f; // can be taller so that if jumped it "catches"

    

    // boolean 
    inline bool MovingObjects = true;
    inline bool NaturalSpeedUp = true;

    // this are for moving objects:
    inline float MAX_MOVE_DX = 50.f; // how much it can deviate from the dx
    inline float MAX_MOVE_DY = 50.f; // how much it can deviate from the dy
    inline float MIN_MOVE_WIDTH = 20.f;
    inline float MAX_MOVE_WIDTH = 50.f;

    // this is for the spawning of objects
    inline float VARIATION_IN_DISTANCE = 100.0f;
    inline float VARIATION_IN_SPAWN = 30.0f;
    inline float SPAWN_TIMER = 100.0f;
    inline float DISTANCE_OBJECT_SPAWN_X = 1800.f;

    inline float MAP_SPEED = 6.0f;






    // typical height of the duck
    const float DINO_HEIGHT = 45.0f;
    const float DINO_DUCKHEIGHT = 30.0f;
    const float DINO_WIDTH = 30.0f;
    const float DINO_X = 300.0f;

    // longest duration of the duck:
    const float DUCKTIME_MAX = 30.0f; // may need to adjust later
    const float DUCKTIME_COOLDOWN = 30.0f; // cool down after ducking

    // these are for the NN to adjust:
    const float NUDGEWEIGHT = 0.8f;
    const float ADDCONNECTIONS = 0.05f;
    const float ADDNODE = 0.02f;
    
    // NN threshold to jump
    const float THRESHOLD_JUMP = 0.5f;
    const float THRESHOLD_DUCK = 0.5f;

    const float ELITE_UNCHANGED = 0.05f;
    const float PARENT_UNCHANGED = 0.25f;
    const float CROSSOVER_RATE = 0.75f;


    // ensure there is at least one input:
    struct AI_INPUT_FLAG {
        bool map_speed = true;  // the map_speed
        bool dino_y = true;  // y-position of the dino
        bool time = true; // time taken to reach the next obstacle
        bool width = true; // 
        bool height = true; // the height of the obstacle
        bool gap = true; // the distance from ground the obstacle is

        // added these just for fun
        bool ducked_duration = false; // how long has it been ducking for
        bool duck_cooldown_duration = false; // how long has it not ducked for
        bool ducking = false;

        int INPUTS = 6;
        int OUTPUTS = 2; // this should be fixed

        int count_input() {
            INPUTS = static_cast<int>(map_speed) + static_cast<int>(dino_y) +
            static_cast<int>(time) + static_cast<int>(width) + static_cast<int>(height) + static_cast<int>(gap) +
            static_cast<int>(ducked_duration) + static_cast<int>(duck_cooldown_duration) + static_cast<int>(ducking);
            return INPUTS;
        };

    };

    inline AI_INPUT_FLAG AI_INPUTS;


}