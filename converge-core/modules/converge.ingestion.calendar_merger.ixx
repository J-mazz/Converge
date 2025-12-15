module;

#include <cstdint>
#include <vector>

export module converge.ingestion.calendar_merger;

import converge.ingestion.models;

export namespace converge::ingestion {

// Merges extracted entries into a master list with simple duplicate detection.
// Duplicate heuristic (Phase 4):
// - same type
// - same normalized title
// - start_time within tolerance_seconds (or both 0)
class CalendarMerger {
public:
  static std::vector<CalendarEntry> merge(const std::vector<CalendarEntry>& existing,
                                         const std::vector<CalendarEntry>& incoming,
                                         std::int64_t tolerance_seconds = 60);
};

} // namespace converge::ingestion
