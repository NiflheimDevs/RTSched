#include "util/Random.hpp"

namespace rts{

Rng::Rng(std::uint32_t seed) {
    //idk but claude said my code 
    //sucks here so we copy paste his
    // if (state_==0) state_=1;
    state_ = seed * 2654435761u;
    if (state_ == 0) state_ = 0x9E3779B9u;
    for (int i = 0; i < 8; ++i) next();
}

//xorshift32
std::uint32_t Rng::next(){
    state_ ^= state_ << 13;
    state_ ^= state_ >> 17;
    state_ ^= state_ << 5;
    return state_;
}

double Rng::uniform01(){
    //+0.5 so we have range (0,1)
    const double TWO_POW_32 = 4294967296.0;
    return (next() + 0.5) / TWO_POW_32;
}

long long Rng::uniformInt(long long min, long long max){
    std::uint64_t range = (std::uint64_t)(max-min)+1;
    // claude said "next() % range" favours small results.
    // return min + (long long)(next() % range);
    std::uint64_t limit = (4294967296ULL / range) * range;
    std::uint64_t x;
    do {
        x = next();
    } while (x >= limit);

    return min + static_cast<long long>(x % range);
}


}
