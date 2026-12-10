#include <sophon/core/task_service.hpp>
#include <sophon/persistence/database.hpp>
#include <sophon/persistence/schema.hpp>
#include <sophon/persistence/sqlite_task_repository.hpp>

#include "crow.h"

#include <chrono>
#include <iostream>
#include <string>

using namespace sophon::core;
using namespace sophon::persistence;

int main(int argc, char** argv) {
    std::string db_path = "sophon.db";
    if (argc > 1) db_path = argv[1];

    Database db;
    std::string err;
    if (!db.open(db_path, err)) { std::cerr << "open: " << err << "\n"; return 1; }
    if (!create_schema(db, err)) { std::cerr << "schema: " << err << "\n"; return 1; }

    SqliteTaskRepository repo(db);
    TaskService service(repo, now());

    crow::SimpleApp app;

    CROW_ROUTE(app, "/")([&](const crow::request& /*req*/) {
        auto tasks = service.all();
        std::string html = "<html><body><h1>Sophon</h1>";
        html += "<form method='POST' action='/add'>";
        html += "Title: <input name='title'> Due in hours: <input name='hours' value='24'> <button>Add</button></form>";
        html += "<h2>Tasks</h2><ul>";
        for (const auto& t : tasks) {
            html += "<li>" + std::string(t.completed ? "[x] " : "[ ] ") + t.title + "</li>";
        }
        html += "</ul></body></html>";
        return crow::response(html);
    });

    CROW_ROUTE(app, "/add").methods("POST"_method)([&](const crow::request& req) {
        auto title = req.get_body_params().get("title");
        auto hours = req.get_body_params().get("hours");
        try {
            sophon::core::Task t;
            t.title = title ? title : "";
            int h = hours ? std::stoi(hours) : 24;
            t.due_at = now() + std::chrono::hours(h);
            service.add(t);
        } catch (...) {
        }
        crow::response res(303);
        res.add_header("Location", "/");
        return res;
    });

    app.port(8080).multithreaded().run();
    db.close();
    return 0;
}
