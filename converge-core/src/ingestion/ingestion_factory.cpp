#if CONVERGE_USE_MODULES
module;

#include <algorithm>
#include <cctype>
#include <memory>
#include <string>

module converge.ingestion.ingestion_factory;
#else
#include "converge/ingestion/ingestion_factory.hpp"

#include <algorithm>
#include <cctype>
#include <memory>
#include <string>
#endif

namespace converge::ingestion {

namespace {
std::string to_lower(std::string s) {
  std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
    return static_cast<char>(std::tolower(c));
  });
  return s;
}

} // namespace

// Implemented in parser translation units.
std::unique_ptr<IDocumentParser> make_plain_text_parser();
std::unique_ptr<IDocumentParser> make_csv_parser();
std::unique_ptr<IDocumentParser> make_pdf_parser();
std::unique_ptr<IDocumentParser> make_xlsx_parser();

std::unique_ptr<IDocumentParser> IngestionFactory::get_parser(const std::string& mime_type) {
  const auto m = to_lower(mime_type);

  if (m.find("application/pdf") != std::string::npos) {
    return make_pdf_parser();
  }

  if (m.find("spreadsheet") != std::string::npos ||
      m.find("application/vnd.ms-excel") != std::string::npos) {
    return make_xlsx_parser();
  }

  if (m.find("csv") != std::string::npos) {
    return make_csv_parser();
  }

  // Default
  return make_plain_text_parser();
}

} // namespace converge::ingestion
