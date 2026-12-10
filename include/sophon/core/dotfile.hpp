#pragma once

#include "types.hpp"

#include <optional>
#include <string>

namespace sophon::core {

struct DotfileEntry {
    Id id;
    std::string path;
    bool tracked = true;
    std::optional<Timestamp> last_backup_at;
    std::string checksum;
};

inline void validate(const DotfileEntry& entry) {
    if (entry.path.empty()) throw std::invalid_argument("dotfile path must not be empty");
}

}  // namespace sophon::core