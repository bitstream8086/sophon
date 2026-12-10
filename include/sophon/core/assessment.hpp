#pragma once

#include "types.hpp"

#include <stdexcept>
#include <string>

namespace sophon::core {

struct Assessment {
    Id id;
    std::string subject;
    std::string title;
    double score = 0.0;
    double max_score = 0.0;
    Timestamp taken_at{};
    std::string notes;
};

inline void validate(const Assessment& a) {
    if (a.subject.empty()) throw std::invalid_argument("assessment subject must not be empty");
    if (a.max_score <= 0.0) throw std::invalid_argument("assessment max_score must be positive");
    if (a.score < 0.0 || a.score > a.max_score) throw std::invalid_argument("assessment score out of range");
}

inline double percentage(const Assessment& a) {
    return (a.score / a.max_score) * 100.0;
}

}  // namespace sophon::core