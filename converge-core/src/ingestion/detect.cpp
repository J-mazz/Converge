#if CONVERGE_USE_MODULES
module;

#include <cstdint>
#include <string>
#include <vector>

module converge.ingestion.detect;
#else
#include "converge/ingestion/detect.hpp"
#endif

namespace converge::ingestion {

std::string detect_mime_type(const std::vector<std::uint8_t>& data) {
  if (data.size() >= 4) {
    // PDF: %PDF
    if (data[0] == 0x25 && data[1] == 0x50 && data[2] == 0x44 && data[3] == 0x46) {
      return "application/pdf";
    }

    // ZIP container (XLSX, DOCX, etc.): PK\x03\x04
    if (data[0] == 0x50 && data[1] == 0x4B && data[2] == 0x03 && data[3] == 0x04) {
      // We treat as XLSX for now; in real impl inspect [Content_Types].xml.
      return "application/vnd.openxmlformats-officedocument.spreadsheetml.sheet";
    }
  }

  // Default: treat as text/csv-ish
  return "text/plain";
}

} // namespace converge::ingestion
