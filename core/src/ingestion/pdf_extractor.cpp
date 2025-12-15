#include "omnisync/ingestion/ingestion.h"

namespace omnisync::ingestion {

std::string PdfExtractor::extract_text(const std::string& path) const {
#if defined(OMNISYNC_WITH_PDFIUM) && OMNISYNC_WITH_PDFIUM
  (void)path;
  // TODO: implement PDFium extraction.
  return {};
#else
  (void)path;
  return {};
#endif
}

} // namespace omnisync::ingestion
