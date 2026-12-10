#pragma once

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace sophon::core {

using Id = std::string;
using Timestamp = std::chrono::system_clock::time_point;

enum class Priority { Low, Normal, High };

inline Timestamp now() { return std::chrono::system_clock::now(); }

}  // namespace sophon::core
