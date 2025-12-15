module;

#include <memory>
#include <string>

export module converge.ingestion.ingestion_factory;

import converge.ingestion.iparser;

export namespace converge::ingestion {

class IngestionFactory {
public:
  // Creates a best-effort parser for the given MIME type.
  // Never returns nullptr; falls back to a plain-text parser.
  static std::unique_ptr<IDocumentParser> get_parser(const std::string& mime_type);
};

} // namespace converge::ingestion
