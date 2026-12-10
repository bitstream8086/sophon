#include "sophon/persistence/sqlite_assessment_repository.hpp"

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
sophon::core::Assessment row_to_assessment(sqlite3_stmt* stmt) {
    sophon::core::Assessment a;
    const unsigned char* id = sqlite3_column_text(stmt, 0);
    const unsigned char* subject = sqlite3_column_text(stmt, 1);
    const unsigned char* title = sqlite3_column_text(stmt, 2);
    a.id = id ? reinterpret_cast<const char*>(id) : "";
    a.subject = subject ? reinterpret_cast<const char*>(subject) : "";
    a.title = title ? reinterpret_cast<const char*>(title) : "";
    a.score = sqlite3_column_double(stmt, 3);
    a.max_score = sqlite3_column_double(stmt, 4);
    a.taken_at = from_millis(sqlite3_column_int64(stmt, 5));
    const unsigned char* notes = sqlite3_column_text(stmt, 6);
    a.notes = notes ? reinterpret_cast<const char*>(notes) : "";
    return a;
}
}

SqliteAssessmentRepository::SqliteAssessmentRepository(Database& db) : db_(db) {}

sophon::core::Assessment SqliteAssessmentRepository::save(sophon::core::Assessment assessment) {
    if (assessment.id.empty()) assessment.id = generate_id("assessment");
    sophon::core::validate(assessment);
    sqlite3* db = db_.handle();
    const char* sql = R"SQL(
        INSERT INTO assessments (id,subject,title,score,max_score,taken_at,notes)
        VALUES (?1,?2,?3,?4,?5,?6,?7)
        ON CONFLICT(id) DO UPDATE SET subject=excluded.subject, title=excluded.title, score=excluded.score, max_score=excluded.max_score, taken_at=excluded.taken_at, notes=excluded.notes;
    )SQL";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare save assessment");
    sqlite3_bind_text(stmt, 1, assessment.id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, assessment.subject.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, assessment.title.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_double(stmt, 4, assessment.score);
    sqlite3_bind_double(stmt, 5, assessment.max_score);
    sqlite3_bind_int64(stmt, 6, to_millis(assessment.taken_at));
    sqlite3_bind_text(stmt, 7, assessment.notes.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(stmt); throw std::runtime_error("save assessment: " + e); }
    sqlite3_finalize(stmt);
    return assessment;
}

std::optional<sophon::core::Assessment> SqliteAssessmentRepository::find(const sophon::core::Id& id) const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,subject,title,score,max_score,taken_at,notes FROM assessments WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare find assessment");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    std::optional<sophon::core::Assessment> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) result = row_to_assessment(stmt);
    sqlite3_finalize(stmt);
    return result;
}

std::vector<sophon::core::Assessment> SqliteAssessmentRepository::list() const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,subject,title,score,max_score,taken_at,notes FROM assessments ORDER BY taken_at;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare list assessments");
    std::vector<sophon::core::Assessment> out;
    while (sqlite3_step(stmt) == SQLITE_ROW) out.push_back(row_to_assessment(stmt));
    sqlite3_finalize(stmt);
    return out;
}

std::vector<sophon::core::Assessment> SqliteAssessmentRepository::list_by_subject(const std::string& subject) const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,subject,title,score,max_score,taken_at,notes FROM assessments WHERE subject=?1 ORDER BY taken_at;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare list_by_subject");
    sqlite3_bind_text(stmt, 1, subject.c_str(), -1, SQLITE_TRANSIENT);
    std::vector<sophon::core::Assessment> out;
    while (sqlite3_step(stmt) == SQLITE_ROW) out.push_back(row_to_assessment(stmt));
    sqlite3_finalize(stmt);
    return out;
}

void SqliteAssessmentRepository::remove(const sophon::core::Id& id) {
    sqlite3* db = db_.handle();
    const char* sql = "DELETE FROM assessments WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare remove assessment");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(stmt); throw std::runtime_error("remove assessment: " + e); }
    sqlite3_finalize(stmt);
}

}  // namespace sophon::persistence
