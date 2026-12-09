#ifndef RTSCHED_ANALYSIS_SCHEDULABILITY_HPP
#define RTSCHED_ANALYSIS_SCHEDULABILITY_HPP

#include <vector>
#include "model/Task.hpp"

namespace rts {

// Preemptive EDF on one core with D_i = T_i:
// schedulable if and only if U <= 1 (Liu & Layland, 1973).
bool edfSchedulable(std::vector<Task>& tasks);

} // namespace rts

#endif