#if CONVERGE_USE_MODULES
module;

#include <memory>
#include <regex>
#include <string>
#include <vector>

module converge.nodes.ingestion_nodes;

import converge.graph.context;
import converge.graph.inode;

import converge.ingestion.json;
import converge.ingestion.models;
#else
#include "converge/graph/inode.hpp"

#include "converge/nodes/ingestion_nodes.hpp"

#include "converge/ingestion/json.hpp"
#include "converge/ingestion/models.hpp"

#include <regex>
#endif

namespace converge::graph {

namespace {

class NodeAnalyzeText final : public INode {
public:
  std::string id() const override { return "NODE_ANALYZE_TEXT"; }

  bool execute(AgentContext& ctx) override {
    // Phase 4 slow-path:
    // In the real system, this node sends ctx["document_context"] to the local LLM (Phase 1)
    // to resolve ambiguous temporal expressions.

    const auto doc_text = ctx.get<std::string>("document_context");
    if (!doc_text || doc_text->empty()) {
      // Nothing to analyze; still a valid step.
      ctx.put<std::string>("llm_analysis_note", "no document_context to analyze");
      return true;
    }

    // Stub behavior: detect a few ambiguous phrases and emit a low-confidence reminder.
    // This keeps the graph flow testable without shipping an LLM.
    const std::regex ambiguous_time(R"(next\s+(monday|tuesday|wednesday|thursday|friday|saturday|sunday))",
                                    std::regex::icase);

    bool found = std::regex_search(*doc_text, ambiguous_time);
    if (!found) {
      ctx.put<std::string>("llm_analysis_note", "no ambiguous temporal phrases found (stub)");
      return true;
    }

    converge::ingestion::CalendarEntry e;
    e.title = "Ambiguous date found";
    e.description = "LLM suggested review for natural language date (stub)";
    e.type = converge::ingestion::EventType::REMINDER;
    e.source_file = ctx.get<std::string>("uploaded_filename").value_or("unknown");
    e.confidence_score = 0.35f;

    // Append as an extra JSON blob for the UI to merge/review.
    ctx.put<std::string>("llm_inferred_events_json", converge::ingestion::calendar_entries_to_json({e}));
    ctx.put<std::string>("llm_analysis_note", "added 1 low-confidence reminder (stub)");
    return true;
  }
};

} // namespace

std::shared_ptr<INode> make_node_analyze_text() {
  return std::make_shared<NodeAnalyzeText>();
}

} // namespace converge::graph
