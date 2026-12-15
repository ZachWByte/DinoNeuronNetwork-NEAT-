#include "learn.hpp"
#include <algorithm>
#include <stack>
#include <utility>

namespace NEAT {

    inline float MAX_WIDTH = std::max(Config::MAX_OBJECT_WIDTH, Config::MAX_FLOAT_WIDTH);
    inline float MAX_TOP = std::max(Config::MAX_OBJECT_HEIGHT, Config::MAX_FLOAT_HEIGHT + Config::MAX_FlOAT_DISTANCEFROMGROUND);
    inline float MAX_GAP = Config::MAX_FlOAT_DISTANCEFROMGROUND;

    // RNG formulas to use:
    float RandomFloat(float min, float max, std::mt19937* rng) {
        std::uniform_real_distribution<float> d(min, max);
        return d(*rng);
    }

    int RandomInt(int min, int max, std::mt19937* rng) {
        std::uniform_int_distribution<int> d(min, max);
        return d(*rng);
    }

    bool RandomChance(float prob, std::mt19937* rng) {
        return RandomFloat(0.0f, 1.0f, rng) < prob;
    }

    std::vector<float> EncodersInput(const Game& game, const Dino& dino) {
        // gamespeed
        std::vector<float> Inputs;
        Inputs.reserve(Config::AI_INPUTS.INPUTS);

        // 1. game speed (the change can add later) may want to divide by map speed
        // the 10.f is a "magic number", at about 100k points its 4x speed
        if(Config::AI_INPUTS.map_speed) {
            float map_speed = (Config::MAP_SPEED * game.Speed_Multiplier) / (Config::MAP_SPEED * 4.f);
            Inputs.push_back(map_speed);
        }
        

        // 2.  y-position of the dino: (and normalise it)
        if(Config::AI_INPUTS.dino_y) {
            float dino_y = (Config::GROUND_Y - (dino.y + dino.Dino_height)) / 100.f;
            Inputs.push_back(dino_y);
        }
        

        // 3-6. time till next obstacle, width, height and gap(this is to see whether to duck or not)
        float normalised_time = 1.f;
        float normalised_obj_width = 0.f;
        float normalised_obj_height = 0.f;
        float normalised_obj_gap = 0.f;

        const Obstacle* obs = game.NearestObstacle();
        if (obs != nullptr) {
            // 3. obtain the distnace between both
            float dist = obs->position - (Config::DINO_X + Config::DINO_WIDTH);
            float time = dist / (Config::MAP_SPEED * 60.f * game.Speed_Multiplier);
            normalised_time = std::clamp(time, 0.f, 1.f);

            // 4. obtain the obstacles width:
            normalised_obj_height = (obs->height + obs->position_y) / MAX_TOP;
            normalised_obj_width = (obs->width) / MAX_WIDTH;
            normalised_obj_gap = (obs->position_y) / MAX_GAP;

        }
        if(Config::AI_INPUTS.time) Inputs.push_back(normalised_time);
        if(Config::AI_INPUTS.height) Inputs.push_back(normalised_obj_height);
        if(Config::AI_INPUTS.width) Inputs.push_back(normalised_obj_width);
        if(Config::AI_INPUTS.gap) Inputs.push_back(normalised_obj_gap);

        // here are some ducking ones: (both are default off.)
        if(Config::AI_INPUTS.ducked_duration) {
            float normalised_ducked_duration = std::min(
                1.f, dino.ducking_duration / Config::DUCKTIME_MAX);
            Inputs.push_back(normalised_ducked_duration);
        }
        

        if(Config::AI_INPUTS.duck_cooldown_duration) {
            float normalised_ducked_cooldown = std::min(1.f, 
                dino.ducking_cooldown / Config::DUCKTIME_COOLDOWN);
            Inputs.push_back(normalised_ducked_cooldown);
        }

        if(Config::AI_INPUTS.ducking) {
            Inputs.push_back(dino.ducking ? 1.f : 0.f);
        }




        return Inputs;
    }

    //
    int InnovationTracker::GetConnection(int from, int to) {
        // if it is present:
        std::pair<int, int> key = {from , to};

        auto ptr = ConnectionIds.find(key);
        if (ptr != ConnectionIds.end()) return ptr->second;

        int id = nextInnovation;
        ConnectionIds[key] = id;
        nextInnovation++;
        return id;
    }

    int InnovationTracker::GetNodeId(int from, int to) {
        std::pair<int, int> key = {from, to};

        auto ptr = SplitIds.find(key);
        if (ptr != SplitIds.end()) return ptr->second; 

        int id = nextNodeId;
        SplitIds[key] = id;
        nextNodeId++;
        return id;
    }

    // create 
    EachNetwork::EachNetwork(int numInputs, int numOutputs, InnovationTracker& tracker, std::mt19937& rng) {
        network_rng = &rng;
        std::uniform_real_distribution<float> randomWeight(-1.f, 1.f);

        // create the Nodes:
        for (int i = 0; i < numInputs; i++) {
            NodeStorage.push_back({i, NodeType::INPUT});
            
        }

        // create the bias Nodes
        NodeStorage.push_back({numInputs, NodeType::BIAS});

        // create the output node:
        for(int o = 0; o < numOutputs; o++) {
            NodeStorage.push_back({numInputs + 1 + o, NodeType::OUTPUT});
        }

        // add to the tracker 
        if (tracker.nextNodeId < numInputs + 1 + numOutputs) {
            tracker.nextNodeId = numInputs + 1 + numOutputs;
        }

        // connections: input + bias -> output
        for(int i = 0; i <= numInputs; i++) { // this includes the bias
            for(int j = 0; j < numOutputs; j++) {
                int output = numInputs + 1 + j; // this is the output node number;
                ConnectionStorage.push_back({
                    i, output, randomWeight(rng), true, tracker.GetConnection(i, output)
                });

            }
        }
    }

    // helper functions to create the activation function
    // create a sigmoid function
    float sigmoid_activation(float x) {
        return 1 / (1 + std::exp(-5.f * x));
    }

    // get position in NodeStorage from the node id
    int EachNetwork::get_index(int node_id) {
        for(int i = 0; i < NodeStorage.size(); i++) {
            if(NodeStorage[i].id == node_id) {
                return i;
            }
        }
        // unable to find
        return -1;
    }

    // calculate one node from links
    float EachNetwork::calculate(int id, std::vector<float>& value) {
        float output = 0;
        for(const Connection& c : ConnectionStorage) {
            // ensure that it is connected and the id matches:
            if (c.Enabled && c.ToNode == NodeStorage[id].id) {
                int j = get_index(c.FromNode);
                if (j == -1) continue; // does not exisits
                if (value[j] == -100) continue; //
                // else calculate the weight:
                output += value[j] * c.Weight;
            }
        }
        value[id] = sigmoid_activation(output);
        return value[id]; // just so the compiler shut up..
    }

    // this ensures that every weight is present before passing it into calculate (and editing the value)
    bool EachNetwork::ReadyToCalculate(int id, std::vector<float>& value) {
        for(const Connection& c : ConnectionStorage) {
            if(c.Enabled && c.ToNode == NodeStorage[id].id) {
                float j = get_index(c.FromNode);
                // if j does not exisits or haven't been calculated return false
                if (j != -1 && value[j] == -100) return false;
            }
        }
        return true;
    }

    // this function gives the result of passing through the NEAT
    std::vector<float> EachNetwork::Activate(const std::vector<float>& inputs) {
        const float NOT_EVAL = -100.f;
        int INPUT_SIZE = inputs.size(); // this should be 6;
        int OUTPUT_SIZE = 2; // the two output, space | duck
        int NODES_SIZE = NodeStorage.size(); // this is dynamic, minimally 6+2+1 (bias)

        // create the value vector:
        std::vector<float> value(NODES_SIZE, NOT_EVAL); // this is the default.

        // input inside the inputs and bias:
        for(int i = 0; i < INPUT_SIZE; i++) {
            value[i] = inputs[i];
        }
        value[INPUT_SIZE] = 1.0f;
        // push back the bias for the bias node:

        //loop through all the "hidden" nodes first:
        bool changed = true;
        int firstHidden = INPUT_SIZE + OUTPUT_SIZE + 1;
        while(changed) {
            changed = false;
            for(int i = firstHidden; i < NODES_SIZE; i++){
                // if the value is already calculated
                if(value[i] != NOT_EVAL) continue; // means it was already evaluated
                if(!ReadyToCalculate(i, value)) continue; // if it is not ready to calculate
                calculate(i, value);
                changed = true;
            }
        }

        // now we calculate the outputs
        std::vector<float> outputs(OUTPUT_SIZE, NOT_EVAL);
        for(int i = INPUT_SIZE + 1; i <= INPUT_SIZE + OUTPUT_SIZE; i++) {
            // this is a check if there is any error...
            if(!ReadyToCalculate(i, value)) {return {0.0f, 0.0f};}
            calculate(i, value);
            outputs[i - (INPUT_SIZE + 1)] = value[i];
        }
        return outputs;
    }
    
    // helper functions:
    bool EachNetwork::CheckReachable(int from, int to) {
        if (from == to) return true;
        std::stack<int> s;
        s.push(from);
        std::unordered_set<int> visited;

        while(!s.empty()) {
            int current = s.top();
            s.pop();

            if(current == to) return true;
            else if(visited.count(current)) continue; // checked
            visited.insert(current);

            // loop through the entire connection to find the thing:
            for (const Connection& c : ConnectionStorage) {
                if (c.FromNode == current) {
                    s.push(c.ToNode);
                }
            }

        }
        return false;
    }

    bool EachNetwork::CheckConnections(int from, int to) {
        for(const Connection& c : ConnectionStorage) {
            if(c.FromNode == from && c.ToNode == to) return true;
        }
        return false;
    }

    // helper function to randomly generate
    void EachNetwork::NudgeWeights(float MutAmount, float MutChance) {
        for(Connection& c : ConnectionStorage) {
            // 
            if (RandomChance(MutChance, network_rng)) {
                c.Weight += RandomFloat(-MutAmount, MutAmount, network_rng);
            }
            else {
                c.Weight = RandomFloat(-1.f, 1.f, network_rng);
            }
            // ensure that it stays within the [-1.f, 1.f]
            if(c.Weight > 1.f) {c.Weight = 1.f;}
            if(c.Weight < -1.f) {c.Weight = -1.f;}
        }
    }

    void EachNetwork::AddConnections(Population& pop) {
        // obtain a list of all the possible connections that i can add
        int n = NodeStorage.size();
        std::vector<std::pair<int, int>> PossibleConnections;  // the possible connections i can use

        // loop through every "possible" connection:
        // in this case i is the "input" connection
        for(int i = 0; i < n; i++) {
            // CANNOT be outputs 
            if (i >= Config::AI_INPUTS.INPUTS + 1 && i <= Config::AI_INPUTS.INPUTS + Config::AI_INPUTS.OUTPUTS) continue;

            for(int j = Config::AI_INPUTS.INPUTS + 1; j < n; j++) {
                if (i == j) continue;

                int From_id = NodeStorage[i].id;
                int To_id = NodeStorage[j].id;

                // if the connection previously exists
                if (CheckConnections(From_id, To_id)) continue;

                // if there is a loop
                if (CheckReachable(To_id, From_id)) continue;

                PossibleConnections.push_back({From_id, To_id});
            }
        }

        // if there is nothing to add
        if (PossibleConnections.empty()) return;

        std::pair<int, int> NewPair = PossibleConnections[RandomInt(0, PossibleConnections.size() - 1, network_rng)];

        ConnectionStorage.push_back({NewPair.first, NewPair.second, RandomFloat(-1.f, 1.f, network_rng), true, pop.tracker.GetConnection(NewPair.first, NewPair.second)});
    }

    // add hidden node:
    void EachNetwork::AddHiddenNode(Population& pop) {
        std::vector<int> PossibleConnections;
        // store the possible connection in relation with the position in the connection storage
        for(int i = 0; i < ConnectionStorage.size(); i++) {
            if(ConnectionStorage[i].Enabled) PossibleConnections.push_back(i);
        }

        // if there is no connection to split (ie. no new node can be created):
        if (PossibleConnections.empty()) return;

        // pick a random node
        int k = PossibleConnections[RandomInt(0, PossibleConnections.size() - 1, network_rng)];
        Connection Previous = ConnectionStorage[k];
        int BEFORE = Previous.FromNode;
        int AFTER = Previous.ToNode;

        // START -> END (the intersection is cut off)
        ConnectionStorage[k].Enabled = false; // disable the connection

        // create a new node
        int NEW_NODE_INDEX = pop.tracker.GetNodeId(BEFORE, AFTER);
        Node NEW_NODE(NEW_NODE_INDEX, NodeType::HIDDEN);
        NodeStorage.push_back(NEW_NODE);

        // create a new connection that is from START -> INTERMEDIATE -> END
        ConnectionStorage.push_back({BEFORE, NEW_NODE_INDEX, 1.0f, true, pop.tracker.GetConnection(BEFORE, NEW_NODE_INDEX)});
        ConnectionStorage.push_back({NEW_NODE_INDEX, AFTER, Previous.Weight, true, pop.tracker.GetConnection(NEW_NODE_INDEX, AFTER)});
    }

    // ok mutate function:
    void EachNetwork::Mutate(Population& pop) {
        if(RandomChance(Config::NUDGEWEIGHT, network_rng)) NudgeWeights();
        if(RandomChance(Config::ADDCONNECTIONS, network_rng)) AddConnections(pop);
        if(RandomChance(Config::ADDNODE, network_rng)) AddHiddenNode(pop);
    }

    // ========= FOR EACH RUN OF THE GENERATIONS ======== //    
    void Population::startGen(Game& g) {
        g.Restart();

        g.dino.clear();
        for(int i = 0; i < Genomes.size(); i++) {
            g.dino.push_back({});
            Genomes[i].fitness = 0;
        }
    }

    // this calls every frame
    void Population::updateGen(Game& g) {
        // do a check to ensure that Genomes size is the same as the dino size
        if (Genomes.size() != g.dino.size()) {
            return;
        }

        int count = 0;
        for(int i = 0; i < Genomes.size(); i++) {
            if (!g.dino[i].alive) continue;

            count++;
            std::vector<float> Inputs = EncodersInput(g, g.dino[i]);
            std::vector<float> Outputs = Genomes[i].Activate(Inputs);

            // decision (this one may want to vary the value)
            if (Outputs[0] > Config::THRESHOLD_JUMP) g.dino[i].jump();
            if (Outputs[1] > 0.5) {
                g.dino[i].duck_pressed = true;
            }
            else {
                g.dino[i].duck_pressed = false;
            }
        }

        g._update();
        *aliveptr = count;

        for(int i = 0; i < Genomes.size(); i++) {
            if(g.dino[i].alive) {
                Genomes[i].fitness ++;
            }
        }
    }

    // a function to check if all are dead
    bool Population::checkAllDead(const Game& g) {
        for (const auto& d : g.dino) {
        if (d.alive) return false;
        }
        return true;
    }

    Population::Population(int size, unsigned seed) : rng(seed) {
        Genomes.reserve(size);
        for (int i = 0; i < size; i++) {
            Genomes.emplace_back(Config::AI_INPUTS.INPUTS, Config::AI_INPUTS.OUTPUTS, tracker, rng);
        }
    }

    // this is to ensure that networks crossover with one another and a child takes
    // connection from both parents.
    EachNetwork CrossOver(const EachNetwork& FitNetwork, const EachNetwork& OtherNetwork, std::mt19937* rng) {
        EachNetwork Child = FitNetwork;
        Child.fitness = 0.f;

        std::unordered_map<int, const Connection*> OtherGenes;
        // thio is the other parent
        for (const Connection& c : OtherNetwork.ConnectionStorage) {
            // store every connection inside the OtherGenes
            OtherGenes[c.innovation] = &c;
        }

        for (Connection& c : Child.ConnectionStorage) {
            auto ptr = OtherGenes.find(c.innovation);
            // if unable to find it than just take the fitter network ie. do nothing
            if (ptr == OtherGenes.end()) continue;

            const Connection* connector = ptr->second;

            // chance to either keep the fitter parents weight or the other weight
            if (RandomChance(0.5f, rng)) c.Weight = connector->Weight;
            if (!c.Enabled || !connector->Enabled) {
                // this happens when either the fitter or the random one is not enbaled
                c.Enabled = !RandomChance(0.75f, rng);
            }

        }
        return Child;

    }

    EachNetwork Population::NextGeneration() {
        int GenomesSize = Genomes.size();
        //if (Genomes.empty()) return; assume it is safe

        // sort best to worst fitness:
        std::sort(Genomes.begin(), Genomes.end(), [](
            const EachNetwork& n, const EachNetwork& m) {return n.fitness > m.fitness; });

        current_gen++;

        // the best one to return
        EachNetwork best = Genomes[0];


        // ensure there are at least 1 of the elite / parent in the pool
        int NumberOfElite = std::max(1, static_cast<int>(GenomesSize * Config::ELITE_UNCHANGED));
        int NumberOfParent = std::max(1, static_cast<int>(GenomesSize * Config::PARENT_UNCHANGED));

        // create the next generation vector (of Networks)
        std::vector<EachNetwork> NewGenomes;

        // ELITE
        for (int i = 0; i < NumberOfElite; i++) NewGenomes.push_back(Genomes[i]);
        
        // The rest of the parents:
        while(NewGenomes.size() < GenomesSize) {

            // get a random parent from the genomes:
            int rnd = RandomInt(0, NumberOfParent - 1, &rng);
            EachNetwork NewChild = Genomes[rnd];

            // have a ranodm hcance that it crosses over
            if(RandomChance(Config::CROSSOVER_RATE, &rng)) {
                int another = RandomInt(0, NumberOfParent - 1, &rng);
                if(rnd < another) NewChild = CrossOver(Genomes[rnd], Genomes[another], &rng);
                else NewChild = CrossOver(Genomes[another], Genomes[rnd], &rng);
            }

            NewChild.Mutate(*this);
            NewGenomes.push_back(std::move(NewChild));
        }
        Genomes = std::move(NewGenomes);

        return best;
     }

}








// ===== this is mainly for the displaying of the neural network ===== /
namespace NEAT {

    std::vector<int> EachNetwork::GetDepth() {
        // this should also include the bias
        std::vector<int> DepthMap(NodeStorage.size(), 0);

        // this in-degree check how many enabled arrow point towards the node:
        std::vector<int> InDegree(NodeStorage.size(), 0);
        for (const Connection& c : ConnectionStorage) {
            if(!c.Enabled) continue;
            int to = get_index(c.ToNode);
            if (to != -1) InDegree[to]++;
        }

        std::queue<int> q;
        for(int i = 0; i < NodeStorage.size(); i++) {
            if (InDegree[i] == 0) q.push(i);
        }

        while(!q.empty()) {
            int CurNode = q.front();
            q.pop();

            // check the connection
            for(const Connection& c : ConnectionStorage) {
                if (!c.Enabled) continue;
                if (get_index(c.FromNode) == CurNode) {
                    int NextNode = get_index(c.ToNode);
                    if(NextNode == -1) continue;
                    DepthMap[NextNode] = std::max(1 + DepthMap[CurNode], DepthMap[NextNode]);

                    // decrement the indegree:
                    InDegree[NextNode] --;
                    if (InDegree[NextNode] == 0) q.push(NextNode);
                }
            }
        }
        int maxNonOutput = 0;
        for (int i = 0; i < NodeStorage.size(); i++) {
            if (NodeStorage[i].type != NodeType::OUTPUT)
                maxNonOutput = std::max(maxNonOutput, DepthMap[i]);
        }
            
        for (int i = 0; i < NodeStorage.size(); i++) {
            if (NodeStorage[i].type == NodeType::OUTPUT)
                DepthMap[i] = maxNonOutput + 1;
        }
            

        // but at the end it will just be the max node
        return DepthMap;
    }
}