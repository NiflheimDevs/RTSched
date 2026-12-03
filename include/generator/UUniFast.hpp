#ifndef RTSCHED_GENERATOR_UUNIFAST_HPP
#define RTSCHED_GENERATOR_UUNIFAST_HPP

#include<vector>
#include "util/Random.hpp"

namespace rts{

//UUnifast : splits Utotal into n utilizations
std::vector<double> uunifast(int n, double totalU, Rng& rng);

}


#endif