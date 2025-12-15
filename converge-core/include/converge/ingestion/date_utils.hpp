#pragma once

#if CONVERGE_USE_MODULES
import converge.ingestion.date_utils;
#else

#include <cstdint>
#include <optional>
#include <string>

namespace converge::ingestion {

// Parses YYYY-MM-DD to Unix epoch seconds at 00:00:00 UTC.
std::optional<std::int64_t> parse_iso_date_utc(const std::string& yyyy_mm_dd);

} // namespace converge::ingestion

#endif
