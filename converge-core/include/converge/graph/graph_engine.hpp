#pragma once

#if CONVERGE_USE_MODULES
import converge.graph.graph_engine;
#else

#include "converge/graph/imodel.hpp"
#include "converge/graph/inode.hpp"

#include <memory>
#include <string>
#include <unordered_map>

namespace converge::graph {

class GraphEngine {
public:
  using NodePtr = std::shared_ptr<INode>;
  using Registry = std::unordered_map<std::string, NodePtr>;

  GraphEngine(Registry node_registry, std::shared_ptr<IModel> router_model);

  // Core Execution Loop
  void process_intent(AgentContext& ctx);

  // Configuration
  void set_max_hops(int max_hops);

  // Defaults
  static constexpr const char* kNodeEntryRouter = "NODE_ENTRY_ROUTER";
  static constexpr const char* kNodeGlobalError = "NODE_GLOBAL_ERROR";

private:
  Registry node_registry_;
  std::shared_ptr<IModel> router_model_;
  int max_hops_ = 15;
};

} // namespace converge::graph

#endif
