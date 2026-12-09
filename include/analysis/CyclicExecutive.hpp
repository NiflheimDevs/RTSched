#ifndef RTSCHED_ANALYSIS_CYCLICEXECUTIVE_HPP
#define RTSCHED_ANALYSIS_CYCLICEXECUTIVE_HPP

#include <vector>
#include "model/Task.hpp"

namespace rts {

// All frame sizes f that satisfy the three cyclic-executive conditions:
//   (1) f >= max C_i
//   (2) f divides at least one T_i
//   (3) 2f - gcd(T_i, f) <= D_i for every task
std::vector<Tick> validFrameSizes(std::vector<Task>& tasks);

} // namespace rts

#endif