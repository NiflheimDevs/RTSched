#include <iostream>
#include <vector>
#include <cmath>
#include <map>





// Phase1.End
#include "app/Cli.hpp"

int main(int argc, char** argv) {
    return rts::runCli(argc, argv);
}




// // Part7
// #include <string>
// #include "analysis/Analysis.hpp"
// #include "generator/TaskGenerator.hpp"
// #include "io/CsvIO.hpp"
// #include "io/Report.hpp"

// int main() {
//     rts::GeneratorConfig cfg;
//     rts::GenerationResult res = rts::generateTaskSet(cfg);
//     if (!res.ok) {
//         std::cout << "generation failed\n";
//         return 1;
//     }

//     // 1. report on screen
//     rts::Analysis a = rts::analyzeTaskSet(res.tasks);
//     rts::printReport(std::cout, res.tasks, a);

//     // 2. save
//     if (!rts::writeTaskSet("data/taskset.csv", res.tasks, cfg, res.attempts)) {
//         std::cout << "cannot write data/taskset.csv (does the data folder exist?)\n";
//         return 1;
//     }
//     std::cout << "\nSaved to data/taskset.csv\n";

//     // 3. read it back and check it is the same set
//     std::vector<rts::Task> loaded;
//     std::string error;
//     if (!rts::readTaskSet("data/taskset.csv", loaded, error)) {
//         std::cout << "read error: " << error << "\n";
//         return 1;
//     }
//     rts::Analysis b = rts::analyzeTaskSet(loaded);
//     std::cout << "Read back " << loaded.size() << " tasks, U = " << b.totalU << "\n";
//     return 0;
// }




// // Test 6
// #include "analysis/Analysis.hpp"
// #include "generator/TaskGenerator.hpp"

// int main() {
//     rts::GeneratorConfig cfg;
//     rts::GenerationResult res = rts::generateTaskSet(cfg);
//     if (!res.ok) {
//         std::cout << "generation failed\n";
//         return 1;
//     }

//     rts::Analysis a = rts::analyzeTaskSet(res.tasks);

//     std::cout << "ID\tC\tT\tU_i\t\tjobs/H\n";
//     for (size_t i = 0; i < res.tasks.size(); ++i) {
//         const auto& t = res.tasks[i];
//         std::cout << t.id << "\t" << t.wcet << "\t" << t.period << "\t"
//                   << t.utilization() << "\t" << a.jobsPerTask[i] << "\n";
//     }
//     std::cout << "total U     = " << a.totalU << "\n";
//     std::cout << "hyperperiod = " << a.hyperperiod << "\n";
//     std::cout << "total jobs  = " << a.totalJobs << "\n";
//     std::cout << "EDF         = " << (a.edfOk ? "schedulable" : "NOT schedulable") << "\n";
//     std::cout << "frame sizes =";
//     for (rts::Tick f : a.frameSizes) std::cout << " " << f;
//     std::cout << "\n";
//     return 0;
// }






// // Test part5(even the tests are written by ai now =[)
// #include "generator/TaskGenerator.hpp"
// int main() {
//     rts::GeneratorConfig cfg;            // defaults: n=10, U=0.60, seed=42, ...
//     rts::GenerationResult res = rts::generateTaskSet(cfg);

//     if (!res.ok) {
//         std::cout << "FAILED after " << res.attempts << " attempts\n";
//     } else {
//         double total = 0.0;
//         std::cout << "ID\tC\tT\tD\tU_i\n";
//         for (size_t i = 0; i < res.tasks.size(); ++i) {
//             const rts::Task& t = res.tasks[i];
//             std::cout << t.id << "\t" << t.wcet << "\t" << t.period << "\t"
//                       << t.deadline << "\t" << t.utilization() << "\n";
//             total += t.utilization();
//         }
//         std::cout << "total U = " << total << ", attempts = " << res.attempts << "\n";
//     }

//     std::map<std::string, int>::const_iterator it;
//     for (it = res.rejections.begin(); it != res.rejections.end(); ++it)
//         std::cout << "rejected " << it->second << "x: " << it->first << "\n";
//     return 0;
// }











//// Test Part4
// #include "generator/Periods.hpp"
// #include "generator/UUniFast.hpp"

// int main() {
//     std::vector<rts::Tick> cands = rts::periodCandidates(20, 100, 1200);
//     std::cout << "candidates:";
//     for (size_t i = 0; i < cands.size(); ++i) std::cout << " " << cands[i];
//     std::cout << "\n";

//     rts::Rng rng(42);
//     std::vector<rts::Tick> T = rts::drawPeriods(10, cands, rng);   // periods first
//     std::vector<double>    u = rts::uunifast(10, 0.60, rng);       // then utilizations

//     double total = 0.0;
//     std::cout << "ID\tT\tU_i\t\tC\treal U_i\n";
//     for (int i = 0; i < 10; ++i) {
//         rts::Tick C = static_cast<rts::Tick>(std::floor(u[i] * T[i] + 0.5));  // round
//         if (C < 1) C = 1;                                                   // C must be >= 1
//         double real = static_cast<double>(C) / T[i];
//         total += real;
//         std::cout << i + 1 << "\t" << T[i] << "\t" << u[i] << "\t" << C << "\t" << real << "\n";
//     }
//     std::cout << "total U = " << total << "\n";
//     return 0;
// }





// //Test Part3
// #include "generator/UUniFast.hpp"
// #include "util/Random.hpp"
// int main() {
//     rts::Rng rng(42);
//     std::vector<double> u = rts::uunifast(10, 0.60, rng);

//     double sum = 0.0;
//     for (int i = 0; i < 10; ++i) {
//         std::cout << "U" << i + 1 << " = " << u[i] << "\n";
//         sum += u[i];
//     }
//     std::cout << "sum = " << sum << "\n";
//     return 0;
// }






////Test Part2
// #include "util/Random.hpp"

// int main() {
//     rts::Rng rng(42);

//     std::cout << "uniform01: ";
//     for (int i = 0; i < 5; ++i)
//         std::cout << rng.uniform01() << " ";

//     std::cout << "\nperiods in [20,100]: ";
//     for (int i = 0; i < 5; ++i)
//         std::cout << rng.uniformInt(20, 100) << " ";

//     std::cout << "\n";
//     return 0;
// }

////TEST Part1
// #include "model/Task.hpp"
// int main() {
//     rts::Task tasks[3] = {
//         // id, offset, C, T, D
//         {1, 0,  9, 50, 50},
//         {2, 0, 12, 40, 40},
//         {3, 0,  3, 25, 25}
//     };

//     double total = 0.0;
//     for (int i = 0; i < 3; ++i) {
//         double u = tasks[i].utilization();
//         std::cout << "Task " << tasks[i].id << ": U = " << u << "\n";
//         total += u;
//     }
//     std::cout << "Total U = " << total << "\n";
//     return 0;
// }