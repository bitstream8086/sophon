#pragma once

#include "repository.hpp"
#include "subject.hpp"
#include "types.hpp"

#include <optional>
#include <stdexcept>
#include <vector>

namespace sophon::core {

class SubjectService {
public:
    explicit SubjectService(ISubjectRepository& repository) : repo_(repository) {}

    Subject add_subject(Subject subject) {
        validate(subject);
        return repo_.save(std::move(subject));
    }

    std::optional<Subject> find_subject(const Id& id) const {
        return repo_.find(id);
    }

    std::vector<Subject> subjects() const { return repo_.list(); }

    Unit add_unit(const Id& subject_id, Unit unit) {
        auto subject = repo_.find(subject_id);
        if (!subject) throw std::invalid_argument("subject not found");
        validate(unit);
        unit.subject_id = subject_id;
        subject->units.push_back(unit);
        auto saved = repo_.save(*subject);
        return saved.units.back();
    }

    bool update_progress(const Id& subject_id, const Id& unit_id, int progress_percent) {
        auto subject = repo_.find(subject_id);
        if (!subject) return false;
        for (auto& u : subject->units) {
            if (u.id == unit_id) {
                if (progress_percent < 0 || progress_percent > 100) return false;
                u.progress_percent = progress_percent;
                if (progress_percent >= 100) u.status = Unit::Status::Done;
                else if (progress_percent > 0) u.status = Unit::Status::InProgress;
                repo_.save(*subject);
                return true;
            }
        }
        return false;
    }

    bool set_unit_status(const Id& subject_id, const Id& unit_id, Unit::Status status) {
        auto subject = repo_.find(subject_id);
        if (!subject) return false;
        for (auto& u : subject->units) {
            if (u.id == unit_id) {
                u.status = status;
                if (status == Unit::Status::Done) u.progress_percent = 100;
                repo_.save(*subject);
                return true;
            }
        }
        return false;
    }

    void remove_subject(const Id& id) { repo_.remove(id); }

private:
    ISubjectRepository& repo_;
};

}  // namespace sophon::core
