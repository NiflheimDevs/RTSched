#include "io/Report.hpp"

#include <iomanip>

namespace rts {

void printReport(std::ostream& out, std::vector<Task>& tasks, Analysis& a) {
    out << std::fixed << std::setprecision(4);

    // Task table
    out << "Task table (times in ticks)\n";
    out << std::setw(4) << "ID" << std::setw(6) << "C" << std::setw(6) << "T"
        << std::setw(6) << "D" << std::setw(10) << "U_i" << std::setw(9) << "share"
        << std::setw(9) << "jobs/H" << "\n";

    for (size_t i = 0; i < tasks.size(); ++i) {
        Task& t = tasks[i];
        double share = 100.0 * t.utilization() / a.totalU;   // % of total U
        out << std::setw(4) << t.id << std::setw(6) << t.wcet << std::setw(6) << t.period
            << std::setw(6) << t.deadline << std::setw(10) << t.utilization()
            << std::setw(8) << std::setprecision(1) << share << "%"
            << std::setw(9) << a.jobsPerTask[i] << std::setprecision(4) << "\n";
    }

    // Totals
    out << "\nTotal utilization U = " << a.totalU << "\n";
    out << "Hyperperiod H       = " << a.hyperperiod << "\n";
    out << "Jobs in H           = " << a.totalJobs << "\n";
    out << "EDF                 = " << (a.edfOk ? "schedulable (U <= 1)" : "NOT schedulable (U > 1)") << "\n";

    // Cyclic executive
    out << "Valid frame sizes   =";
    if (a.frameSizes.empty()) out << " none (jobs would have to be split)";
    for (Tick f : a.frameSizes) out << " " << f;
    out << "\n";
}

} // namespace rts