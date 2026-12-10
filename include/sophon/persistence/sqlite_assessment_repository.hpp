#pragma once

#include "sophon/core/repository.hpp"
#include "sophon/core/assessment.hpp"
#include "sophon/persistence/database.hpp"

namespace sophon::persistence {

class SqliteAssessmentRepository : public sophon::core::IAssessmentRepository {
public:
    explicit SqliteAssessmentRepository(Database& db);
    sophon::core::Assessment save(sophon::core::Assessment assessment) override;
    std::optional<sophon::core::Assessment> find(const sophon::core::Id& id) const override;
    std::vector<sophon::core::Assessment> list() const override;
    std::vector<sophon::core::Assessment> list_by_subject(const std::string& subject) const override;
    void remove(const sophon::core::Id& id) override;

private:
    Database& db_;
};

}  // namespace sophon::persistence