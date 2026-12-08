#ifndef RTSCHED_UTIL_MATHUTIL_HPP
#define RTSCHED_UTIL_MATHUTIL_HPP

#include <vector>
#include "model/Task.hpp"

namespace rts{
    
Tick gcd(Tick a, Tick b);
Tick lcm(Tick a, Tick b);
Tick hyperperiod(std::vector<Task>& tasks);



} // namespace rts


#endif 