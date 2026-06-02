#pragma once

#include <random>

namespace mw {

/// Wraps a single, lazily-initialised Mersenne Twister engine so the whole
/// program shares one well-seeded source of randomness instead of building a
/// new engine (and seeding a std::random_device) on every call.
class Random {
public:
    static std::mt19937& engine() {
        static std::mt19937 gen{std::random_device{}()};
        return gen;
    }

    /// Uniformly distributed integer in the inclusive range [lo, hi].
    static int inRange(int lo, int hi) {
        std::uniform_int_distribution<int> dist(lo, hi);
        return dist(engine());
    }
};

} // namespace mw
