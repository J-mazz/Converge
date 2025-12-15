#pragma once

#include <string>
#include <vector>

namespace omnisync::ingestion {

class PdfExtractor {
public:
  // Extracts text from a PDF file at path.
  // Scaffold returns empty.
  std::string extract_text(const std::string& path) const;
};

class SheetParser {
public:
  // Parses xlsx/csv and returns rows as strings.
  // Scaffold returns empty.
  std::vector<std::string> parse_rows(const std::string& path) const;
};

} // namespace omnisync::ingestion
