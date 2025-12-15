module;

#include <cstdint>
#include <optional>
#include <string>

export module converge.ingestion.date_utils;

export namespace converge::ingestion {

// Parses YYYY-MM-DD to Unix epoch seconds at 00:00:00 UTC.
std::optional<std::int64_t> parse_iso_date_utc(const std::string& yyyy_mm_dd);

} // namespace converge::ingestion
