#ifndef RTSCHED_SIM_SIMULATOR_HPP
#define RTSCHED_SIM_SIMULATOR_HPP

#include <vector>
#include "model/Job.hpp"
#include "model/Task.hpp"

namespace rts{

struct Segment{
    Tick start;
    Tick end;
    bool idle;
    int taskId;
    int jobIndex;
};

// Everything the simulation produced.
struct SimResult {
    Tick                 H;
    std::vector<Job>     jobs;         // with finish times and missed flags filled in
    std::vector<Segment> segments;     // in time order, covering [0, H)
    int                  preemptions;
};

// Preemptive EDF on one core over [0, H).
// Ties on deadline: earlier release first, then lower task id.
SimResult simulateEdf(std::vector<Task>& tasks);
//Each loop iteration: (1) release the jobs whose time has come → find nextEvent (the next release, or H) 
// → (2) if nothing is ready, idle until nextEvent 
//→ (3) otherwise pick the earliest deadline 
//→ (4) count a preemption if a different, unfinished job was running 
//→ (5) run until it finishes or nextEvent 
//→ (6) if it finished, remove it from ready.
}

#endif