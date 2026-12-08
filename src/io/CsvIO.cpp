#include "io/CsvIO.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>

namespace rts {

namespace {
// Builds "line N: <message>". (std::to_string is missing in some MinGW versions.)
std::string lineError(int lineNo, std::string message) {
    std::ostringstream msg;
    msg << "line " << lineNo << ": " << message;
    return msg.str();
}
} // namespace

bool writeTaskSet(std::string path, std::vector<Task>& tasks,
                  GeneratorConfig& cfg, int attempts) {
    std::ofstream out(path.c_str());
    if (!out) return false;

    out << "# RTSched task set\n";
    out << "# seed=" << cfg.seed << "\n";
    out << "# n=" << cfg.n << "\n";
    out << "# u_target=" << cfg.targetU << "\n";
    out << "# tolerance=" << cfg.tolerance << "\n";
    out << "# t_min=" << cfg.tMin << "\n";
    out << "# t_max=" << cfg.tMax << "\n";
    out << "# hyper_base=" << cfg.hyperBase << "\n";
    out << "# attempts=" << attempts << "\n";

    out << "id,offset,C,T,D,U\n";
    for (Task& t : tasks) {
        out << t.id << "," << t.offset << "," << t.wcet << "," << t.period << ","
            << t.deadline << "," << std::fixed << std::setprecision(6)
            << t.utilization() << "\n";
    }
    return true;
}

bool readTaskSet(std::string path, std::vector<Task>& tasks, std::string& error) {
    std::ifstream in(path.c_str());
    if (!in) {
        error = "cannot open " + path;
        return false;
    }

    tasks.clear();
    std::string line;
    bool headerSkipped = false;
    int lineNo = 0;

    while (std::getline(in, line)) {
        ++lineNo;
        if (line.empty() || line[0] == '#') continue;            // comments / blank lines
        if (!headerSkipped) { headerSkipped = true; continue; }  // "id,offset,C,T,D,U"

        // "1,0,5,50,50,0.1" -> "1 0 5 50 50 0.1", then read the numbers with >>
        for (char& c : line)
            if (c == ',') c = ' ';
        std::istringstream fields(line);

        Task t;
        fields >> t.id >> t.offset >> t.wcet >> t.period >> t.deadline;
        if (fields.fail()) {
            error = lineError(lineNo, "expected id,offset,C,T,D");
            return false;
        }
        if (t.wcet < 1 || t.period < 1 || t.wcet > t.deadline) {
            error = lineError(lineNo, "need C >= 1, T >= 1 and C <= D");
            return false;
        }
        tasks.push_back(t);
    }

    if (tasks.empty()) {
        error = path + " contains no tasks";
        return false;
    }
    return true;
}

} // namespace rts