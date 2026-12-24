#include "app/Cli.hpp"

#include <cstdint>
#include <ctime>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include "analysis/Analysis.hpp"
#include "generator/TaskGenerator.hpp"
#include "io/CsvIO.hpp"
#include "io/Report.hpp"
#include "io/SimOutput.hpp"
#include "sim/Simulator.hpp"
#include "sim/Statistics.hpp"

namespace rts {

namespace {   // helpers only used in this file

void printUsage() {
    std::cout <<
        "Usage:\n"
        "  rtsched generate [options]   generate a task set, print the report, save the CSV\n"
        "  rtsched analyze --in FILE    load a saved task set and print its report\n"
        "  rtsched simulate [options]   schedule a saved task set with EDF over one hyperperiod\n"
        "  rtsched help                 show this text\n"
        "\n"
        "generate options:\n"
        "  --n N              number of tasks              (default 10)\n"
        "  --u U              target utilization           (default 0.60)\n"
        "  --tol X            accepted |U - target|        (default 0.02)\n"
        "  --tmin T           smallest period in ticks     (default 20)\n"
        "  --tmax T           largest period in ticks      (default 100)\n"
        "  --hyper-base H     periods are divisors of H    (default 1200)\n"
        "  --seed S           random seed 0..4294967295    (default: current time)\n"
        "  --max-attempts K   give up after K attempts     (default 1000)\n"
        "  --out FILE         output CSV                   (default data/taskset.csv)\n"
        "\n"
        "simulate options:\n"
        "  --in FILE          task set to schedule         (default data/taskset.csv)\n"
        "  --dir DIR          folder for the output files  (default data)\n"
        "                     writes schedule.csv, idle.csv and sim_report.txt\n";
}

// Text -> number. False if the text is not exactly one number ("12x" fails).
bool toLong(std::string text, long long& out) {
    std::istringstream in(text);
    in >> out;
    return !in.fail() && in.eof();
}

bool toDouble(std::string text, double& out) {
    std::istringstream in(text);
    in >> out;
    return !in.fail() && in.eof();
}

int cmdGenerate(int argc, char** argv) {
    GeneratorConfig cfg;
    cfg.seed = static_cast<std::uint32_t>(std::time(0));   // overwritten by --seed
    std::string outPath = "data/taskset.csv";

    // Options come in pairs: argv[i] = name, argv[i + 1] = value
    for (int i = 2; i < argc; i += 2) {
        std::string name = argv[i];
        if (i + 1 >= argc) {
            std::cout << "error: " << name << " needs a value\n";
            return 2;
        }
        std::string value = argv[i + 1];

        long long whole = 0;
        double real = 0.0;
        bool ok = true;

        if      (name == "--n")            { ok = toLong(value, whole);  cfg.n = static_cast<int>(whole); }
        else if (name == "--u")            { ok = toDouble(value, real); cfg.targetU = real; }
        else if (name == "--tol")          { ok = toDouble(value, real); cfg.tolerance = real; }
        else if (name == "--tmin")         { ok = toLong(value, whole);  cfg.tMin = whole; }
        else if (name == "--tmax")         { ok = toLong(value, whole);  cfg.tMax = whole; }
        else if (name == "--hyper-base")   { ok = toLong(value, whole);  cfg.hyperBase = whole; }
        else if (name == "--max-attempts") { ok = toLong(value, whole);  cfg.maxAttempts = static_cast<int>(whole); }
        else if (name == "--seed") {
            ok = toLong(value, whole) && whole >= 0 && whole <= 4294967295LL;
            cfg.seed = static_cast<std::uint32_t>(whole);
        }
        else if (name == "--out")          { outPath = value; }
        else {
            std::cout << "error: unknown option " << name << " (try: rtsched help)\n";
            return 2;
        }

        if (!ok) {
            std::cout << "error: " << name << " got an invalid value '" << value << "'\n";
            return 2;
        }
    }

    // Values that would make the generator meaningless
    if (cfg.n < 1 || cfg.targetU <= 0.0 || cfg.targetU > 1.0 || cfg.tolerance < 0.0 ||
        cfg.tMin < 1 || cfg.tMax < cfg.tMin || cfg.hyperBase < 1 || cfg.maxAttempts < 1) {
        std::cout << "error: need n >= 1, 0 < u <= 1, tol >= 0, 1 <= tmin <= tmax, "
                     "hyper-base >= 1, max-attempts >= 1\n";
        return 2;
    }

    // Allowed, but outside what the PDF recommends
    if (cfg.n < 10)         std::cout << "warning: the project asks for at least 10 tasks\n";
    if (cfg.targetU > 0.65) std::cout << "warning: base set target above 0.65 leaves little room for later phases\n";

    GenerationResult res = generateTaskSet(cfg);

    std::cout << "seed = " << cfg.seed << ", attempts = " << res.attempts << "\n";
    std::map<std::string, int>::iterator it;
    for (it = res.rejections.begin(); it != res.rejections.end(); ++it)
        std::cout << "rejected " << it->second << "x: " << it->first << "\n";

    if (!res.ok) {
        std::cout << "error: no valid task set found. Try another seed, a lower --u or a larger --tol.\n";
        return 1;
    }

    std::cout << "\n";
    Analysis a = analyzeTaskSet(res.tasks);
    printReport(std::cout, res.tasks, a);

    if (!writeTaskSet(outPath, res.tasks, cfg, res.attempts)) {
        std::cout << "error: cannot write " << outPath << " (does the folder exist?)\n";
        return 1;
    }
    std::cout << "\nSaved to " << outPath << "\n";
    return 0;
}

int cmdAnalyze(int argc, char** argv) {
    if (argc != 4 || std::string(argv[2]) != "--in") {
        std::cout << "usage: rtsched analyze --in FILE\n";
        return 2;
    }

    std::vector<Task> tasks;
    std::string error;
    if (!readTaskSet(argv[3], tasks, error)) {
        std::cout << "error: " << error << "\n";
        return 1;
    }

    Analysis a = analyzeTaskSet(tasks);
    printReport(std::cout, tasks, a);
    return 0;
}

int cmdSimulate(int argc, char** argv) {
    std::string inPath = "data/taskset.csv";
    std::string dir = "data";

    for (int i = 2; i < argc; i += 2) {
        std::string name = argv[i];
        if (i + 1 >= argc) {
            std::cout << "error: " << name << " needs a value\n";
            return 2;
        }
        std::string value = argv[i + 1];

        if      (name == "--in")  inPath = value;
        else if (name == "--dir") dir = value;
        else {
            std::cout << "error: unknown option " << name << " (try: rtsched help)\n";
            return 2;
        }
    }

    std::vector<Task> tasks;
    std::string error;
    if (!readTaskSet(inPath, tasks, error)) {
        std::cout << "error: " << error << "\n";
        return 1;
    }

    SimResult res = simulateEdf(tasks);
    SimStats st = computeStats(res);

    // Full report and the two CSV files
    std::string schedulePath = dir + "/schedule.csv";
    std::string idlePath     = dir + "/idle.csv";
    std::string reportPath   = dir + "/sim_report.txt";

    std::ofstream report(reportPath.c_str());
    if (!report || !writeScheduleCsv(schedulePath, res) || !writeIdleCsv(idlePath, st)) {
        std::cout << "error: cannot write to folder " << dir << " (does it exist?)\n";
        return 1;
    }
    printSimReport(report, tasks, res, st, -1);

    // Short report on screen
    printSimReport(std::cout, tasks, res, st, 10);
    std::cout << "\nWrote " << schedulePath << ", " << idlePath << ", " << reportPath << "\n";
    if (st.missed > 0)
        std::cout << "WARNING: " << st.missed << " deadline miss(es)\n";
    return 0;
}

} // namespace

int runCli(int argc, char** argv) {
    if (argc < 2) {
        printUsage();
        return 2;
    }

    std::string command = argv[1];
    if (command == "generate") return cmdGenerate(argc, argv);
    if (command == "analyze")  return cmdAnalyze(argc, argv);
    if (command == "simulate") return cmdSimulate(argc, argv);
    if (command == "help")     { printUsage(); return 0; }

    std::cout << "error: unknown command " << command << "\n\n";
    printUsage();
    return 2;
}

} // namespace rts