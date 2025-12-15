#include "omnisync/ingestion/ingestion.h"

namespace omnisync::ingestion {

std::vector<std::string> SheetParser::parse_rows(const std::string& path) const {
#if defined(OMNISYNC_WITH_OPENXLSX) && OMNISYNC_WITH_OPENXLSX
  (void)path;
  // TODO: implement OpenXLSX parsing.
  return {};
#else
  (void)path;
  return {};
#endif
}

} // namespace omnisync::ingestion
