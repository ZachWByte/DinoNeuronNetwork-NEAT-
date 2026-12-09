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

    for(Dino& d : dino) {
        d.alive = true;
        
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


ObstacleType ObstacleManager::Obstacle_RNG() {
    if (*points < 100.f) {
        return ObstacleType::SPIKE;
    }
    /*
    else if (*points < 1000.f) {
        return 500 < GetRandomValue(static_cast<int>(*points), 1000) ? ObstacleType::FLOAT : ObstacleType::SPIKE;
    }
    else {
        return ObstacleType::SPIKE; // for now later i will change this (TODO)
    }*/
   int threshold = static_cast<int>(std::min(*points - 150.f, 400.f));
    return GetRandomValue(0, 999) < threshold ? ObstacleType::FLOAT : ObstacleType::SPIKE;
}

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

        Obstacle first(1800 + distance, width, height); // again this one can adjust later
        Obstacles.push_back(first);
        return;
    }

    // obstacle for the floating objwct
    else if (ObjType == ObstacleType::FLOAT) {
        float width = BiasedRNG(Config::MIN_FLOAT_WIDTH, Config::MAX_FLOAT_WIDTH, bias);
        float height = BiasedRNG(Config::MIN_FLOAT_HEIGHT, Config::MAX_FLOAT_HEIGHT, bias);

        float distance = GetRandomValue(0, static_cast<int>(Config::VARIATION_IN_DISTANCE));

        float distance_from_ground = GetRandomValue(static_cast<int>(Config::MIN_FLOAT_DISTANCEFROMGROUND), static_cast<int>(Config::MAX_FlOAT_DISTANCEFROMGROUND));
        Obstacle first(1800 + distance, width, height, ObjType, distance_from_ground);
        Obstacles.push_back(first);
    }

    
    
}

void ObstacleManager::update() {
    // first thing is to ensure that every obstacles move to the left every tick (if that makes sense):
    for(Obstacle& obj : Obstacles) {
        obj.position -= Config::MAP_SPEED;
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
bool Dino::_update(const ObstacleManager& obs, bool space_pressed, bool duck_pressed) {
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
    if(duck_pressed) duck(); else unduck();

    // if the thing is still alive increment the score:
    if(alive) {
        score++;
    }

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
        velocity_y = -Config::JUMP;
    }

    return true;
}

void Dino::duck() {
    if (onGround()) {
        ducking = true;
        Dino_height = Config::DINO_DUCKHEIGHT;
        y = Config::GROUND_Y - Dino_height;
    }
}

void Dino::unduck() {
    if(duck_pressed) return;
    if (!ducking) return;
    ducking = false;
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