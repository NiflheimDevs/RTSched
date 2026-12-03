#include <iostream>
#include "model/Task.hpp"

int main() {
    rts::Task tasks[3] = {
        // id, offset, C, T, D
        {1, 0,  9, 50, 50},
        {2, 0, 12, 40, 40},
        {3, 0,  3, 25, 25}
    };

    double total = 0.0;
    for (int i = 0; i < 3; ++i) {
        double u = tasks[i].utilization();
        std::cout << "Task " << tasks[i].id << ": U = " << u << "\n";
        total += u;
    }
    std::cout << "Total U = " << total << "\n";
    return 0;
}