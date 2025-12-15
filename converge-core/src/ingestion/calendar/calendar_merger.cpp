#if CONVERGE_USE_MODULES
module;

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>

module converge.ingestion.calendar_merger;
#else
#include "converge/ingestion/calendar_merger.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <string>
#include <vector>
#endif

namespace converge::ingestion {

namespace {
std::string normalize_title(std::string s) {
  // Lowercase + trim consecutive whitespace.
  for (auto& c : s) {
    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  }

  std::string out;
  out.reserve(s.size());
  bool in_ws = false;
  for (char c : s) {
    const bool ws = (c == ' ' || c == '\t' || c == '\n' || c == '\r');
    if (ws) {
      if (!in_ws) {
        out.push_back(' ');
      }
      in_ws = true;
    } else {
      out.push_back(c);
      in_ws = false;
    }
  }

  // Trim
  while (!out.empty() && out.front() == ' ') out.erase(out.begin());
  while (!out.empty() && out.back() == ' ') out.pop_back();
  return out;
}

bool is_duplicate(const CalendarEntry& a, const CalendarEntry& b, std::int64_t tolerance_seconds) {
  if (a.type != b.type) return false;
  if (normalize_title(a.title) != normalize_title(b.title)) return false;

  // If both unknown/ambiguous times, treat as duplicate.
  if (a.start_time_epoch == 0 && b.start_time_epoch == 0) return true;

  const auto diff = a.start_time_epoch > b.start_time_epoch
      ? (a.start_time_epoch - b.start_time_epoch)
      : (b.start_time_epoch - a.start_time_epoch);

  return diff <= tolerance_seconds;
}

} // namespace

std::vector<CalendarEntry> CalendarMerger::merge(const std::vector<CalendarEntry>& existing,
                                                const std::vector<CalendarEntry>& incoming,
                                                std::int64_t tolerance_seconds) {
  std::vector<CalendarEntry> out = existing;

  for (const auto& e : incoming) {
    const bool dup = std::any_of(out.begin(), out.end(), [&](const CalendarEntry& cur) {
      return is_duplicate(cur, e, tolerance_seconds);
    });

    if (!dup) {
      out.push_back(e);
    }
  }

  return out;
}

} // namespace converge::ingestion
