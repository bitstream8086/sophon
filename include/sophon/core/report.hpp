#pragma once

#include "assessment.hpp"
#include "types.hpp"

#include <map>
#include <string>
#include <vector>

namespace sophon::core {

struct ProgressReport {
    Timestamp generated_at{};
    std::size_t assessment_count = 0;
    double overall_percentage = 0.0;
    std::map<std::string, double> average_by_subject;
};

inline ProgressReport build_progress_report(const std::vector<Assessment>& assessments, Timestamp at) {
    ProgressReport report;
    report.generated_at = at;
    report.assessment_count = assessments.size();
    if (assessments.empty()) return report;

    double total = 0.0;
    std::map<std::string, std::pair<double, std::size_t>> by_subject;
    for (const auto& a : assessments) {
        const double p = percentage(a);
        total += p;
        auto& agg = by_subject[a.subject];
        agg.first += p;
        agg.second += 1;
    }
    report.overall_percentage = total / static_cast<double>(assessments.size());
    for (const auto& [subject, agg] : by_subject) {
        report.average_by_subject[subject] = agg.first / static_cast<double>(agg.second);
    }
    return report;
}

}  // namespace sophon::core
