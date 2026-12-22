#include "model/Job.hpp"

#include <algorithm>

namespace rts {

bool releasedEarlier(Job a, Job b){
    if(a.release != b.release)          return a.release < b.release;
    if(a.absDeadline != b.absDeadline)  return a.absDeadline < b.absDeadline;
    return a.taskId < b.taskId;
}

std::vector<Job> generateJobs(std::vector<Task>& tasks, Tick H) {
    std::vector<Job> jobs;

    for (Task& t : tasks) {
        int k = 0;
        for (Tick r = t.offset; r < H; r += t.period) {
            Job j;
            j.taskId      = t.id;
            j.index       = k;
            j.release     = r;
            j.absDeadline = r + t.deadline;
            j.wcet        = t.wcet;
            j.remaining   = t.wcet;
            j.finish      = -1;
            j.missed      = false;
            jobs.push_back(j);
            ++k;
        }
    }

    std::sort(jobs.begin(), jobs.end(), releasedEarlier);
    return jobs;
}

}