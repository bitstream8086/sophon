#pragma once

#include "types.hpp"

#include <optional>
#include <string>
#include <vector>

namespace sophon::core {

struct LearningResource {
    Id id;
    Id unit_id;
    std::string title;
    std::string url;
    std::string kind;  // e.g. book, article, video, course
    std::string notes;
};

struct Unit {
    Id id;
    Id subject_id;
    std::string title;
    std::string description;
    std::optional<Timestamp> due_at;
    enum class Status { NotStarted, InProgress, Done } status = Status::NotStarted;
    int progress_percent = 0;  // 0..100
    std::vector<LearningResource> resources;
};

struct Subject {
    Id id;
    std::string name;
    std::string description;
    std::vector<Unit> units;
    Timestamp created_at{};
    Timestamp updated_at{};
};

inline void validate(const Subject& subject) {
    if (subject.name.empty()) throw std::invalid_argument("subject name must not be empty");
}

inline void validate(const Unit& unit) {
    if (unit.title.empty()) throw std::invalid_argument("unit title must not be empty");
    if (unit.progress_percent < 0 || unit.progress_percent > 100) {
        throw std::invalid_argument("unit progress must be 0..100");
    }
}

}  // namespace sophon::core
