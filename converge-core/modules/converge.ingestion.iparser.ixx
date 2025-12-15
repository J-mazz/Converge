module;

#include <string>
#include <utility>
#include <vector>

export module converge.ingestion.iparser;

import converge.ingestion.models;

export namespace converge::ingestion {

class IDocumentParser {
public:
  virtual ~IDocumentParser() = default;

  // Returns: {raw_text_for_llm, extracted_entries}
  // Implementations should be best-effort and avoid throwing.
  virtual std::pair<std::string, std::vector<CalendarEntry>> parse(const DocumentRaw& doc) = 0;
};

} // namespace converge::ingestion
