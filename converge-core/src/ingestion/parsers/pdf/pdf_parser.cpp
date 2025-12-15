#if CONVERGE_USE_MODULES
module;

#include <cstdint>
#include <memory>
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
#include <string>
#include <utility>
#include <vector>
#endif

namespace converge::ingestion {

// Phase 4 note:
// - Real PDF parsing should use PDFium (or similar) and MUST convert UTF-16LE -> UTF-8.
// - For now this parser is a best-effort stub that scans raw bytes for ASCII patterns.
class PdfParser final : public IDocumentParser {
public:
  std::pair<std::string, std::vector<CalendarEntry>> parse(const DocumentRaw& doc) override {
    // Best-effort: treat bytes as lossy text. Real PDFs won't yield meaningful output.
    std::string text;
    try {
      text = std::string(reinterpret_cast<const char*>(doc.data.data()), doc.data.size());
    } catch (...) {
      return {"", {}};
    }

    // If it looks like a real PDF, emit a helpful context string for the LLM/UI.
    if (doc.data.size() >= 4 && doc.data[0] == 0x25 && doc.data[1] == 0x50 &&
        doc.data[2] == 0x44 && doc.data[3] == 0x46) {
      // Keep any ASCII we may have found, but prepend a note.
      text = "[pdf-parser:stub] PDFium not linked; extracted text may be incomplete.\n" + text;
    }

    // For scaffolding we rely on the plain-text parser patterns by reusing the factory.
    // To avoid a dependency cycle, we simply return the (lossy) text and no entries.
    return {text, {}};
  }
};

std::unique_ptr<IDocumentParser> make_pdf_parser() {
  return std::make_unique<PdfParser>();
}

} // namespace converge::ingestion
