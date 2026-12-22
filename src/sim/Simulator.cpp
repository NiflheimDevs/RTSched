#include "sim/Simulator.hpp"

#include <cstddef>
#include "util/MathUtil.hpp"

namespace rts{

// EDF priority: true if job a should run before job b.
bool higherPriority(Job& a, Job& b) {
    if (a.absDeadline != b.absDeadline) return a.absDeadline < b.absDeadline;
    if (a.release != b.release)         return a.release < b.release;
    return a.taskId < b.taskId;
}

// Adds [start, end) to the schedule. If it directly continues the last
// segment with the same job (or idle), the last segment is extended instead.
void addSegment(std::vector<Segment>& segs, Tick start, Tick end, bool idle, int taskId, int jobIndex) {
    if (!segs.empty()) {
        Segment& last = segs.back();
        if (last.end == start && last.idle == idle &&
            last.taskId == taskId && last.jobIndex == jobIndex) {
            last.end = end;
            return;
        }
    }
    Segment s = {start, end, idle, taskId, jobIndex};
    segs.push_back(s);
}





SimResult simulateEdf(std::vector<Task>& tasks) {
    SimResult res;
    res.H = hyperperiod(tasks);
    res.jobs = generateJobs(tasks, res.H);
    res.preemptions = 0;

    std::vector<Job>& jobs = res.jobs;
    std::vector<std::size_t> ready;   // indices (into jobs) of released, unfinished jobs
    std::size_t nextRelease = 0;      // index of the next job that has not been released yet
    int running = -1;                 // job that ran in the previous step, -1 if none
    Tick t = 0;

    while (t < res.H) {
        // 1. Release every job whose release time has come
        while (nextRelease < jobs.size() && jobs[nextRelease].release <= t) {
            ready.push_back(nextRelease);
            ++nextRelease;
        }

        // Time of the next event that could change the decision
        Tick nextEvent = res.H;
        if (nextRelease < jobs.size() && jobs[nextRelease].release < nextEvent)
            nextEvent = jobs[nextRelease].release;

        // 2. Nothing ready: idle until the next release
        if (ready.empty()) {
            addSegment(res.segments, t, nextEvent, true, 0, -1);
            running = -1;
            t = nextEvent;
            continue;
        }

        // 3. Pick the ready job with the earliest deadline
        std::size_t best = 0;
        for (std::size_t i = 1; i < ready.size(); ++i)
            if (higherPriority(jobs[ready[i]], jobs[ready[best]]))
                best = i;
        int chosen = static_cast<int>(ready[best]);
        Job& job = jobs[chosen];

        // 4. Preemption: a different job takes over while the previous one is unfinished
        if (running != -1 && running != chosen && jobs[running].remaining > 0)
            ++res.preemptions;

        // 5. Run until the job finishes or the next release, whichever comes first
        Tick end = t + job.remaining;
        if (nextEvent < end) end = nextEvent;

        addSegment(res.segments, t, end, false, job.taskId, job.index);
        job.remaining -= end - t;
        t = end;
        running = chosen;

        // 6. Finished? Record it and take it out of the ready list
        if (job.remaining == 0) {
            job.finish = t;
            job.missed = job.finish > job.absDeadline;
            ready[best] = ready.back();
            ready.pop_back();
        }
    }

    // 7. Jobs still unfinished at H whose deadline has passed are misses
    for (Job& j : jobs)
        if (j.remaining > 0 && j.absDeadline <= res.H)
            j.missed = true;

    return res;
}


} // namespace rts
