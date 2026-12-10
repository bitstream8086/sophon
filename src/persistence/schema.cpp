#include "sophon/persistence/schema.hpp"

namespace sophon::persistence {

bool create_schema(Database& db, std::string& error) {
    const char* sql = R"SQL(
CREATE TABLE IF NOT EXISTS tasks (
    id TEXT PRIMARY KEY,
    title TEXT NOT NULL,
    description TEXT NOT NULL DEFAULT '',
    due_at INTEGER NOT NULL,
    completed INTEGER NOT NULL DEFAULT 0,
    completed_at INTEGER,
    priority INTEGER NOT NULL DEFAULT 1
);

CREATE TABLE IF NOT EXISTS study_plans (
    id TEXT PRIMARY KEY,
    name TEXT NOT NULL,
    description TEXT NOT NULL DEFAULT '',
    created_at INTEGER NOT NULL,
    updated_at INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS study_items (
    id TEXT PRIMARY KEY,
    plan_id TEXT NOT NULL REFERENCES study_plans(id) ON DELETE CASCADE,
    title TEXT NOT NULL,
    description TEXT NOT NULL DEFAULT '',
    due_at INTEGER,
    status INTEGER NOT NULL DEFAULT 0
);

CREATE TABLE IF NOT EXISTS assessments (
    id TEXT PRIMARY KEY,
    subject TEXT NOT NULL,
    title TEXT NOT NULL,
    score REAL NOT NULL,
    max_score REAL NOT NULL,
    taken_at INTEGER NOT NULL,
    notes TEXT NOT NULL DEFAULT ''
);

CREATE TABLE IF NOT EXISTS interest_areas (
    id TEXT PRIMARY KEY,
    name TEXT NOT NULL,
    keywords TEXT NOT NULL DEFAULT ''
);

CREATE TABLE IF NOT EXISTS article_recommendations (
    id TEXT PRIMARY KEY,
    interest_area_id TEXT NOT NULL REFERENCES interest_areas(id) ON DELETE CASCADE,
    title TEXT NOT NULL,
    url TEXT NOT NULL,
    summary TEXT NOT NULL DEFAULT '',
    discovered_at INTEGER NOT NULL
);

CREATE TABLE IF NOT EXISTS dotfiles (
    id TEXT PRIMARY KEY,
    path TEXT NOT NULL UNIQUE,
    tracked INTEGER NOT NULL DEFAULT 1,
    last_backup_at INTEGER,
    checksum TEXT NOT NULL DEFAULT ''
);

CREATE TABLE IF NOT EXISTS monitored_topics (
    id TEXT PRIMARY KEY,
    topic TEXT NOT NULL,
    last_checked_at INTEGER NOT NULL,
    last_summary TEXT
);
)SQL";
    return db.execute(sql, error);
}

}  // namespace sophon::persistence
