#ifndef RTSCHED_ANALYSIS_ANALYSIS_HPP
#define RTSCHED_ANALYSIS_ANALYSIS_HPP

#include <vector>
#include "model/Task.hpp"

namespace rts {

// Everything Phase 1 has to report about a task set
struct Analysis {
    double                 totalU;
    Tick                   hyperperiod;   // -1 if too large
    std::vector<long long> jobsPerTask;   // H / T_i
    long long              totalJobs;
    bool                   edfOk;
    std::vector<Tick>      frameSizes;
};

Analysis analyzeTaskSet(std::vector<Task>& tasks);

} // namespace rts

#endif