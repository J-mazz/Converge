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

class NodeGlobalError final : public INode {
public:
  std::string id() const override { return "NODE_GLOBAL_ERROR"; }

  bool execute(AgentContext& ctx) override {
    // Global error handler: mark completion to stop the engine.
    ctx.has_error = true;
    if (ctx.last_error_msg.empty()) {
      ctx.last_error_msg = "Global error";
    }
    ctx.is_complete = true;
    return false;
  }
};

} // namespace

std::shared_ptr<INode> make_node_global_error() {
  return std::make_shared<NodeGlobalError>();
}

} // namespace converge::graph
