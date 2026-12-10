#include "sophon/core/dotfile_manager.hpp"

#include <cstdio>
#include <cstdlib>
#include <string>

namespace sophon::core {

namespace {
std::string run_capture(const std::string& cmd) {
    std::string out;
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) return out;
    char buf[256];
    while (fgets(buf, sizeof(buf), pipe)) out += buf;
    pclose(pipe);
    return out;
}
int run(const std::string& cmd) {
    return std::system(cmd.c_str());
}
std::string quote(const std::string& s) { return "\"" + s + "\""; }
}  // namespace

bool DotfileManager::has_changes(const std::string& repo_path) const {
    const std::string cmd = "git -C " + quote(repo_path) + " status --porcelain 2>/dev/null";
    return !run_capture(cmd).empty();
}

DotfileSyncResult DotfileManager::sync(const std::string& repo_path, const std::string& commit_message) const {
    DotfileSyncResult res;
    res.has_changes = has_changes(repo_path);
    if (!res.has_changes) {
        res.message = "no changes";
        return res;
    }
    if (run("git -C " + quote(repo_path) + " add -A") != 0) {
        res.message = "git add failed";
        return res;
    }
    // check staged changes
    if (run("git -C " + quote(repo_path) + " diff --cached --quiet") == 0) {
        res.message = "nothing staged";
        return res;
    }
    const std::string commit_cmd = "git -C " + quote(repo_path) + " commit -m " + quote(commit_message);
    if (run(commit_cmd) != 0) {
        res.message = "git commit failed";
        return res;
    }
    res.committed = true;
    if (run("git -C " + quote(repo_path) + " push") == 0) {
        res.pushed = true;
        res.message = "committed and pushed";
    } else {
        res.message = "committed, push failed";
    }
    return res;
}

}  // namespace sophon::core
