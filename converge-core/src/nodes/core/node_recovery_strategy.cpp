#if CONVERGE_USE_MODULES
module;

#include <memory>
#include <string>

module converge.nodes.core_nodes;

import converge.graph.context;
import converge.graph.inode;
#else
#include "converge/graph/inode.hpp"

#include "converge/nodes/core_nodes.hpp"

#include <memory>
#include <string>
#endif

namespace converge::graph {

namespace {

class NodeRecoveryStrategy final : public INode {
public:
  std::string id() const override { return "NODE_RECOVERY_STRATEGY"; }

  bool execute(AgentContext& ctx) override {
    // Minimal recovery: if we already have an error message, keep it and stop.
    // More advanced implementations may add retries/backoff or partial fallbacks.
    ctx.has_error = true;
    if (ctx.last_error_msg.empty()) {
      ctx.last_error_msg = "Recovery strategy invoked";
    }
    ctx.is_complete = true;
    return false;
  }
};

} // namespace

std::shared_ptr<INode> make_node_recovery_strategy() {
  return std::make_shared<NodeRecoveryStrategy>();
}

} // namespace converge::graph
