#ifndef RTSCHED_IO_REPORT_HPP
#define RTSCHED_IO_REPORT_HPP

#include <ostream>
#include <vector>
#include "analysis/Analysis.hpp"
#include "model/Task.hpp"

namespace rts {

// Prints the Phase 1 report. `out` can be std::cout or an open file.
void printReport(std::ostream& out, std::vector<Task>& tasks, Analysis& a);

} // namespace rts

#endif