#include "game.hpp"

void Game::_update() {
    // shift every obstacle:
    dino_obj.update();

    // ensure that every dinos update the thing:
    const Obstacle* next = NearestObstacle();
    for(Dino& d : dino) {
        d._update(dino_obj, space_pressed, duck_pressed);
        if (next != nullptr) {
            d.CheckCollision(*next);
        }
    }

    // this updates the score every tick:
    Point += 1.0f;

    if(Config::NaturalSpeedUp) {
        Speed_Multiplier = 1.f + 0.5f * std::log1p(Point / 250.f);
    }
}



// initialiser to set up the obstacle:
void Game::init(int number) {
    dino.clear();
    // ensure that the thing is clear and then create the dino
    for(int i = 0; i < number; i++) {
        dino.push_back(Dino{});
    }
    dino_obj.create_object();
}

void Game::Restart() {

    // everytime reset will clear the thing

    dino_obj.previous_clock = 0.0f;
    Speed_Multiplier = 1.f;

    for(Dino& d : dino) {
        d = Dino{};
        
    }
    dino_obj.Obstacles.clear();
    Point = 0.0f;
}

// this function
float ObstacleManager::DifficultyCurve() {
    return 1.f - std::exp(-(*points) / 5000.f);
}

// generate a ranodm number with a bias
static float BiasedRNG(float low, float high, float bias) {
    float r = GetRandomValue(0, 1000) / 1000.f;   
    float power = 1.f - 0.7f * bias;   
    float cap = 0.4f + 0.6f * bias;              
    return low + (high - low) * cap * std::pow(r, power);
}

// this is inverse lerp [0,1] chacne of spawning. (helper function)
float ramp(float points, float low, float high) {
    return std::max(0.f, std::min(1.f, (points - low) / (high - low)));
}

ObstacleType ObstacleManager::Obstacle_RNG() {
    float spike_chance = 0.3f + 0.7f * ramp(*points, 0, 500);
    float float_chance = ramp(*points, 300, 1500);
    float move_chance = Config::MovingObjects ? ramp(*points, 1000, 3000) : 0.f;
    float total_chance = spike_chance + float_chance + move_chance;

    float r = (GetRandomValue(0, 9999) / 10000.f) * total_chance;

    if (r < spike_chance) return ObstacleType::SPIKE;
    r -= spike_chance;
    if (r < float_chance) return ObstacleType::FLOAT;
    return ObstacleType::MOVEBLOCK_Y;
}

// still need to develop the MOVEBLOCK_Y

// create the object
void ObstacleManager::create_object() {

    // first roll which object to create:
    // see how muhc points was accumulated:
    ObstacleType ObjType = Obstacle_RNG();

    float bias = DifficultyCurve();

    if (ObjType == ObstacleType::SPIKE) {
        float width = BiasedRNG(Config::MIN_OBJECT_WIDTH, Config::MAX_OBJECT_WIDTH, bias);
        float height = BiasedRNG(Config::MIN_OBJECT_HEIGHT, Config::MAX_OBJECT_HEIGHT, bias);

        // determine how the distance of the object spawn at
        float distance = GetRandomValue(0, static_cast<int>(Config::VARIATION_IN_DISTANCE));

        Obstacle first(Config::DISTANCE_OBJECT_SPAWN_X + distance, width, height); // again this one can adjust later
        Obstacles.push_back(first);
        return;
    }

    // obstacle for the floating objwct
    else if (ObjType == ObstacleType::FLOAT) {
        float width = BiasedRNG(Config::MIN_FLOAT_WIDTH, Config::MAX_FLOAT_WIDTH, bias);
        float height = BiasedRNG(Config::MIN_FLOAT_HEIGHT, Config::MAX_FLOAT_HEIGHT, bias);

        float distance = GetRandomValue(0, static_cast<int>(Config::VARIATION_IN_DISTANCE));

        float distance_from_ground = GetRandomValue(static_cast<int>(Config::MIN_FLOAT_DISTANCEFROMGROUND), static_cast<int>(Config::MAX_FlOAT_DISTANCEFROMGROUND));
        Obstacle first(Config::DISTANCE_OBJECT_SPAWN_X + distance, width, height, ObjType, distance_from_ground);
        Obstacles.push_back(first);
    }

    else if (ObjType == ObstacleType::MOVEBLOCK_Y) {
        // i want it to be a square
        float width = BiasedRNG(Config::MIN_MOVE_WIDTH, Config::MAX_MOVE_WIDTH, bias);
        float height = width;
        // lazy to do variation in distance spawn (maybe)
        float distance_from_ground = GetRandomValue(-static_cast<int>(Config::MAX_FlOAT_DISTANCEFROMGROUND), static_cast<int>(Config::MAX_FlOAT_DISTANCEFROMGROUND));
        float speed = (GetRandomValue(0, 10000) / 10000.f) * 2.5f;
        Obstacle first(Config::DISTANCE_OBJECT_SPAWN_X, width, height, ObjType, distance_from_ground);
        Movement m(first.position, first.position_y, 0.f, 50.f, 0.f, speed);
        first.MoveStructure.emplace(m);
        Obstacles.push_back(first);
    }

    
    
}

void ObstacleManager::update() {
    // first thing is to ensure that every obstacles move to the left every tick (if that makes sense):
    for(Obstacle& obj : Obstacles) {
        obj.position -= (Config::MAP_SPEED * *speed_mul);

        // if the object can move (ie. the std::optional is not empty)
        if(obj.MoveStructure) {
            obj.MoveStructure->update(&obj.position, &obj.position_y);
        }
    }

    // check that if the object is below a certain value jsut remove it
    if(Obstacles.size() != 0) {
        // see whether the thing is removes
        Obstacle x = Obstacles.front();
        if (x.position < 0) {
            Obstacles.erase(Obstacles.begin());
        }
    }

    previous_clock += 1.0f;
    internal_clock += 1.0f;


    if (previous_clock > Config::SPAWN_TIMER) {
        previous_clock = GetRandomValue(0, Config::VARIATION_IN_SPAWN);
        create_object();
        
    }
    // continually add the obstacle:
} 



// this is for every frame to jump normally
bool Dino::_update(const ObstacleManager& obs, bool space_pressed, bool duckey_pressed) {
    // normally
    y += velocity_y;
    velocity_y += Config::GRAVITY;

    // if it hits the ground
    if (y + Dino_height >= Config::GROUND_Y) {
        y = Config::GROUND_Y - Dino_height;
        velocity_y = 0;
    }

    // check whether the space bar ios pressed
    if(space_pressed) jump();

    // whether it's AI or not AI
    bool input_duck = duckey_pressed || duck_pressed;
    bool able_to_duck = ducking || ducking_cooldown >= Config::DUCKTIME_COOLDOWN;
    if(input_duck && able_to_duck) duck(); else unduck();

    if(!ducking) ducking_cooldown++;

    // if the thing is still alive increment the score:
    if(alive) score++;

    return true;
};




/// ======== DINO UI ======== //
// reutnrs whetehr the dino is on the ground or not
bool Dino::onGround() {
    return (y + Dino_height >= Config::GROUND_Y); 
}


// this is for the Dino:
bool Dino::jump() {
    // does a simple trick whether its "jumpable:"
    if (onGround()) {
        unduck(); // ensure that you unduck when you are jumping
        velocity_y = -Config::JUMP;
    }

    return true;
}

void Dino::duck() {
    if (ducking_duration >= Config::DUCKTIME_MAX) {
        unduck(); return;
    }
    if (onGround() && velocity_y >= 0.f) {
        ducking = true;
        Dino_height = Config::DINO_DUCKHEIGHT;
        y = Config::GROUND_Y - Dino_height;
        ducking_duration++;
    }
}

void Dino::unduck() {
    if (!ducking) return; // not ducking, so its fine
    ducking = false;

    ducking_cooldown = 0.f;
    ducking_duration = 0.f;
    float b = y + Dino_height;
    Dino_height = Config::DINO_HEIGHT;
    y = b - Dino_height;
}

// check the collision:
bool Dino::CheckCollision(const Obstacle& obj) {
    Rectangle r = {obj.position, Config::GROUND_Y - obj.height - obj.position_y, obj.width, obj.height};
    Rectangle d = {x, y, Dino_width, Dino_height};

    if(CheckCollisionRecs(d, r)) {
        alive = false;
        return true;
    }
    return false;
}

// to obtain the nearest obstacle to you that is a block
// useful to check for whether it i am touching
const Obstacle* Game::NearestObstacle() const {

    for (const Obstacle& obj : dino_obj.Obstacles) {
        // just get the only alive one
        if (obj.position + obj.width > Config::DINO_X) {
            return &obj;
        }
    }
    return nullptr; // because the thing is empty, but shouldn't be the case
}


// for the moving objects:
Movement::Movement(float pos_x, float pos_y, float Max_dx, float Max_dy, 
    float X_speed = 1.f, float Y_speed = 1.f) {
    original_x = pos_x;
    original_y = pos_y;
    max_dx = std::max(Max_dx, Config::MAX_MOVE_DX);
    max_dy = std::max(Max_dy, Config::MAX_MOVE_DY);
    x_speed = X_speed; y_speed = Y_speed;
}

// to update the moving object every frame
void Movement::update(float* x, float* y) {

    float new_x = x_pos ? *x + x_speed : *x - x_speed;
    if (new_x >= original_x + max_dx) x_pos = false;
    else if (new_x <= original_x - max_dx) x_pos = true;

    float new_y = y_pos ? *y + y_speed : *y - y_speed;
    if (new_y >= original_y + max_dy) y_pos = false;
    else if (new_y <= original_y - max_dy) y_pos = true;

    *x = new_x; *y = new_y;
    tick++; // just keeping track of the time since the object spawn (not important)
}