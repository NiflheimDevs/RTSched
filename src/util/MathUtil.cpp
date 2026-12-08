#include "util/MathUtil.hpp"
#include <climits>

namespace rts{
    
Tick gcd(Tick a, Tick b){
    if(b==0)
        return a;
    else
        return gcd(b,(a%b));
}

Tick lcm(Tick a, Tick b){
    Tick q = (a / gcd(a,b));
    if (q > LLONG_MAX / b) return -1;
    return q * b;
}

Tick hyperperiod(std::vector<Task>& tasks){
    Tick h=1;
    for (Task& t: tasks){
        h = lcm(h,t.period);
        if (h == -1) return -1;
    }
    return h;
}


} // namespace rts
