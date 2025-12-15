#if CONVERGE_USE_MODULES
module;

#include <memory>

module converge.nodes.ingestion_nodes;

import converge.graph.context;
import converge.graph.inode;
#else
#include "converge/graph/inode.hpp"

#include "converge/nodes/ingestion_nodes.hpp"
#endif

namespace converge::graph {

namespace {

class NodeReviewEvents final : public INode {
public:
  std::string id() const override { return "NODE_REVIEW_EVENTS"; }

  bool execute(AgentContext& ctx) override {
    // Phase 4 scaffold:
    // Native UI should read extracted_events_json + llm_inferred_events_json and present a
    // confirmation dialog.

    ctx.put<bool>("review_ready", true);
    ctx.is_complete = true;
    return true;
  }
};

} // namespace

std::shared_ptr<INode> make_node_review_events() {
  return std::make_shared<NodeReviewEvents>();
}

} // namespace converge::graph
