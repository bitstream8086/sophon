#include "sophon/persistence/database.hpp"

namespace sophon::persistence {

Database::Database() = default;

Database::~Database() { close(); }

bool Database::open(const std::string& path, std::string& error) {
    close();
    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
        error = db_ ? sqlite3_errmsg(db_) : "unable to open database";
        close();
        return false;
    }
    // Enable foreign keys.
    std::string fk_error;
    if (!execute("PRAGMA foreign_keys = ON;", fk_error)) {
        error = fk_error;
        close();
        return false;
    }
    return true;
}

void Database::close() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
}

bool Database::execute(const std::string& sql, std::string& error) {
    char* msg = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &msg) != SQLITE_OK) {
        error = msg ? msg : "sqlite exec failed";
        sqlite3_free(msg);
        return false;
    }
    return true;
}

bool Database::begin(std::string& error) { return execute("BEGIN;", error); }
bool Database::commit(std::string& error) { return execute("COMMIT;", error); }
bool Database::rollback(std::string& error) { return execute("ROLLBACK;", error); }

}  // namespace sophon::persistence
