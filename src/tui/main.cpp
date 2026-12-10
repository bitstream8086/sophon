#include <sophon/core/task_service.hpp>
#include <sophon/persistence/database.hpp>
#include <sophon/persistence/schema.hpp>
#include <sophon/persistence/sqlite_task_repository.hpp>

#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

#include <chrono>
#include <iostream>
#include <string>

using namespace ftxui;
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

    std::string title;
    std::string hours = "24";
    std::string status;

    auto input_title = Input(&title, "task title");
    auto input_hours = Input(&hours, "due in hours");
    auto screen = ScreenInteractive::TerminalOutput();
    auto button_add = Button("Add task", [&] {
        try {
            sophon::core::Task t;
            t.title = title;
            int h = std::stoi(hours);
            t.due_at = now() + std::chrono::hours(h);
            service.add(t);
            title.clear();
            status = "added";
        } catch (const std::exception& e) {
            status = std::string("error: ") + e.what();
        }
    });
    auto button_quit = Button("Quit", [&] { screen.ExitLoopClosure()(); });

    auto container = Container::Vertical({
        input_title,
        input_hours,
        button_add,
        button_quit,
    });

    auto renderer = Renderer(container, [&] {
        auto tasks = service.all();
        std::vector<Element> rows;
        for (const auto& t : tasks) {
            std::string line = (t.completed ? "[x] " : "[ ] ") + t.title;
            rows.push_back(text(line));
        }
        if (rows.empty()) rows.push_back(text("(no tasks)"));
        return vbox({
            text("Sophon TUI") | bold,
            separator(),
            hbox({ text("Title: "), input_title->Render() }),
            hbox({ text("Due in hours: "), input_hours->Render() }),
            hbox({ button_add->Render(), button_quit->Render() }),
            text(status),
            separator(),
            text("Tasks:") | bold,
            vbox(rows),
        });
    });

    screen.Loop(renderer);
    db.close();
    return 0;
}
