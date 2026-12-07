#ifndef RTSCHED_GENERATOR_TASKGENERATOR_HPP
#define RTSCHED_GENERATOR_TASKGENERATOR_HPP

#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include "model/Task.hpp"


namespace rts{

// Inputs of the generator
struct GeneratorConfig{
    int             n           = 10;
    double          targetU     = 0.6;
    double          tolerance   = 0.02;
    Tick            tMin        = 20;
    Tick            tMax        = 100;
    Tick            hyperBase   = 1200;
    std::uint32_t   seed        = 42;
    int             maxAttempts = 1000;
};

struct GenerationResult{
    bool                        ok = false;
    std::vector<Task>           tasks;
    int                         attempts = 0;
    std::map<std::string, int>  rejections;
};

GenerationResult generateTaskSet(GeneratorConfig& cfg);

}

#endif