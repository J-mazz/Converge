#if CONVERGE_USE_MODULES
module;

#include <cstdint>
#include <memory>
#include <string>
#include <utility>
#include <vector>

module converge.nodes.ingestion_nodes;

import converge.graph.context;
import converge.graph.inode;

import converge.ingestion.detect;
import converge.ingestion.ingestion_factory;
import converge.ingestion.json;
import converge.ingestion.models;
#else
#include "converge/graph/inode.hpp"

#include "converge/nodes/ingestion_nodes.hpp"

#include "converge/ingestion/detect.hpp"
#include "converge/ingestion/ingestion_factory.hpp"
#include "converge/ingestion/json.hpp"
#include "converge/ingestion/models.hpp"
#endif

namespace converge::graph {

namespace {

class NodeIngestDoc final : public INode {
public:
  std::string id() const override { return "NODE_INGEST_DOC"; }

  bool execute(AgentContext& ctx) override {
    // Phase 4 performance rule:
    // This node may do heavy parsing (PDF/XLSX). Call it from a worker thread in native UI.

    const auto file_data = ctx.get<std::vector<std::uint8_t>>("uploaded_file_bytes");
    const auto filename = ctx.get<std::string>("uploaded_filename");

    if (!file_data || !filename) {
      ctx.has_error = true;
      ctx.last_error_msg = "ingest: missing uploaded_file_bytes or uploaded_filename";
      return false;
    }

    std::string mime_type;
    if (auto m = ctx.get<std::string>("uploaded_mime_type")) {
      mime_type = *m;
    } else {
      mime_type = converge::ingestion::detect_mime_type(*file_data);
    }

    converge::ingestion::DocumentRaw doc{*filename, *file_data, mime_type};

    auto parser = converge::ingestion::IngestionFactory::get_parser(doc.mime_type);
    if (!parser) {
      ctx.has_error = true;
      ctx.last_error_msg = "ingest: parser factory returned null";
      return false;
    }

    std::pair<std::string, std::vector<converge::ingestion::CalendarEntry>> parsed;
    try {
      parsed = parser->parse(doc);
    } catch (...) {
      ctx.has_error = true;
      ctx.last_error_msg = "ingest: parser threw (boundary converted to error)";
      return false;
    }

    const auto& text = parsed.first;
    const auto& events = parsed.second;

    ctx.put<std::string>("document_context", text);
    ctx.put<int>("extracted_events_count", static_cast<int>(events.size()));
    ctx.put<std::string>("extracted_events_json", converge::ingestion::calendar_entries_to_json(events));

    // Consider ingestion successful if we produced any signal (text or events).
    return !text.empty() || !events.empty();
  }
};

} // namespace

std::shared_ptr<INode> make_node_ingest_doc() {
  return std::make_shared<NodeIngestDoc>();
}

} // namespace converge::graph
