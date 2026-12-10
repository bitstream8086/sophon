#pragma once

#include "types.hpp"

#include <optional>
#include <string>

namespace sophon::core {

struct MonitoredTopic {
    Id id;
    std::string topic;
    Timestamp last_checked_at{};
    std::optional<std::string> last_summary;
};

inline void validate(const MonitoredTopic& topic) {
    if (topic.topic.empty()) throw std::invalid_argument("monitored topic must not be empty");
}

}  // namespace sophon::core