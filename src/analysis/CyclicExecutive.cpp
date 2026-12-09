#include "analysis/CyclicExecutive.hpp"

#include "util/MathUtil.hpp"


//IDK this myself gotta read this shit later
namespace rts {

std::vector<Tick> validFrameSizes(std::vector<Task>& tasks) {
    std::vector<Tick> frames;
    if (tasks.empty()) return frames;

    Tick maxC = 0;
    Tick minD = tasks[0].deadline;
    for (Task& t : tasks) {
        if (t.wcet > maxC)     maxC = t.wcet;
        if (t.deadline < minD) minD = t.deadline;
    }

    // (1) gives the lower bound. (3) can never hold for f > min D,
    // so that is the upper bound.
    for (Tick f = maxC; f <= minD; ++f) {
        bool dividesSomePeriod = false;               // (2)
        for (Task& t : tasks)
            if (t.period % f == 0) dividesSomePeriod = true;
        if (!dividesSomePeriod) continue;

        bool fitsAllDeadlines = true;                 // (3)
        for (Task& t : tasks)
            if (2 * f - gcd(t.period, f) > t.deadline) fitsAllDeadlines = false;
        if (!fitsAllDeadlines) continue;

        frames.push_back(f);
    }
    return frames;
}

} // namespace rts