#include "analysis/Schedulability.hpp"

namespace rts {

bool edfSchedulable(std::vector<Task>& tasks) {
    return totalUtilization(tasks) <= 1.0;
}

} // namespace rts