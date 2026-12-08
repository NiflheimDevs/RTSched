#include "analysis/Analysis.hpp"

#include "analysis/CyclicExecutive.hpp"
#include "analysis/Schedulability.hpp"
#include "util/MathUtil.hpp"

namespace rts {

Analysis analyzeTaskSet(std::vector<Task>& tasks) {
    Analysis a;
    a.totalU      = totalUtilization(tasks);
    a.hyperperiod = hyperperiod(tasks);
    a.totalJobs   = 0;

    if (a.hyperperiod != -1) {
        for (Task& t : tasks) {
            long long jobs = a.hyperperiod / t.period;
            a.jobsPerTask.push_back(jobs);
            a.totalJobs += jobs;
        }
    }

    a.edfOk      = edfSchedulable(tasks);
    a.frameSizes = validFrameSizes(tasks);
    return a;
}

} // namespace rts