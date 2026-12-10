#pragma once

#include <string>

namespace sophon::core {

struct DotfileSyncResult {
    bool has_changes = false;
    bool committed = false;
    bool pushed = false;
    std::string message;
};

class DotfileManager {
public:
    // Returns true if the working tree has uncommitted changes.
    bool has_changes(const std::string& repo_path) const;

    // Stages all changes, commits with the given message, and pushes.
    // Does nothing if there are no changes.
    DotfileSyncResult sync(const std::string& repo_path, const std::string& commit_message) const;
};

}  // namespace sophon::core