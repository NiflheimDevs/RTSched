#include <iostream>
#include <vector>



//Test Part3
#include "generator/UUniFast.hpp"
#include "util/Random.hpp"
int main() {
    rts::Rng rng(42);
    std::vector<double> u = rts::uunifast(10, 0.60, rng);

    double sum = 0.0;
    for (int i = 0; i < 10; ++i) {
        std::cout << "U" << i + 1 << " = " << u[i] << "\n";
        sum += u[i];
    }
    std::cout << "sum = " << sum << "\n";
    return 0;
}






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