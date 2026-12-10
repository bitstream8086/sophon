#pragma once

#include "sophon/core/repository.hpp"
#include "sophon/core/dotfile.hpp"
#include "sophon/persistence/database.hpp"

namespace sophon::persistence {

class SqliteDotfileRepository : public sophon::core::IDotfileRepository {
public:
    explicit SqliteDotfileRepository(Database& db);
    sophon::core::DotfileEntry save(sophon::core::DotfileEntry entry) override;
    std::optional<sophon::core::DotfileEntry> find(const sophon::core::Id& id) const override;
    std::vector<sophon::core::DotfileEntry> list() const override;
    void remove(const sophon::core::Id& id) override;
private:
    Database& db_;
};

}  // namespace sophon::persistence