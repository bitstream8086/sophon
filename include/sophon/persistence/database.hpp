#pragma once

#include <sqlite3.h>

#include <string>

namespace sophon::persistence {

class Database {
public:
    Database();
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    bool open(const std::string& path, std::string& error);
    void close();
    bool is_open() const { return db_ != nullptr; }
    sqlite3* handle() const { return db_; }

    bool execute(const std::string& sql, std::string& error);
    bool begin(std::string& error);
    bool commit(std::string& error);
    bool rollback(std::string& error);

private:
    sqlite3* db_ = nullptr;
};

}  // namespace sophon::persistence
