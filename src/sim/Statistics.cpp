#include "sim/Statistics.hpp"

namespace rts{

SimStats computeStats(SimResult& res){
    SimStats st;
    st.totalJobs   = static_cast<int>(res.jobs.size());
    st.completed   = 0;
    st.missed      = 0;
    st.preemptions = res.preemptions;
    st.idleTime    = 0;
    st.busyTime    = 0;

    // Jobs: finished? missed?
    for (Job& j : res.jobs) {
        if (j.finish != -1) ++st.completed;
        if (j.missed)       ++st.missed;
    }

    // Segments: split the timeline into busy and idle time
    for (Segment& s : res.segments) {
        Tick length = s.end - s.start;
        if (s.idle) {
            IdleInterval gap = {s.start, s.end};
            st.idleIntervals.push_back(gap);
            st.idleTime += length;
        } else {
            st.busyTime += length;
        }
    }

    st.idleRatio = 100.0 * st.idleTime / res.H;
    st.observedU = (double)(st.busyTime) / res.H;
    return st;
}



}