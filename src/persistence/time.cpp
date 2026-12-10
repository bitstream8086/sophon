#include "sophon/persistence/time.hpp"

#include <chrono>

namespace sophon::persistence {

std::int64_t to_millis(sophon::core::Timestamp ts) {
    return std::chrono::duration_cast<std::chrono::milliseconds>(ts.time_since_epoch()).count();
}

sophon::core::Timestamp from_millis(std::int64_t ms) {
    return sophon::core::Timestamp{std::chrono::milliseconds{ms}};
}

}  // namespace sophon::persistence
