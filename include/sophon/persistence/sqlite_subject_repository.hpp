#pragma once

#include "sophon/core/repository.hpp"
#include "sophon/core/subject.hpp"
#include "sophon/persistence/database.hpp"

namespace sophon::persistence {

class SqliteSubjectRepository : public sophon::core::ISubjectRepository {
public:
    explicit SqliteSubjectRepository(Database& db);
    sophon::core::Subject save(sophon::core::Subject subject) override;
    std::optional<sophon::core::Subject> find(const sophon::core::Id& id) const override;
    std::vector<sophon::core::Subject> list() const override;
    void remove(const sophon::core::Id& id) override;

private:
    Database& db_;
    void load_units(sophon::core::Subject& subject) const;
};

}  // namespace sophon::persistence