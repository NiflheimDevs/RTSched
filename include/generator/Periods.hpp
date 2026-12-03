#ifndef RTSCHED_GENERATOR_PERIODS_HPP
#define RTSCHED_GENERATOR_PERIODS_HPP

#include <vector>
#include "model/Task.hpp"
#include "util/Random.hpp"

namespace rts{

//all values in [tMin, tMax] that divide hyperbase
std::vector<Tick> periodCandidates(Tick tMin, Tick tMax, Tick hyperBase);
//choosing among those
std::vector<Tick> drawPeriods(int n, const std::vector<Tick>& candidates, Rng& rng);

}



#endif