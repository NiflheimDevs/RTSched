#include "io/SimOutput.hpp"

#include <fstream>
#include <iomanip>

namespace rts {

bool writeScheduleCsv(std::string path, SimResult& res) {
    std::ofstream out(path.c_str());
    if (!out) return false;

    out << "start,end,duration,task,job,status\n";
    for (Segment& s : res.segments) {
        out << s.start << "," << s.end << "," << s.end - s.start << ",";
        if (s.idle) out << "-,-,IDLE\n";
        else        out << s.taskId << "," << s.jobIndex << ",RUN\n";
    }
    return true;
}

bool writeIdleCsv(std::string path, SimStats& st) {
    std::ofstream out(path.c_str());
    if (!out) return false;

    out << "start,end,duration\n";
    for (IdleInterval& g : st.idleIntervals)
        out << g.start << "," << g.end << "," << g.end - g.start << "\n";
    return true;
}

void printSimReport(std::ostream& out, std::vector<Task>& tasks,
                    SimResult& res, SimStats& st, int maxRows) {
    double U = totalUtilization(tasks);
    out << std::fixed << std::setprecision(4);

    // Schedulability analysis
    out << "Algorithm           = preemptive EDF (ties: earlier release, then lower task id)\n";
    out << "Task set U          = " << U << "\n";
    out << "EDF test (D = T)    = " << (U <= 1.0 ? "U <= 1, schedulable" : "U > 1, NOT schedulable") << "\n";
    out << "Hyperperiod H       = " << res.H << "\n\n";

    // Summary
    out << "Jobs                = " << st.totalJobs << "\n";
    out << "Completed           = " << st.completed << "\n";
    out << "Deadline misses     = " << st.missed << "\n";
    out << "Preemptions         = " << st.preemptions << "\n";
    out << "Busy time           = " << st.busyTime << "\n";
    out << "Idle time           = " << st.idleTime << "\n";
    out << "Idle ratio          = " << std::setprecision(2) << st.idleRatio << " %\n";
    out << "Observed U          = " << std::setprecision(4) << st.observedU << "\n\n";

    // Idle intervals
    out << "Idle intervals (" << st.idleIntervals.size() << ")\n";
    out << std::setw(8) << "start" << std::setw(8) << "end" << std::setw(10) << "duration" << "\n";
    int rows = 0;
    for (IdleInterval& g : st.idleIntervals) {
        if (maxRows != -1 && rows == maxRows) {
            out << "  ... (" << st.idleIntervals.size() - rows << " more rows in idle.csv)\n";
            break;
        }
        out << std::setw(8) << g.start << std::setw(8) << g.end
            << std::setw(10) << g.end - g.start << "\n";
        ++rows;
    }
    out << "\n";

    // Schedule table
    out << "Schedule (" << res.segments.size() << " segments)\n";
    out << std::setw(8) << "start" << std::setw(8) << "end" << std::setw(8) << "task"
        << std::setw(8) << "job" << "  status\n";
    rows = 0;
    for (Segment& s : res.segments) {
        if (maxRows != -1 && rows == maxRows) {
            out << "  ... (" << res.segments.size() - rows << " more rows in schedule.csv)\n";
            break;
        }
        out << std::setw(8) << s.start << std::setw(8) << s.end;
        if (s.idle) out << std::setw(8) << "-" << std::setw(8) << "-" << "  IDLE\n";
        else        out << std::setw(8) << s.taskId << std::setw(8) << s.jobIndex << "  RUN\n";
        ++rows;
    }
}

} 