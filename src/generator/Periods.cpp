#include "generator/Periods.hpp"

namespace rts{

std::vector<Tick> periodCandidates(Tick tMin, Tick tMax, Tick hyperBase){
    std::vector<Tick> result;
    for (Tick t = tMin; t <= tMax; ++t)
        if (hyperBase % t == 0)
            result.push_back(t);
    return result;
}

std::vector<Tick> drawPeriods(int n, const std::vector<Tick>& candidates, Rng& rng){
    std::vector<Tick> periods;
    long long last = (long long)candidates.size() - 1;
    for(int i=0; i < n; i++){
        periods.push_back(candidates[rng.uniformInt(0, last)]);
    }
    return periods;
}

}