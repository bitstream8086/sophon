#pragma once

#include "analysis.hpp"
#include "assessment.hpp"
#include "recommendations.hpp"
#include "subject.hpp"
#include "types.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace sophon::core {

class SimpleLearningRecommender : public ILearningRecommender {
public:
    std::vector<LearningRecommendation> recommend_next(
        const std::vector<Subject>& subjects, const std::vector<Assessment>& assessments) override {
        std::vector<LearningRecommendation> out;

        // Pick a subject: prefer one with lowest average assessment percentage.
        const Subject* chosen_subject = nullptr;
        double lowest_avg = 101.0;
        bool any_assessment = false;
        for (const auto& s : subjects) {
            double sum = 0.0; std::size_t n = 0;
            for (const auto& a : assessments) {
                if (a.subject == s.name) { sum += percentage(a); ++n; }
            }
            if (n > 0) {
                any_assessment = true;
                const double avg = sum / static_cast<double>(n);
                if (avg < lowest_avg) { lowest_avg = avg; chosen_subject = &s; }
            }
        }
        if (!chosen_subject && !subjects.empty()) chosen_subject = &subjects.front();

        if (!chosen_subject) return out;

        // Pick a unit: first not done, else first unit.
        const Unit* chosen_unit = nullptr;
        for (const auto& u : chosen_subject->units) {
            if (u.status != Unit::Status::Done) { chosen_unit = &u; break; }
        }
        if (!chosen_unit && !chosen_subject->units.empty()) chosen_unit = &chosen_subject->units.front();
        if (!chosen_unit) return out;

        LearningRecommendation rec;
        rec.subject_id = chosen_subject->id;
        rec.unit_id = chosen_unit->id;
        if (!chosen_unit->resources.empty()) {
            rec.resource_id = chosen_unit->resources.front().id;
        }
        rec.suggested_todo = "Study unit '" + chosen_unit->title + "' in subject '" +
                             chosen_subject->name + "'";
        if (!chosen_unit->resources.empty()) {
            rec.suggested_todo += " using resource '" + chosen_unit->resources.front().title + "'";
        }
        rec.rationale = any_assessment ? "Lowest average assessment performance" : "No assessment history; starting first available unit";
        out.push_back(rec);
        return out;
    }
};

}  // namespace sophon::core
