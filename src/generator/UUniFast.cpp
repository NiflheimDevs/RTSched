#include "generator/UUniFast.hpp"
#include <cmath>

namespace rts{


std::vector<double> uunifast(int n, double totalU, Rng& rng){
    std::vector<double> u(n);
    double sumU=totalU;

    for(int i=0; i<n-1; i++){
        double uniform = rng.uniform01();
        double nextSumU = sumU * pow(uniform, 1.0 / (n - i - 1));
        u[i] = sumU - nextSumU;
        sumU = nextSumU;
    }
    u[n-1] = sumU;
    return u;
}

}