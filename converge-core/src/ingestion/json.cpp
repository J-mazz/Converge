#if CONVERGE_USE_MODULES
module;

#include <cstddef>
#include <sstream>
#include <string>
#include <vector>

module converge.ingestion.json;

import converge.ingestion.models;
#else
#include "converge/ingestion/json.hpp"

#include <cstddef>
#include <sstream>
#include <string>
#include <vector>
#endif

namespace converge::ingestion {

namespace {
std::string escape_json(const std::string& s) {
  // Minimal escaping for scaffolding.
  std::string out;
  out.reserve(s.size() + 8);
  for (char c : s) {
    switch (c) {
    case '\\': out += "\\\\"; break;
    case '"': out += "\\\""; break;
    case '\n': out += "\\n"; break;
    case '\r': out += "\\r"; break;
    case '\t': out += "\\t"; break;
    default:
      out.push_back(c);
      break;
    }
  }
  return out;
}

const char* event_type_to_string(EventType t) {
  switch (t) {
  case EventType::MEETING: return "MEETING";
  case EventType::TASK: return "TASK";
  case EventType::BILL_PAYMENT: return "BILL_PAYMENT";
  case EventType::REMINDER: return "REMINDER";
  }
  return "REMINDER";
}

} // namespace

std::string calendar_entries_to_json(const std::vector<CalendarEntry>& entries) {
  std::ostringstream oss;
  oss << "{\"entries\":[";

  for (std::size_t i = 0; i < entries.size(); ++i) {
    const auto& e = entries[i];
    if (i) {
      oss << ",";
    }

    oss << "{";
    oss << "\"title\":\"" << escape_json(e.title) << "\",";
    oss << "\"description\":\"" << escape_json(e.description) << "\",";
    oss << "\"start_time_epoch\":" << e.start_time_epoch << ",";
    oss << "\"end_time_epoch\":" << e.end_time_epoch << ",";
    oss << "\"type\":\"" << event_type_to_string(e.type) << "\",";
    oss << "\"source_file\":\"" << escape_json(e.source_file) << "\",";
    oss << "\"confidence_score\":" << e.confidence_score << ",";
    oss << "\"amount_cents\":" << e.amount_cents;
    oss << "}";
  }

  oss << "]}";
  return oss.str();
}

} // namespace converge::ingestion
