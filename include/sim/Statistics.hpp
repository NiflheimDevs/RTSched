#ifndef RTSCHED_SIM_STATISTICS_HPP
#define RTSCHED_SIM_STATISTICS_HPP

#include <vector>
#include "model/Task.hpp"
#include "sim/Simulator.hpp"

namespace rts{
struct IdleInterval {
    Tick start;
    Tick end;
};

// The numbers Phase 2 has to report about one simulation run.
struct SimStats {
    int  totalJobs;
    int  completed;       // jobs that finished (on time or late)
    int  missed;          // jobs that missed their deadline
    int  preemptions;

    std::vector<IdleInterval> idleIntervals;
    Tick idleTime;        // sum of all idle intervals
    Tick busyTime;        // time spent running jobs
    double idleRatio;     // idle time / H * 100 (%)
    double observedU;     // busy time / H
};

SimStats computeStats(SimResult& res);

}


#endif