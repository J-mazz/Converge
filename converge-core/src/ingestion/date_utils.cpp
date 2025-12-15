#if CONVERGE_USE_MODULES
module;

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <string>

module converge.ingestion.date_utils;
#else
#include "converge/ingestion/date_utils.hpp"

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <optional>
#include <string>
#endif

namespace converge::ingestion {

std::optional<std::int64_t> parse_iso_date_utc(const std::string& yyyy_mm_dd) {
  // Format: YYYY-MM-DD
  if (yyyy_mm_dd.size() != 10 || yyyy_mm_dd[4] != '-' || yyyy_mm_dd[7] != '-') {
    return std::nullopt;
  }

  const int y = std::atoi(yyyy_mm_dd.substr(0, 4).c_str());
  const unsigned m = static_cast<unsigned>(std::atoi(yyyy_mm_dd.substr(5, 2).c_str()));
  const unsigned d = static_cast<unsigned>(std::atoi(yyyy_mm_dd.substr(8, 2).c_str()));

  using namespace std::chrono;

  const year_month_day ymd{year{y}, month{m}, day{d}};
  if (!ymd.ok()) {
    return std::nullopt;
  }

  const sys_days days = sys_days{ymd};
  const sys_time<std::chrono::seconds> tp = sys_time<std::chrono::seconds>(days);
  return tp.time_since_epoch().count();
}

} // namespace converge::ingestion
