#pragma once

#include "assessment.hpp"
#include "repository.hpp"
#include "types.hpp"

#include <vector>

namespace sophon::core {

class AssessmentService {
public:
    explicit AssessmentService(IAssessmentRepository& repository) : repo_(repository) {}

    Assessment add(Assessment assessment) {
        validate(assessment);
        return repo_.save(std::move(assessment));
    }

    std::vector<Assessment> all() const { return repo_.list(); }
    std::vector<Assessment> by_subject(const std::string& subject) const { return repo_.list_by_subject(subject); }

    void remove(const Id& id) { repo_.remove(id); }

private:
    IAssessmentRepository& repo_;
};

}  // namespace sophon::core