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

class NodeEntryRouter final : public INode {
public:
  std::string id() const override { return "NODE_ENTRY_ROUTER"; }

  bool execute(AgentContext& ctx) override {
    // This node is intentionally minimal: it normalizes initial context and returns success.
    // The Router (IModel) decides the next node based on ctx + last_node_id.
    ctx.has_error = false;
    ctx.last_error_msg.clear();
    return true;
  }
};

} // namespace

std::shared_ptr<INode> make_node_entry_router() {
  return std::make_shared<NodeEntryRouter>();
}

// Linker-visible factory via static initialization is intentionally avoided in this Phase.
// GraphEngine registry is provided via DI.

} // namespace converge::graph
