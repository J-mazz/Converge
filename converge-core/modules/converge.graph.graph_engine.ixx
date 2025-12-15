module;

#include <memory>
#include <string>
#include <unordered_map>

export module converge.graph.graph_engine;

import converge.graph.context;
import converge.graph.imodel;
import converge.graph.inode;

export namespace converge::graph {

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
