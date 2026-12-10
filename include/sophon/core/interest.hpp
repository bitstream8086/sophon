#pragma once

#include "types.hpp"

#include <string>
#include <vector>

namespace sophon::core {

struct InterestArea {
    Id id;
    std::string name;
    std::vector<std::string> keywords;
};

struct ArticleRecommendation {
    Id id;
    Id interest_area_id;
    std::string title;
    std::string url;
    std::string summary;
    Timestamp discovered_at{};
};

inline void validate(const InterestArea& area) {
    if (area.name.empty()) throw std::invalid_argument("interest area name must not be empty");
}

}  // namespace sophon::core