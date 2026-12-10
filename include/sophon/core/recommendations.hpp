#pragma once

#include "assessment.hpp"
#include "interest.hpp"
#include "study_plan.hpp"
#include "types.hpp"

#include <string>
#include <vector>

namespace sophon::core {

class ILearningRecommender {
public:
    virtual ~ILearningRecommender() = default;
    // Returns suggested next activities; never mutates the provided plan/records.
    virtual std::vector<std::string> recommend_next_activities(
        const StudyPlan& plan, const std::vector<Assessment>& assessments) = 0;
};

class IArticleDiscovery {
public:
    virtual ~IArticleDiscovery() = default;
    // Returns candidate articles for an interest area; caller decides what to store.
    virtual std::vector<ArticleRecommendation> discover(const InterestArea& area) = 0;
};

}  // namespace sophon::core
