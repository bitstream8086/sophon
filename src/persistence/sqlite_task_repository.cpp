#include "sophon/persistence/sqlite_task_repository.hpp"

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

sophon::core::Task row_to_task(sqlite3_stmt* stmt) {
    sophon::core::Task t;
    const unsigned char* id = sqlite3_column_text(stmt, 0);
    const unsigned char* title = sqlite3_column_text(stmt, 1);
    const unsigned char* desc = sqlite3_column_text(stmt, 2);
    t.id = id ? reinterpret_cast<const char*>(id) : "";
    t.title = title ? reinterpret_cast<const char*>(title) : "";
    t.description = desc ? reinterpret_cast<const char*>(desc) : "";
    t.due_at = from_millis(sqlite3_column_int64(stmt, 3));
    t.completed = sqlite3_column_int(stmt, 4) != 0;
    if (sqlite3_column_type(stmt, 5) != SQLITE_NULL) {
        t.completed_at = from_millis(sqlite3_column_int64(stmt, 5));
    }
    t.priority = static_cast<sophon::core::Priority>(sqlite3_column_int(stmt, 6));
    return t;
}
}  // namespace

SqliteTaskRepository::SqliteTaskRepository(Database& db) : db_(db) {}

sophon::core::Task SqliteTaskRepository::save(sophon::core::Task task) {
    if (task.id.empty()) task.id = generate_id("task");
    sophon::core::validate(task);
    std::string err;
    sqlite3* db = db_.handle();
    const char* sql = R"SQL(
        INSERT INTO tasks (id, title, description, due_at, completed, completed_at, priority)
        VALUES (?1, ?2, ?3, ?4, ?5, ?6, ?7)
        ON CONFLICT(id) DO UPDATE SET
            title=excluded.title,
            description=excluded.description,
            due_at=excluded.due_at,
            completed=excluded.completed,
            completed_at=excluded.completed_at,
            priority=excluded.priority;
    )SQL";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare save task");
    sqlite3_bind_text(stmt, 1, task.id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, task.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, task.description.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 4, to_millis(task.due_at));
    sqlite3_bind_int(stmt, 5, task.completed ? 1 : 0);
    if (task.completed_at) sqlite3_bind_int64(stmt, 6, to_millis(*task.completed_at));
    else sqlite3_bind_null(stmt, 6);
    sqlite3_bind_int(stmt, 7, static_cast<int>(task.priority));
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::string e = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error("save task: " + e);
    }
    sqlite3_finalize(stmt);
    return task;
}

std::optional<sophon::core::Task> SqliteTaskRepository::find(const sophon::core::Id& id) const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,title,description,due_at,completed,completed_at,priority FROM tasks WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare find task");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    std::optional<sophon::core::Task> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        result = row_to_task(stmt);
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<sophon::core::Task> SqliteTaskRepository::list() const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,title,description,due_at,completed,completed_at,priority FROM tasks ORDER BY due_at;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare list tasks");
    std::vector<sophon::core::Task> out;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        out.push_back(row_to_task(stmt));
    }
    sqlite3_finalize(stmt);
    return out;
}

void SqliteTaskRepository::remove(const sophon::core::Id& id) {
    sqlite3* db = db_.handle();
    const char* sql = "DELETE FROM tasks WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare remove task");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::string e = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error("remove task: " + e);
    }
    sqlite3_finalize(stmt);
}

}  // namespace sophon::persistence
