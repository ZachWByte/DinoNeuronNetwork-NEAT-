#pragma once
#include "game.hpp"
#include <vector>
#include <map>
#include <random>
#include <unordered_set>
#include <queue>

namespace NEAT {
    struct Population;
    struct EachNetwork;

    // nice RNG i can use
    float RandomFloat(float min, float max, std::mt19937* rng);
    int RandomInt(int min, int max, std::mt19937* rng);
    bool RandomChance(float prob, std::mt19937* rng);

    // encoder
    std::vector<float> EncodersInput(const Game& game, const Dino& dino);

    // types of Node
    enum class NodeType {INPUT, BIAS, OUTPUT, HIDDEN};

    // neuron:
    struct Node {
        int id; // this is the id for the particular node (unique)
        NodeType type;

        Node(int ID, NodeType TYPE) : id(ID), type(TYPE) {};
    };

    // link between Nodes and Nodes
    struct Connection {
        int FromNode;
        int ToNode;
        float Weight;
        bool Enabled = true;
        // global ID: same link
        int innovation;

        Connection(int From, int To, float W, bool ENAB, int INN) : FromNode(From), 
            ToNode(To), Weight(W), Enabled(ENAB), innovation(INN) {};
    };

    // this is to track the IDs this is for the entire population:
    struct InnovationTracker {
        int nextNodeId = 0;
        int nextInnovation = 0;
        
        // key: (from Node, to Node) --> Connection Number
        std::map<std::pair<int, int>, int> ConnectionIds;

        // this is mainly for splitting
        // supposed i have A -> B that split: what id did the new node obtain
        std::map<std::pair<int, int>, int> SplitIds;

        int GetConnection(int from, int to);
        int GetNodeId(int from, int to);
    };

     // this stores the etnire 
    struct Population {
        InnovationTracker tracker; // every one will refer to this particular tracker
        std::vector<EachNetwork> Genomes;
        std::mt19937 rng;

        int* aliveptr = nullptr; // this is to keep track of the alive for the outer stats

        // to run each generation
        void startGen(Game& g);
        void updateGen(Game& g);

        bool checkAllDead(const Game& g);

        // constructo to create the Population
        Population(int size, unsigned seed);

        // this builds the next generation
        EachNetwork NextGeneration();
        int current_gen = 0;
    };

    

    // this is the entire Network:
    struct EachNetwork {
        // this store all the Nodes:
        std::vector<Node> NodeStorage;
        std::vector<Connection> ConnectionStorage;
        std::mt19937* network_rng = nullptr; // pointer to the main

        // this store the rng present in the 
        float fitness = 0.f;

        EachNetwork(int numInputs, int numOutputs, InnovationTracker& tracker, std::mt19937& rng);

        // write an activation function here:
        int get_index(int node_id);
        float calculate(int id, std::vector<float>& value);

        // value keeps track of what weights has already been calculated
        bool ReadyToCalculate(int id, std::vector<float>& value);

        std::vector<float> Activate(const std::vector<float> &inputs);

        // helper functions
        bool CheckConnections(int from, int to);
        bool CheckReachable(int from, int to);

        // Mutation Functions:
        // this will slightly alter the weight
        void NudgeWeights(float MutAmount = 0.1f, float MutChance = 0.9f); 

        // this will add a connection
        void AddConnections(Population& pop);

        // this will add a hiddne Node
        void AddHiddenNode(Population& pop);

        // this is to mutate the particular function
        void Mutate(Population& pop);

        // this is mainly for the display of the neural network
        std::vector<int> GetDepth();
    };

    // this is the crossover
    EachNetwork CrossOver(const EachNetwork& FitNetwork, const EachNetwork& OtherNetwork, std::mt19937* rng);
   
}