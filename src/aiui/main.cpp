#include <sophon/core/analysis.hpp>
#include <sophon/core/recommendations.hpp>
#include <sophon/core/simple_learning_recommender.hpp>
#include <sophon/core/subject_service.hpp>
#include <sophon/core/task_service.hpp>
#include <sophon/persistence/database.hpp>
#include <sophon/persistence/schema.hpp>
#include <sophon/persistence/sqlite_assessment_repository.hpp>
#include <sophon/persistence/sqlite_subject_repository.hpp>
#include <sophon/persistence/sqlite_task_repository.hpp>

#include <iostream>
#include <sstream>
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

    SqliteTaskRepository taskRepo(db);
    TaskService taskService(taskRepo, now());

    SqliteSubjectRepository subjRepo(db);
    SubjectService subjService(subjRepo);

    SqliteAssessmentRepository assRepo(db);

    SimpleLearningRecommender recommender;

    std::cout << "Sophon AIUI. Type 'help' for commands.\n";
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd.empty()) continue;
        if (cmd == "quit" || cmd == "exit") break;
        if (cmd == "help") {
            std::cout << "commands: tasks list | task add <title> [hours] | task complete <id> | subjects list | assessments list | recommend | help | quit\n";
        } else if (cmd == "tasks" ) {
            std::string sub; iss >> sub;
            if (sub == "list") {
                for (const auto& t : taskService.all()) {
                    std::cout << t.id << " " << (t.completed ? "[x]" : "[ ]") << " " << t.title << "\n";
                }
            }
        } else if (cmd == "task") {
            std::string sub; iss >> sub;
            if (sub == "add") {
                std::string title; int hours = 24;
                iss >> std::ws;
                std::getline(iss, title);
                // split trailing hours? simple: title only
                Task t; t.title = title; t.due_at = now() + std::chrono::hours(hours);
                auto saved = taskService.add(t);
                std::cout << "added " << saved.id << "\n";
            } else if (sub == "complete") {
                std::string id; iss >> id;
                if (taskService.complete(id, now())) std::cout << "completed\n"; else std::cout << "not found\n";
            }
        } else if (cmd == "subjects") {
            std::string sub; iss >> sub;
            if (sub == "list") {
                for (const auto& s : subjService.subjects()) {
                    std::cout << s.id << " " << s.name << " (" << s.units.size() << " units)\n";
                }
            }
        } else if (cmd == "assessments") {
            std::string sub; iss >> sub;
            if (sub == "list") {
                for (const auto& a : assRepo.list()) {
                    std::cout << a.id << " " << a.subject << " " << a.score << "/" << a.max_score << "\n";
                }
            }
        } else if (cmd == "recommend") {
            auto subjects = subjService.subjects();
            auto assessments = assRepo.list();
            auto recs = recommender.recommend_next(subjects, assessments);
            for (const auto& r : recs) {
                std::cout << r.suggested_todo << " | " << r.rationale << "\n";
            }
        } else {
            std::cout << "unknown command\n";
        }
    }

    db.close();
    return 0;
}
