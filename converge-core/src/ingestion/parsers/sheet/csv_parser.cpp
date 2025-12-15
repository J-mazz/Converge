#if CONVERGE_USE_MODULES
module;

#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

module converge.ingestion.ingestion_factory;

import converge.ingestion.iparser;
import converge.ingestion.models;
#else
#include "converge/ingestion/iparser.hpp"

#include <cstdint>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
#endif

namespace converge::ingestion {

namespace {
std::string bytes_to_string_lossy(const std::vector<std::uint8_t>& data) {
  return std::string(reinterpret_cast<const char*>(data.data()), data.size());
}

} // namespace

class CsvParser final : public IDocumentParser {
public:
  std::pair<std::string, std::vector<CalendarEntry>> parse(const DocumentRaw& doc) override {
    // CSV is still text; reuse plain-text regex logic by delegating.
    // To avoid cyclic deps, we keep it simple and treat as a single text blob.
    const std::string text = bytes_to_string_lossy(doc.data);

    // Minimal extraction: look for any line containing "Due:" and keep it for LLM.
    std::vector<CalendarEntry> entries;

    std::istringstream iss(text);
    std::string line;
    while (std::getline(iss, line)) {
      if (line.find("Due:") != std::string::npos) {
        CalendarEntry e;
        e.title = "CSV Due Item";
        e.description = line;
        e.type = EventType::TASK;
        e.source_file = doc.filename;
        e.confidence_score = 0.70f;
        entries.push_back(std::move(e));
      }
    }

    return {text, entries};
  }
};

std::unique_ptr<IDocumentParser> make_csv_parser() {
  return std::make_unique<CsvParser>();
}

} // namespace converge::ingestion
