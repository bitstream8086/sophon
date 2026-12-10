#pragma once

#include <string>

namespace sophon::persistence {

std::string generate_id(const std::string& prefix = "id");

}  // namespace sophon::persistence