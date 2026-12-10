#pragma once

#include "sophon/core/repository.hpp"
#include "sophon/core/interest.hpp"
#include "sophon/persistence/database.hpp"

namespace sophon::persistence {

class SqliteInterestAreaRepository : public sophon::core::IInterestAreaRepository {
public:
    explicit SqliteInterestAreaRepository(Database& db);
    sophon::core::InterestArea save(sophon::core::InterestArea area) override;
    std::optional<sophon::core::InterestArea> find(const sophon::core::Id& id) const override;
    std::vector<sophon::core::InterestArea> list() const override;
    void remove(const sophon::core::Id& id) override;
private:
    Database& db_;
};

}  // namespace sophon::persistence