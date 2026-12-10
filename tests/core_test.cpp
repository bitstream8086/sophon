#include <sophon/core/assessment.hpp>
#include <sophon/core/report.hpp>
#include <sophon/core/task.hpp>
#include <sophon/core/types.hpp>

#include <chrono>
#include <iostream>
#include <stdexcept>

using namespace sophon::core;

int main() {
    // Task overdue logic
    Task t;
    t.title = "task";
    t.due_at = now() - std::chrono::hours(1);
    if (!is_overdue(t, now())) { std::cerr << "expected overdue\n"; return 1; }
    t.completed = true;
    if (is_overdue(t, now())) { std::cerr << "completed task should not be overdue\n"; return 1; }

    // Validation throws
    try {
        Task bad;
        validate(bad);
        std::cerr << "expected throw for empty title\n";
        return 1;
    } catch (const std::invalid_argument&) {
    }

    // Progress report
    Assessment a1{"a1", "math", "quiz1", 8, 10, now(), ""};
    Assessment a2{"a2", "math", "quiz2", 6, 10, now(), ""};
    validate(a1);
    validate(a2);
    auto report = build_progress_report({a1, a2}, now());
    if (report.assessment_count != 2) { std::cerr << "count mismatch\n"; return 1; }
    if (report.overall_percentage != 70.0) { std::cerr << "overall mismatch: " << report.overall_percentage << "\n"; return 1; }
    if (report.average_by_subject["math"] != 70.0) { std::cerr << "subject avg mismatch\n"; return 1; }

    std::cout << "sophon.core: ok\n";
    return 0;
}
