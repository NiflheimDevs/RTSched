#ifndef RTSCHED_MODEL_JOB_HPP
#define RTSCHED_MODEL_JOB_HPP

#include <vector>
#include "model/Task.hpp"

namespace rts{

struct Job
{
    int taskId;
    int index;          // k = 0, 1, 2, ...
    Tick release;       // r = O_i + k * T_i
    Tick absDeadline;   // d = r + D_i
    Tick wcet;          // C_i
    Tick remaining;     // execution time still needed (starts at C_i)
    Tick finish;        // completion time, -1 while not finished
    bool missed;
};

std::vector<Job> generateJobs(std::vector<Task>& tasks, Tick H);

}



#endif