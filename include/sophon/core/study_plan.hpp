#pragma once

#include "types.hpp"

#include <string>
#include <vector>

namespace sophon::core {

struct StudyItem {
    Id id;
    std::string title;
    std::string description;
    std::optional<Timestamp> due_at;
    enum class Status { NotStarted, InProgress, Done } status = Status::NotStarted;
};

struct StudyPlan {
    Id id;
    std::string name;
    std::string description;
    std::vector<StudyItem> items;
    Timestamp created_at{};
    Timestamp updated_at{};
};

inline void validate(const StudyPlan& plan) {
    if (plan.name.empty()) {
        throw std::invalid_argument("study plan name must not be empty");
    }
}

}  // namespace sophon::core
