#include "sophon/persistence/ids.hpp"

#include <random>
#include <sstream>

namespace sophon::persistence {

std::string generate_id(const std::string& prefix) {
    static thread_local std::mt19937_64 rng{std::random_device{}()};
    std::uniform_int_distribution<std::uint64_t> dist;
    std::ostringstream oss;
    oss << prefix << "_" << std::hex << dist(rng) << dist(rng);
    return oss.str();
}

}  // namespace sophon::persistence
