#if CONVERGE_USE_MODULES
module;

#include <memory>
#include <string>
#include <utility>

module converge.graph.graph_engine;
#else
#include "converge/graph/graph_engine.hpp"
#endif

namespace converge::graph {

GraphEngine::GraphEngine(Registry node_registry, std::shared_ptr<IModel> router_model)
    : node_registry_(std::move(node_registry)), router_model_(std::move(router_model)) {}

void GraphEngine::set_max_hops(int max_hops) {
  if (max_hops > 0) {
    max_hops_ = max_hops;
  }
}

void GraphEngine::process_intent(AgentContext& ctx) {
  std::string next_node_id = kNodeEntryRouter;

  int hops_left = max_hops_;
  while (!ctx.is_complete && hops_left-- > 0) {
    ctx.hop_count++;

    // 1. Resolve Node
    auto it = node_registry_.find(next_node_id);
    if (it == node_registry_.end() || !it->second) {
      ctx.has_error = true;
      ctx.last_error_msg = "Critical: Node not found -> " + next_node_id;

      // Try to route into global error handling if available.
      next_node_id = kNodeGlobalError;
      continue;
    }

    auto current_node = it->second;

    // 2. Execute
    ctx.last_node_id = current_node->id();

    bool success = false;
    try {
      // We allow internal exceptions but do not let them cross the boundary.
      // Convert to ctx error flags.
      success = current_node->execute(ctx);
    } catch (...) {
      success = false;
      ctx.has_error = true;
      ctx.last_error_msg = "Unhandled exception in node -> " + current_node->id();
    }

    if (ctx.is_complete) {
      break;
    }

    // 3. Heuristic Routing (The "Brain")
    // The model decides the next step based on the *result* of the previous step.
    if (!router_model_) {
      ctx.has_error = true;
      ctx.last_error_msg = "Critical: Router model not configured";
      next_node_id = kNodeGlobalError;
      continue;
    }

    next_node_id = router_model_->predict_next(ctx, current_node->id(), success);
  }

  if (!ctx.is_complete && hops_left <= 0) {
    ctx.has_error = true;
    ctx.last_error_msg = "Safety break: max hops exceeded";
  }
}

} // namespace converge::graph
