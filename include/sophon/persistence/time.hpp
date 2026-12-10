#pragma once

#include "sophon/core/types.hpp"

#include <cstdint>

namespace sophon::persistence {

std::int64_t to_millis(sophon::core::Timestamp ts);
sophon::core::Timestamp from_millis(std::int64_t ms);

}  // namespace sophon::persistence