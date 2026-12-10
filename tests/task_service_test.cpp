#include <sophon/core/task_service.hpp>
#include <sophon/persistence/database.hpp>
#include <sophon/persistence/schema.hpp>
#include <sophon/persistence/sqlite_task_repository.hpp>

#include <chrono>
#include <filesystem>
#include <iostream>

using namespace sophon::core;
using namespace sophon::persistence;

int main() {
    const std::string path = "/tmp/sophon_task_service_test.db";
    std::filesystem::remove(path);

    Database db;
    std::string err;
    if (!db.open(path, err) || !create_schema(db, err)) {
        std::cerr << "db: " << err << "\n";
        return 1;
    }
    SqliteTaskRepository repo(db);
    auto now = sophon::core::now();
    TaskService service(repo, now);

    Task t1;
    t1.title = "due soon";
    t1.due_at = now + std::chrono::hours(2);
    service.add(t1);

    Task t2;
    t2.title = "overdue";
    t2.due_at = now - std::chrono::hours(1);
    service.add(t2);

    if (service.overdue().size() != 1) { std::cerr << "overdue count\n"; return 1; }
    if (service.attention_needed(std::chrono::hours(24)).size() != 2) { std::cerr << "attention count\n"; return 1; }
    if (service.upcoming(now + std::chrono::hours(3)).size() != 1) { std::cerr << "upcoming count\n"; return 1; }

    auto all = service.all();
    service.complete(all[0].id, now);
    // one completed, so attention reduces
    if (service.attention_needed(std::chrono::hours(24)).size() != 1) { std::cerr << "complete effect\n"; return 1; }

    db.close();
    std::filesystem::remove(path);
    std::cout << "sophon.task_service: ok\n";
    return 0;
}
