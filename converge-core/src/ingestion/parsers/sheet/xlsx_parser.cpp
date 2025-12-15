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
// - Real XLSX parsing should use OpenXLSX (or a similar library).
// - XLSX is a ZIP container; OpenXLSX expects file paths or streams.
// - This implementation is a placeholder to keep the module building.
class XlsxParser final : public IDocumentParser {
public:
  std::pair<std::string, std::vector<CalendarEntry>> parse(const DocumentRaw& doc) override {
    (void)doc;
    return {"[xlsx-parser:stub] OpenXLSX not linked in this build.", {}};
  }
};

std::unique_ptr<IDocumentParser> make_xlsx_parser() {
  return std::make_unique<XlsxParser>();
}

} // namespace converge::ingestion
