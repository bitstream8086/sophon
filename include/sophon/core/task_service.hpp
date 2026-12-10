#pragma once

#include "repository.hpp"
#include "task.hpp"
#include "types.hpp"

#include <algorithm>
#include <chrono>
#include <vector>

namespace sophon::core {

class TaskService {
public:
    explicit TaskService(ITaskRepository& repository, Timestamp current = sophon::core::now())
        : repo_(repository), now_(current) {}

    Task add(Task task) {
        validate(task);
        return repo_.save(std::move(task));
    }

    bool complete(const Id& id, Timestamp at) {
        auto task = repo_.find(id);
        if (!task) return false;
        task->completed = true;
        task->completed_at = at;
        repo_.save(*task);
        return true;
    }

    std::vector<Task> all() const { return repo_.list(); }

    std::vector<Task> overdue() const {
        std::vector<Task> out;
        for (const auto& t : repo_.list()) {
            if (is_overdue(t, now_)) out.push_back(t);
        }
        return out;
    }

    std::vector<Task> upcoming(Timestamp horizon) const {
        std::vector<Task> out;
        for (const auto& t : repo_.list()) {
            if (t.completed) continue;
            if (t.due_at >= now_ && t.due_at <= horizon) out.push_back(t);
        }
        std::sort(out.begin(), out.end(),
                  [](const Task& a, const Task& b) { return a.due_at < b.due_at; });
        return out;
    }

    std::vector<Task> attention_needed(std::chrono::hours threshold) const {
        const Timestamp limit = now_ + threshold;
        std::vector<Task> out;
        for (const auto& t : repo_.list()) {
            if (t.completed) continue;
            if (t.due_at <= limit) out.push_back(t);
        }
        std::sort(out.begin(), out.end(),
                  [](const Task& a, const Task& b) { return a.due_at < b.due_at; });
        return out;
    }

private:
    ITaskRepository& repo_;
    Timestamp now_;
};

}  // namespace sophon::core
