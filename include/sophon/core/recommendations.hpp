#pragma once

#include "assessment.hpp"
#include "interest.hpp"
#include "subject.hpp"
#include "types.hpp"

#include <string>
#include <vector>

namespace sophon::core {

struct LearningRecommendation {
    Id subject_id;
    Id unit_id;
    Id resource_id;
    std::string suggested_todo;
    std::string rationale;
};

class ILearningRecommender {
public:
    virtual ~ILearningRecommender() = default;
    // Returns suggested next study actions; never mutates provided records.
    virtual std::vector<LearningRecommendation> recommend_next(
        const std::vector<Subject>& subjects, const std::vector<Assessment>& assessments) = 0;
};

class IArticleDiscovery {
public:
    virtual ~IArticleDiscovery() = default;
    virtual std::vector<ArticleRecommendation> discover(const InterestArea& area) = 0;
};

}  // namespace sophon::core
