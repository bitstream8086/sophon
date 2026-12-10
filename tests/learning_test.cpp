#include <sophon/core/analysis.hpp>
#include <sophon/core/report.hpp>
#include <sophon/core/assessment_service.hpp>
#include <sophon/core/simple_learning_recommender.hpp>
#include <sophon/core/subject_service.hpp>
#include <sophon/persistence/database.hpp>
#include <sophon/persistence/schema.hpp>
#include <sophon/persistence/sqlite_assessment_repository.hpp>
#include <sophon/persistence/sqlite_subject_repository.hpp>

#include <chrono>
#include <filesystem>
#include <iostream>

using namespace sophon::core;
using namespace sophon::persistence;

int main() {
    const std::string path = "/tmp/sophon_learning_test.db";
    std::filesystem::remove(path);

    Database db;
    std::string err;
    if (!db.open(path, err) || !create_schema(db, err)) {
        std::cerr << "db: " << err << "\n";
        return 1;
    }

    SqliteSubjectRepository subjRepo(db);
    SubjectService subjService(subjRepo);

    Subject s;
    s.name = "Mathematics";
    s.description = "math";
    auto savedSubject = subjService.add_subject(s);
    if (savedSubject.id.empty()) { std::cerr << "subject id\n"; return 1; }

    Unit u;
    u.title = "Algebra";
    u.progress_percent = 20;
    auto savedUnit = subjService.add_unit(savedSubject.id, u);
    if (savedUnit.id.empty()) { std::cerr << "unit id\n"; return 1; }

    LearningResource r;
    r.title = "Algebra textbook";
    r.url = "http://example.com";
    r.kind = "book";
    // attach via subject reload
    auto subj = subjService.find_subject(savedSubject.id);
    if (!subj) { std::cerr << "find subject\n"; return 1; }
    subj->units.back().resources.push_back(r);
    subjRepo.save(*subj);

    auto reloaded = subjService.find_subject(savedSubject.id);
    if (!reloaded || reloaded->units.size() != 1 || reloaded->units[0].resources.size() != 1) {
        std::cerr << "resource persist\n";
        return 1;
    }

    if (!subjService.update_progress(savedSubject.id, savedUnit.id, 50)) { std::cerr << "update progress\n"; return 1; }
    auto after = subjService.find_subject(savedSubject.id);
    if (after->units[0].progress_percent != 50 || after->units[0].status != Unit::Status::InProgress) {
        std::cerr << "progress status\n";
        return 1;
    }

    // assessments
    SqliteAssessmentRepository assRepo(db);
    AssessmentService assService(assRepo);
    for (int i = 0; i < 4; ++i) {
        Assessment a;
        a.subject = "Mathematics";
        a.title = "quiz" + std::to_string(i);
        a.score = 6 + i;
        a.max_score = 10;
        a.taken_at = now() + std::chrono::hours(i);
        assService.add(a);
    }
    auto list = assService.by_subject("Mathematics");
    if (list.size() != 4) { std::cerr << "assessment count\n"; return 1; }

    auto report = build_progress_report(list, now());
    if (report.assessment_count != 4) { std::cerr << "report count\n"; return 1; }

    Trend tr = analyze_trend(list, 5.0);
    if (tr != Trend::Improving) { std::cerr << "trend expected improving\n"; return 1; }

    // recommender
    SimpleLearningRecommender rec;
    auto subjects = subjService.subjects();
    auto recs = rec.recommend_next(subjects, list);
    if (recs.empty() || recs[0].subject_id != savedSubject.id) { std::cerr << "recommendation\n"; return 1; }

    db.close();
    std::filesystem::remove(path);
    std::cout << "sophon.learning: ok\n";
    return 0;
}
