#include <sophon/core/dotfile_manager.hpp>
#include <sophon/persistence/database.hpp>
#include <sophon/persistence/schema.hpp>
#include <sophon/persistence/sqlite_interest_repository.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <cstdlib>

using namespace sophon::persistence;
using namespace sophon::core;

int main() {
    // Interest repository
    const std::string dbpath = "/tmp/sophon_research_test.db";
    std::filesystem::remove(dbpath);
    Database db;
    std::string err;
    if (!db.open(dbpath, err) || !create_schema(db, err)) { std::cerr << "db: " << err << "\n"; return 1; }
    SqliteInterestAreaRepository irepo(db);
    InterestArea area;
    area.name = "machine learning";
    area.keywords = {"neural", "transformer"};
    auto saved = irepo.save(area);
    if (saved.id.empty()) { std::cerr << "interest id\n"; return 1; }
    auto found = irepo.find(saved.id);
    if (!found || found->keywords.size() != 2) { std::cerr << "interest find\n"; return 1; }
    if (irepo.list().size() != 1) { std::cerr << "interest list\n"; return 1; }

    // Dotfile manager with temp git repo
    const std::string gitrepo = "/tmp/sophon_dotfiles_repo";
    std::error_code ec;
    std::filesystem::remove_all(gitrepo, ec);
    std::filesystem::create_directories(gitrepo);
    if (std::system(("git -C " + gitrepo + " init -q").c_str()) != 0) { std::cerr << "git init\n"; return 1; }
    if (std::system(("git -C " + gitrepo + " config user.email t@t.com").c_str()) != 0) { std::cerr << "git config\n"; return 1; }
    if (std::system(("git -C " + gitrepo + " config user.name t").c_str()) != 0) { std::cerr << "git config2\n"; return 1; }
    {
        std::ofstream f(gitrepo + "/dotfile.txt");
        f << "hello";
    }
    DotfileManager mgr;
    if (!mgr.has_changes(gitrepo)) { std::cerr << "expected changes\n"; return 1; }
    auto res = mgr.sync(gitrepo, "test commit");
    if (!res.committed) { std::cerr << "commit failed: " << res.message << "\n"; return 1; }
    if (mgr.has_changes(gitrepo)) { std::cerr << "changes remain\n"; return 1; }

    db.close();
    std::filesystem::remove(dbpath);
    std::filesystem::remove_all(gitrepo, ec);
    std::cout << "sophon.research_dotfiles: ok\n";
    return 0;
}
