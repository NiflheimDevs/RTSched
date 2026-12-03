//Test Part2
#include <iostream>
#include "util/Random.hpp"

int main() {
    rts::Rng rng(42);

    std::cout << "uniform01: ";
    for (int i = 0; i < 5; ++i)
        std::cout << rng.uniform01() << " ";

    std::cout << "\nperiods in [20,100]: ";
    for (int i = 0; i < 5; ++i)
        std::cout << rng.uniformInt(20, 100) << " ";

    std::cout << "\n";
    return 0;
}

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