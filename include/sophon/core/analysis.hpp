#pragma once

#include "assessment.hpp"
#include "types.hpp"

#include <algorithm>
#include <vector>

namespace sophon::core {

enum class Trend { Improving, Stable, Declining, InsufficientData };

inline Trend analyze_trend(const std::vector<Assessment>& assessments, double threshold_percent) {
    if (assessments.size() < 4) return Trend::InsufficientData;
    std::vector<Assessment> sorted = assessments;
    std::sort(sorted.begin(), sorted.end(),
              [](const Assessment& a, const Assessment& b) { return a.taken_at < b.taken_at; });
    const std::size_t half = sorted.size() / 2;
    double early = 0.0, late = 0.0;
    for (std::size_t i = 0; i < half; ++i) early += percentage(sorted[i]);
    for (std::size_t i = half; i < sorted.size(); ++i) late += percentage(sorted[i]);
    early /= static_cast<double>(half);
    late /= static_cast<double>(sorted.size() - half);
    const double diff = late - early;
    if (diff > threshold_percent) return Trend::Improving;
    if (diff < -threshold_percent) return Trend::Declining;
    return Trend::Stable;
}

}  // namespace sophon::core
