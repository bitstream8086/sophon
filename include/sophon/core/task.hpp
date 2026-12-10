#pragma once

#include "types.hpp"

#include <stdexcept>
#include <string>

namespace sophon::core {

struct Task {
    Id id;
    std::string title;
    std::string description;
    Timestamp due_at{};
    bool completed = false;
    std::optional<Timestamp> completed_at;
    Priority priority = Priority::Normal;
};

inline void validate(const Task& task) {
    if (task.title.empty()) {
        throw std::invalid_argument("task title must not be empty");
    }
}

inline bool is_overdue(const Task& task, Timestamp at) {
    if (task.completed) return false;
    return task.due_at < at;
}

}  // namespace sophon::core
