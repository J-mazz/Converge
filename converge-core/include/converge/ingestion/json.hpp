#pragma once

#if CONVERGE_USE_MODULES
import converge.ingestion.json;
#else

#include "converge/ingestion/models.hpp"

#include <string>
#include <vector>

namespace converge::ingestion {

// Minimal JSON emission for native UI bridging.
// NOTE: This is deliberately lightweight and does not attempt full JSON escaping.
// It is suitable for unit tests and scaffolding; replace with a real JSON lib later.
std::string calendar_entries_to_json(const std::vector<CalendarEntry>& entries);

} // namespace converge::ingestion

#endif
