#include "sophon/persistence/sqlite_interest_repository.hpp"

#include "sophon/persistence/ids.hpp"
#include "sophon/persistence/time.hpp"

#include <sqlite3.h>
#include <stdexcept>
#include <string>

namespace sophon::persistence {

namespace {
void throw_sqlite(sqlite3* db, const std::string& ctx) {
    throw std::runtime_error(ctx + ": " + (db ? sqlite3_errmsg(db) : "no db"));
}
}

SqliteInterestAreaRepository::SqliteInterestAreaRepository(Database& db) : db_(db) {}

sophon::core::InterestArea SqliteInterestAreaRepository::save(sophon::core::InterestArea area) {
    if (area.id.empty()) area.id = generate_id("interest");
    sophon::core::validate(area);
    sqlite3* db = db_.handle();
    // keywords as comma-joined
    std::string kw;
    for (std::size_t i = 0; i < area.keywords.size(); ++i) {
        if (i) kw += ",";
        kw += area.keywords[i];
    }
    const char* sql = R"SQL(
        INSERT INTO interest_areas (id,name,keywords) VALUES (?1,?2,?3)
        ON CONFLICT(id) DO UPDATE SET name=excluded.name, keywords=excluded.keywords;
    )SQL";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare save interest");
    sqlite3_bind_text(stmt, 1, area.id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, area.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, kw.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(stmt); throw std::runtime_error("save interest: " + e); }
    sqlite3_finalize(stmt);
    return area;
}

std::optional<sophon::core::InterestArea> SqliteInterestAreaRepository::find(const sophon::core::Id& id) const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,name,keywords FROM interest_areas WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare find interest");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    std::optional<sophon::core::InterestArea> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        sophon::core::InterestArea a;
        const unsigned char* iid = sqlite3_column_text(stmt, 0);
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        const unsigned char* kw = sqlite3_column_text(stmt, 2);
        a.id = iid ? reinterpret_cast<const char*>(iid) : "";
        a.name = name ? reinterpret_cast<const char*>(name) : "";
        std::string kws = kw ? reinterpret_cast<const char*>(kw) : "";
        // split
        std::string cur;
        for (char c : kws) {
            if (c == ',') { if (!cur.empty()) { a.keywords.push_back(cur); cur.clear(); } }
            else cur += c;
        }
        if (!cur.empty()) a.keywords.push_back(cur);
        result = std::move(a);
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<sophon::core::InterestArea> SqliteInterestAreaRepository::list() const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id FROM interest_areas ORDER BY name;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare list interest");
    std::vector<sophon::core::InterestArea> out;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char* id = sqlite3_column_text(stmt, 0);
        std::string sid = id ? reinterpret_cast<const char*>(id) : "";
        auto a = const_cast<SqliteInterestAreaRepository*>(this)->find(sid);
        if (a) out.push_back(*a);
    }
    sqlite3_finalize(stmt);
    return out;
}

void SqliteInterestAreaRepository::remove(const sophon::core::Id& id) {
    sqlite3* db = db_.handle();
    const char* sql = "DELETE FROM interest_areas WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare remove interest");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(stmt); throw std::runtime_error("remove interest: " + e); }
    sqlite3_finalize(stmt);
}

}  // namespace sophon::persistence
