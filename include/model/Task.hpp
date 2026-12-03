#ifndef RTSCHED_MODEL_TASK_HPP
#define RTSCHED_MODEL_TASK_HPP

namespace rts {


typedef long long Tick;

struct Task{
    int id;
    Tick offset;
    Tick wcet;
    Tick period;
    Tick deadline;
    double utilization() const; //const so it wont change the Task object
};


} // namespace rts


#endif // RTSCHED_MODEL_TASK_HPP