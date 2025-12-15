#if CONVERGE_USE_MODULES
module;

#include <cstdint>
#include <cstdlib>
#include <regex>
#include <string>
#include <utility>
#include <vector>

module converge.ingestion.ingestion_factory;

import converge.ingestion.date_utils;
import converge.ingestion.iparser;
import converge.ingestion.models;
#else
#include "converge/ingestion/iparser.hpp"
#include "converge/ingestion/date_utils.hpp"

#include <cstdint>
#include <cstdlib>
#include <regex>
#include <string>
#include <utility>
#include <vector>
#endif

namespace converge::ingestion {

namespace {
std::string bytes_to_string_lossy(const std::vector<std::uint8_t>& data) {
  // Assumes UTF-8/ASCII. For Phase 4 scaffolding this is sufficient.
  return std::string(reinterpret_cast<const char*>(data.data()), data.size());
}

std::int64_t parse_amount_cents(const std::string& dollars) {
  // Accept "500" or "500.00".
  const auto pos = dollars.find('.');
  if (pos == std::string::npos) {
    return static_cast<std::int64_t>(std::atoll(dollars.c_str())) * 100;
  }

  const auto whole = dollars.substr(0, pos);
  auto frac = dollars.substr(pos + 1);
  if (frac.size() == 1) frac.push_back('0');
  if (frac.size() > 2) frac = frac.substr(0, 2);

  return static_cast<std::int64_t>(std::atoll(whole.c_str())) * 100 +
         static_cast<std::int64_t>(std::atoll(frac.c_str()));
}

} // namespace

class PlainTextParser final : public IDocumentParser {
public:
  std::pair<std::string, std::vector<CalendarEntry>> parse(const DocumentRaw& doc) override {
    std::vector<CalendarEntry> entries;

    std::string text;
    try {
      text = bytes_to_string_lossy(doc.data);
    } catch (...) {
      return {"", {}};
    }

    // Fast path: explicit due dates
    // Examples:
    //  - "Due: 2025-12-31"
    //  - "Due Date: 2025-12-31"
    const std::regex due_date_pattern(R"((Due(?:\s+Date)?):\s*(\d{4}-\d{2}-\d{2}))");
    for (std::sregex_iterator it(text.begin(), text.end(), due_date_pattern), end; it != end; ++it) {
      const auto& m = *it;
      const auto date_str = m[2].str();
      const auto epoch = parse_iso_date_utc(date_str).value_or(0);

      CalendarEntry e;
      e.title = "Extracted Deadline";
      e.description = "Detected explicit due date: " + date_str;
      e.start_time_epoch = epoch;
      e.end_time_epoch = 0;
      e.type = EventType::TASK;
      e.source_file = doc.filename;
      e.confidence_score = 0.90f;
      entries.push_back(std::move(e));
    }

    // Fast path: bill-style amounts
    // Example: "Due: $500" or "Due: $500.00"
    const std::regex due_amount_pattern(R"(Due:\s*\$\s*(\d+(?:\.\d{1,2})?))");
    for (std::sregex_iterator it(text.begin(), text.end(), due_amount_pattern), end; it != end; ++it) {
      const auto& m = *it;

      CalendarEntry e;
      e.title = "Payment Due";
      e.description = "Detected bill payment amount";
      e.start_time_epoch = 0;
      e.end_time_epoch = 0;
      e.type = EventType::BILL_PAYMENT;
      e.source_file = doc.filename;
      e.confidence_score = 0.85f;
      e.amount_cents = parse_amount_cents(m[1].str());
      entries.push_back(std::move(e));
    }

    return {text, entries};
  }
};

// Factory hooks referenced by ingestion_factory.cpp
std::unique_ptr<IDocumentParser> make_plain_text_parser() {
  return std::make_unique<PlainTextParser>();
}

} // namespace converge::ingestion
