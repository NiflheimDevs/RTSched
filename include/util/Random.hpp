#ifndef RTSCHED_UTIL_RANDOM_HPP
#define RTSCHED_UTIL_RANDOM_HPP

#include <cstdint>
// why not use srand()??
// well because it gives a repeatable sequence 
// but each library uses its own implementation (MSVC or glibc) 


namespace rts {

class Rng{
    public:
        //so it doesnt convert from int to rng like a retard(Rng r = 42)
        explicit Rng(std::uint32_t seed);

        std::uint32_t next();
        double uniform01();
        long long uniformInt(long long min, long long max);

    private:
        std::uint32_t state_;
        //can use mt19973 but hell 
        //na write urself nigga
};



}

#endif // RTSCHED_UTIL_RANDOM_HPP