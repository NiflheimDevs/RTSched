#ifndef RTSCHED_IO_SIMOUTPUT_HPP
#define RTSCHED_IO_SIMOUTPUT_HPP

#include <ostream>
#include <string>
#include <vector>
#include "model/Task.hpp"
#include "sim/Simulator.hpp"
#include "sim/Statistics.hpp"

namespace rts {

// schedule.csv: one row per segment
//   start,end,duration,task,job,status      (status = RUN or IDLE)
bool writeScheduleCsv(std::string path, SimResult& res);

// idle.csv: one row per idle interval
//   start,end,duration
bool writeIdleCsv(std::string path, SimStats& st);

// Text report: schedulability analysis, summary numbers, idle intervals
// and the schedule table. maxRows limits the tables (-1 = every row).
void printSimReport(std::ostream& out, std::vector<Task>& tasks,
                    SimResult& res, SimStats& st, int maxRows);

} // namespace rts

#endif