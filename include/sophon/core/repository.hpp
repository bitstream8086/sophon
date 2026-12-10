#pragma once

#include "assessment.hpp"
#include "dotfile.hpp"
#include "interest.hpp"
#include "subject.hpp"
#include "task.hpp"
#include "types.hpp"

#include <optional>
#include <vector>

namespace sophon::core {

class ITaskRepository {
public:
    virtual ~ITaskRepository() = default;
    // Saves (inserts or updates). Returns the stored task, with id assigned if empty.
    virtual Task save(Task task) = 0;
    virtual std::optional<Task> find(const Id& id) const = 0;
    virtual std::vector<Task> list() const = 0;
    virtual void remove(const Id& id) = 0;
};

class ISubjectRepository {
public:
    virtual ~ISubjectRepository() = default;
    virtual Subject save(Subject subject) = 0;
    virtual std::optional<Subject> find(const Id& id) const = 0;
    virtual std::vector<Subject> list() const = 0;
    virtual void remove(const Id& id) = 0;
};

class IAssessmentRepository {
public:
    virtual ~IAssessmentRepository() = default;
    virtual Assessment save(Assessment assessment) = 0;
    virtual std::optional<Assessment> find(const Id& id) const = 0;
    virtual std::vector<Assessment> list() const = 0;
    virtual std::vector<Assessment> list_by_subject(const std::string& subject) const = 0;
    virtual void remove(const Id& id) = 0;
};

class IInterestAreaRepository {
public:
    virtual ~IInterestAreaRepository() = default;
    virtual InterestArea save(InterestArea area) = 0;
    virtual std::optional<InterestArea> find(const Id& id) const = 0;
    virtual std::vector<InterestArea> list() const = 0;
    virtual void remove(const Id& id) = 0;
};

class IDotfileRepository {
public:
    virtual ~IDotfileRepository() = default;
    virtual DotfileEntry save(DotfileEntry entry) = 0;
    virtual std::optional<DotfileEntry> find(const Id& id) const = 0;
    virtual std::vector<DotfileEntry> list() const = 0;
    virtual void remove(const Id& id) = 0;
};


}  // namespace sophon::core
