#include "sophon/persistence/sqlite_dotfile_repository.hpp"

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

SqliteDotfileRepository::SqliteDotfileRepository(Database& db) : db_(db) {}

sophon::core::DotfileEntry SqliteDotfileRepository::save(sophon::core::DotfileEntry entry) {
    if (entry.id.empty()) entry.id = generate_id("dotfile");
    sophon::core::validate(entry);
    sqlite3* db = db_.handle();
    const char* sql = R"SQL(
        INSERT INTO dotfiles (id,path,tracked,last_backup_at,checksum)
        VALUES (?1,?2,?3,?4,?5)
        ON CONFLICT(id) DO UPDATE SET path=excluded.path, tracked=excluded.tracked, last_backup_at=excluded.last_backup_at, checksum=excluded.checksum;
    )SQL";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare save dotfile");
    sqlite3_bind_text(stmt, 1, entry.id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, entry.path.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(stmt, 3, entry.tracked ? 1 : 0);
    if (entry.last_backup_at) sqlite3_bind_int64(stmt, 4, to_millis(*entry.last_backup_at)); else sqlite3_bind_null(stmt, 4);
    sqlite3_bind_text(stmt, 5, entry.checksum.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(stmt); throw std::runtime_error("save dotfile: " + e); }
    sqlite3_finalize(stmt);
    return entry;
}

std::optional<sophon::core::DotfileEntry> SqliteDotfileRepository::find(const sophon::core::Id& id) const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,path,tracked,last_backup_at,checksum FROM dotfiles WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare find dotfile");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    std::optional<sophon::core::DotfileEntry> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        sophon::core::DotfileEntry e;
        const unsigned char* idc = sqlite3_column_text(stmt, 0);
        const unsigned char* path = sqlite3_column_text(stmt, 1);
        e.id = idc ? reinterpret_cast<const char*>(idc) : "";
        e.path = path ? reinterpret_cast<const char*>(path) : "";
        e.tracked = sqlite3_column_int(stmt, 2) != 0;
        if (sqlite3_column_type(stmt, 3) != SQLITE_NULL) e.last_backup_at = from_millis(sqlite3_column_int64(stmt, 3));
        const unsigned char* cs = sqlite3_column_text(stmt, 4);
        e.checksum = cs ? reinterpret_cast<const char*>(cs) : "";
        result = std::move(e);
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<sophon::core::DotfileEntry> SqliteDotfileRepository::list() const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id FROM dotfiles ORDER BY path;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare list dotfiles");
    std::vector<sophon::core::DotfileEntry> out;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char* id = sqlite3_column_text(stmt, 0);
        std::string sid = id ? reinterpret_cast<const char*>(id) : "";
        auto e = const_cast<SqliteDotfileRepository*>(this)->find(sid);
        if (e) out.push_back(*e);
    }
    sqlite3_finalize(stmt);
    return out;
}

void SqliteDotfileRepository::remove(const sophon::core::Id& id) {
    sqlite3* db = db_.handle();
    const char* sql = "DELETE FROM dotfiles WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare remove dotfile");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(stmt); throw std::runtime_error("remove dotfile: " + e); }
    sqlite3_finalize(stmt);
}

}  // namespace sophon::persistence
