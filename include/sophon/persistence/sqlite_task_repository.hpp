#pragma once

#include "sophon/core/repository.hpp"
#include "sophon/core/task.hpp"
#include "sophon/persistence/database.hpp"

namespace sophon::persistence {

class SqliteTaskRepository : public sophon::core::ITaskRepository {
public:
    explicit SqliteTaskRepository(Database& db);
    sophon::core::Task save(sophon::core::Task task) override;
    std::optional<sophon::core::Task> find(const sophon::core::Id& id) const override;
    std::vector<sophon::core::Task> list() const override;
    void remove(const sophon::core::Id& id) override;

private:
    Database& db_;
};

}  // namespace sophon::persistence