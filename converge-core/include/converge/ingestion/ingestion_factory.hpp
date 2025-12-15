#pragma once

#if CONVERGE_USE_MODULES
import converge.ingestion.ingestion_factory;
#else

#include "converge/ingestion/iparser.hpp"

#include <memory>
#include <string>

namespace converge::ingestion {

class IngestionFactory {
public:
  // Creates a best-effort parser for the given MIME type.
  // Never returns nullptr; falls back to a plain-text parser.
  static std::unique_ptr<IDocumentParser> get_parser(const std::string& mime_type);
};

} // namespace converge::ingestion

#endif
