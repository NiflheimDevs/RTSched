#include <iostream>
#include <vector>
#include <cmath>
#include <map>
#include <string>

//Phase2_Part6(part5 was gannt chart gen)
#include "app/Cli.hpp"

int main(int argc, char** argv) {
    return rts::runCli(argc, argv);
}




// //Phase2_Part4
// #include <fstream>
// #include <iostream>
// #include <string>
// #include <vector>
// #include "io/CsvIO.hpp"
// #include "io/SimOutput.hpp"
// #include "sim/Simulator.hpp"
// #include "sim/Statistics.hpp"

// int main(int argc, char** argv) {
//     std::string path = "data/taskset.csv";
//     if (argc > 1) path = argv[1];

//     std::vector<rts::Task> tasks;
//     std::string error;
//     if (!rts::readTaskSet(path, tasks, error)) {
//         std::cout << "read error: " << error << "\n";
//         return 1;
//     }

//     rts::SimResult res = rts::simulateEdf(tasks);
//     rts::SimStats st = rts::computeStats(res);

//     // Short version on screen, full version in a file
//     rts::printSimReport(std::cout, tasks, res, st, 10);

//     std::ofstream report("data/sim_report.txt");
//     rts::printSimReport(report, tasks, res, st, -1);

//     if (!rts::writeScheduleCsv("data/schedule.csv", res) ||
//         !rts::writeIdleCsv("data/idle.csv", st)) {
//         std::cout << "cannot write the output files\n";
//         return 1;
//     }
//     std::cout << "\nWrote data/schedule.csv, data/idle.csv, data/sim_report.txt\n";
//     return 0;
// }


// //Phase2_Part3
// #include "io/CsvIO.hpp"
// #include "model/Task.hpp"
// #include "sim/Simulator.hpp"
// #include "sim/Statistics.hpp"
// int main(int argc, char** argv) {
//     std::string path = "data/taskset.csv";
//     if (argc > 1) path = argv[1];

//     std::vector<rts::Task> tasks;
//     std::string error;
//     if (!rts::readTaskSet(path, tasks, error)) {
//         std::cout << "read error: " << error << "\n";
//         return 1;
//     }

//     rts::SimResult res = rts::simulateEdf(tasks);
//     rts::SimStats st = rts::computeStats(res);

//     std::cout << "jobs          = " << st.totalJobs << "\n";
//     std::cout << "completed     = " << st.completed << "\n";
//     std::cout << "missed        = " << st.missed << "\n";
//     std::cout << "preemptions   = " << st.preemptions << "\n";
//     std::cout << "busy time     = " << st.busyTime << "\n";
//     std::cout << "idle time     = " << st.idleTime << " (" << st.idleRatio << "%)\n";
//     std::cout << "observed U    = " << st.observedU
//               << "  (task set U = " << rts::totalUtilization(tasks) << ")\n";
//     std::cout << "idle intervals: " << st.idleIntervals.size() << "\n";
//     for (std::size_t i = 0; i < st.idleIntervals.size() && i < 5; ++i) {
//         rts::IdleInterval& g = st.idleIntervals[i];
//         std::cout << "  [" << g.start << ", " << g.end << ")  length " << g.end - g.start << "\n";
//     }
//     return 0;
// }

// //Phase2_Part2
// #include "io/CsvIO.hpp"
// #include "sim/Simulator.hpp"

// int main(int argc, char** argv) {
//     std::string path = "data/taskset.csv";
//     if (argc > 1) path = argv[1];

//     std::vector<rts::Task> tasks;
//     std::string error;
//     if (!rts::readTaskSet(path, tasks, error)) {
//         std::cout << "read error: " << error << "\n";
//         return 1;
//     }

//     rts::SimResult res = rts::simulateEdf(tasks);

//     std::cout << "start\tend\twho\n";
//     for (std::size_t i = 0; i < res.segments.size() && i < 15; ++i) {
//         rts::Segment& s = res.segments[i];
//         std::cout << s.start << "\t" << s.end << "\t";
//         if (s.idle) std::cout << "idle\n";
//         else        std::cout << "T" << s.taskId << " job " << s.jobIndex << "\n";
//     }

//     rts::Tick busy = 0;
//     for (rts::Segment& s : res.segments)
//         if (!s.idle) busy += s.end - s.start;

//     int done = 0, missed = 0;
//     for (rts::Job& j : res.jobs) {
//         if (j.finish != -1) ++done;
//         if (j.missed) ++missed;
//     }

//     std::cout << "segments = " << res.segments.size()
//               << ", busy = " << busy << " of " << res.H
//               << ", finished = " << done << ", missed = " << missed
//               << ", preemptions = " << res.preemptions << "\n";
//     return 0;
// }



//// Phase2_Part1
// #include "io/CsvIO.hpp"
// #include "model/Job.hpp"
// #include "util/MathUtil.hpp"

// int main() {
//     std::vector<rts::Task> tasks;
//     std::string error;
//     if (!rts::readTaskSet("data/taskset.csv", tasks, error)) {
//         std::cout << "read error: " << error << "\n";
//         return 1;
//     }

//     rts::Tick H = rts::hyperperiod(tasks);
//     std::vector<rts::Job> jobs = rts::generateJobs(tasks, H);

//     std::cout << "H = " << H << ", jobs = " << jobs.size() << "\n";
//     std::cout << "task\tk\trelease\tdeadline\tC\n";
//     for (size_t i = 0; i < 12; ++i) {
//         rts::Job& j = jobs[i];
//         std::cout << j.taskId << "\t" << j.index << "\t" << j.release << "\t"
//                   << j.absDeadline << "\t\t" << j.wcet << "\n";
//     }
//     rts::Job& last = jobs.back();
//     std::cout << "last: task " << last.taskId << ", k = " << last.index
//               << ", release " << last.release << ", deadline " << last.absDeadline << "\n";
//     return 0;
// }



// Phase1.End
// #include "app/Cli.hpp"

// int main(int argc, char** argv) {
//     return rts::runCli(argc, argv);
// }

