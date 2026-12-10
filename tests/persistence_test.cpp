#include <sophon/core/task.hpp>
#include <sophon/core/types.hpp>
#include <sophon/persistence/database.hpp>
#include <sophon/persistence/schema.hpp>
#include <sophon/persistence/sqlite_task_repository.hpp>

#include <chrono>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <stdexcept>

using namespace sophon::core;
using namespace sophon::persistence;

int main() {
    const std::string path = "/tmp/sophon_persist_test.db";
    std::filesystem::remove(path);

    Database db;
    std::string err;
    if (!db.open(path, err)) { std::cerr << "open: " << err << "\n"; return 1; }
    if (!create_schema(db, err)) { std::cerr << "schema: " << err << "\n"; return 1; }

    SqliteTaskRepository repo(db);

    Task t;
    t.title = "deadline task";
    t.due_at = now() + std::chrono::hours(24);
    t.priority = Priority::High;
    auto saved = repo.save(t);
    if (saved.id.empty()) { std::cerr << "id not assigned\n"; return 1; }

    auto found = repo.find(saved.id);
    if (!found) { std::cerr << "find failed\n"; return 1; }
    if (found->title != "deadline task") { std::cerr << "title mismatch\n"; return 1; }

    auto all = repo.list();
    if (all.size() != 1) { std::cerr << "list size mismatch\n"; return 1; }

    saved.completed = true;
    saved.completed_at = now();
    repo.save(saved);
    auto found2 = repo.find(saved.id);
    if (!found2 || !found2->completed) { std::cerr << "update failed\n"; return 1; }

    repo.remove(saved.id);
    if (repo.find(saved.id)) { std::cerr << "remove failed\n"; return 1; }
    if (!repo.list().empty()) { std::cerr << "list not empty after remove\n"; return 1; }

    db.close();
    std::filesystem::remove(path);
    std::cout << "sophon.persistence: ok\n";
    return 0;
}
