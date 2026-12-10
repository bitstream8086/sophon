#pragma once

#include "sophon/persistence/database.hpp"

#include <string>

namespace sophon::persistence {

// Creates all tables if they do not exist. Returns true on success.
bool create_schema(Database& db, std::string& error);

}  // namespace sophon::persistence