#include "sophon/persistence/sqlite_subject_repository.hpp"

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

SqliteSubjectRepository::SqliteSubjectRepository(Database& db) : db_(db) {}

void SqliteSubjectRepository::load_units(sophon::core::Subject& subject) const {
    sqlite3* db = db_.handle();
    const char* usql = "SELECT id,title,description,due_at,status,progress_percent FROM units WHERE subject_id=?1;";
    sqlite3_stmt* ustmt = nullptr;
    if (sqlite3_prepare_v2(db, usql, -1, &ustmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare units");
    sqlite3_bind_text(ustmt, 1, subject.id.c_str(), -1, SQLITE_TRANSIENT);
    while (sqlite3_step(ustmt) == SQLITE_ROW) {
        sophon::core::Unit u;
        const unsigned char* id = sqlite3_column_text(ustmt, 0);
        const unsigned char* title = sqlite3_column_text(ustmt, 1);
        const unsigned char* desc = sqlite3_column_text(ustmt, 2);
        u.id = id ? reinterpret_cast<const char*>(id) : "";
        u.subject_id = subject.id;
        u.title = title ? reinterpret_cast<const char*>(title) : "";
        u.description = desc ? reinterpret_cast<const char*>(desc) : "";
        if (sqlite3_column_type(ustmt, 3) != SQLITE_NULL) u.due_at = from_millis(sqlite3_column_int64(ustmt, 3));
        u.status = static_cast<sophon::core::Unit::Status>(sqlite3_column_int(ustmt, 4));
        u.progress_percent = sqlite3_column_int(ustmt, 5);
        // resources
        const char* rsql = "SELECT id,title,url,kind,notes FROM learning_resources WHERE unit_id=?1;";
        sqlite3_stmt* rstmt = nullptr;
        if (sqlite3_prepare_v2(db, rsql, -1, &rstmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare resources");
        sqlite3_bind_text(rstmt, 1, u.id.c_str(), -1, SQLITE_TRANSIENT);
        while (sqlite3_step(rstmt) == SQLITE_ROW) {
            sophon::core::LearningResource r;
            const unsigned char* rid = sqlite3_column_text(rstmt, 0);
            const unsigned char* rtitle = sqlite3_column_text(rstmt, 1);
            const unsigned char* rurl = sqlite3_column_text(rstmt, 2);
            const unsigned char* rkind = sqlite3_column_text(rstmt, 3);
            const unsigned char* rnotes = sqlite3_column_text(rstmt, 4);
            r.id = rid ? reinterpret_cast<const char*>(rid) : "";
            r.unit_id = u.id;
            r.title = rtitle ? reinterpret_cast<const char*>(rtitle) : "";
            r.url = rurl ? reinterpret_cast<const char*>(rurl) : "";
            r.kind = rkind ? reinterpret_cast<const char*>(rkind) : "";
            r.notes = rnotes ? reinterpret_cast<const char*>(rnotes) : "";
            u.resources.push_back(std::move(r));
        }
        sqlite3_finalize(rstmt);
        subject.units.push_back(std::move(u));
    }
    sqlite3_finalize(ustmt);
}

sophon::core::Subject SqliteSubjectRepository::save(sophon::core::Subject subject) {
    if (subject.id.empty()) subject.id = generate_id("subject");
    for (auto& u : subject.units) {
        if (u.id.empty()) u.id = generate_id("unit");
        u.subject_id = subject.id;
        for (auto& r : u.resources) {
            if (r.id.empty()) r.id = generate_id("res");
            r.unit_id = u.id;
        }
    }
    sophon::core::validate(subject);
    sqlite3* db = db_.handle();
    std::string err;
    // upsert subject
    const char* ssql = R"SQL(
        INSERT INTO subjects (id,name,description,created_at,updated_at)
        VALUES (?1,?2,?3,?4,?5)
        ON CONFLICT(id) DO UPDATE SET name=excluded.name, description=excluded.description, updated_at=excluded.updated_at;
    )SQL";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, ssql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare save subject");
    sqlite3_bind_text(stmt, 1, subject.id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, subject.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, subject.description.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(stmt, 4, to_millis(subject.created_at == sophon::core::Timestamp{} ? sophon::core::now() : subject.created_at));
    if (subject.created_at == sophon::core::Timestamp{}) subject.created_at = sophon::core::now();
    sqlite3_bind_int64(stmt, 5, to_millis(subject.updated_at == sophon::core::Timestamp{} ? subject.created_at : subject.updated_at));
    if (subject.updated_at == sophon::core::Timestamp{}) subject.updated_at = subject.created_at;
    if (sqlite3_step(stmt) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(stmt); throw std::runtime_error("save subject: " + e); }
    sqlite3_finalize(stmt);

    // replace units/resources
    // delete resources of units of this subject
    const char* dres = "DELETE FROM learning_resources WHERE unit_id IN (SELECT id FROM units WHERE subject_id=?1);";
    sqlite3_stmt* dr = nullptr;
    if (sqlite3_prepare_v2(db, dres, -1, &dr, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(dr, 1, subject.id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_step(dr);
        sqlite3_finalize(dr);
    }
    const char* dun = "DELETE FROM units WHERE subject_id=?1;";
    sqlite3_stmt* du = nullptr;
    if (sqlite3_prepare_v2(db, dun, -1, &du, nullptr) == SQLITE_OK) {
        sqlite3_bind_text(du, 1, subject.id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_step(du);
        sqlite3_finalize(du);
    }

    for (const auto& u : subject.units) {
        const char* usql = "INSERT INTO units (id,subject_id,title,description,due_at,status,progress_percent) VALUES (?1,?2,?3,?4,?5,?6,?7);";
        sqlite3_stmt* us = nullptr;
        if (sqlite3_prepare_v2(db, usql, -1, &us, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare insert unit");
        sqlite3_bind_text(us, 1, u.id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(us, 2, subject.id.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(us, 3, u.title.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(us, 4, u.description.c_str(), -1, SQLITE_TRANSIENT);
        if (u.due_at) sqlite3_bind_int64(us, 5, to_millis(*u.due_at)); else sqlite3_bind_null(us, 5);
        sqlite3_bind_int(us, 6, static_cast<int>(u.status));
        sqlite3_bind_int(us, 7, u.progress_percent);
        if (sqlite3_step(us) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(us); throw std::runtime_error("insert unit: " + e); }
        sqlite3_finalize(us);
        for (const auto& r : u.resources) {
            const char* rsql = "INSERT INTO learning_resources (id,unit_id,title,url,kind,notes) VALUES (?1,?2,?3,?4,?5,?6);";
            sqlite3_stmt* rs = nullptr;
            if (sqlite3_prepare_v2(db, rsql, -1, &rs, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare insert resource");
            sqlite3_bind_text(rs, 1, r.id.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(rs, 2, u.id.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(rs, 3, r.title.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(rs, 4, r.url.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(rs, 5, r.kind.c_str(), -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(rs, 6, r.notes.c_str(), -1, SQLITE_TRANSIENT);
            if (sqlite3_step(rs) != SQLITE_DONE) { std::string e = sqlite3_errmsg(db); sqlite3_finalize(rs); throw std::runtime_error("insert resource: " + e); }
            sqlite3_finalize(rs);
        }
    }
    return subject;
}

std::optional<sophon::core::Subject> SqliteSubjectRepository::find(const sophon::core::Id& id) const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id,name,description,created_at,updated_at FROM subjects WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare find subject");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    std::optional<sophon::core::Subject> result;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        sophon::core::Subject s;
        const unsigned char* sid = sqlite3_column_text(stmt, 0);
        const unsigned char* name = sqlite3_column_text(stmt, 1);
        const unsigned char* desc = sqlite3_column_text(stmt, 2);
        s.id = sid ? reinterpret_cast<const char*>(sid) : "";
        s.name = name ? reinterpret_cast<const char*>(name) : "";
        s.description = desc ? reinterpret_cast<const char*>(desc) : "";
        s.created_at = from_millis(sqlite3_column_int64(stmt, 3));
        s.updated_at = from_millis(sqlite3_column_int64(stmt, 4));
        const_cast<SqliteSubjectRepository*>(this)->load_units(s);
        result = std::move(s);
    }
    sqlite3_finalize(stmt);
    return result;
}

std::vector<sophon::core::Subject> SqliteSubjectRepository::list() const {
    sqlite3* db = db_.handle();
    const char* sql = "SELECT id FROM subjects ORDER BY name;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare list subjects");
    std::vector<sophon::core::Subject> out;
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        const unsigned char* id = sqlite3_column_text(stmt, 0);
        std::string sid = id ? reinterpret_cast<const char*>(id) : "";
        auto s = const_cast<SqliteSubjectRepository*>(this)->find(sid);
        if (s) out.push_back(*s);
    }
    sqlite3_finalize(stmt);
    return out;
}

void SqliteSubjectRepository::remove(const sophon::core::Id& id) {
    sqlite3* db = db_.handle();
    const char* sql = "DELETE FROM subjects WHERE id=?1;";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) throw_sqlite(db, "prepare remove subject");
    sqlite3_bind_text(stmt, 1, id.c_str(), -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) != SQLITE_DONE) {
        std::string e = sqlite3_errmsg(db);
        sqlite3_finalize(stmt);
        throw std::runtime_error("remove subject: " + e);
    }
    sqlite3_finalize(stmt);
}

}  // namespace sophon::persistence
