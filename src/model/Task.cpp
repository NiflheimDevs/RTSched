#include "model/Task.hpp"

namespace rts{

    double Task::utilization() const {
        //ofc it would work retard cause im doing it after /
        // return (double)(wcet / period);
        return (double)(wcet) / (double)(period);
    }

}