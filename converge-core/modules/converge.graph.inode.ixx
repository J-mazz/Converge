module;

#include <string>

export module converge.graph.inode;

import converge.graph.context;

export namespace converge::graph {

// The Interface for every capability in Converge
class INode {
public:
  virtual ~INode() = default;

  // Unique ID for the Router (e.g., "NODE_FINANCE_SYNC")
  virtual std::string id() const = 0;

  // The work function. Returns generic success/fail.
  // Side effects are written to ctx.
  // IMPORTANT: Do not throw exceptions across module boundaries.
  virtual bool execute(AgentContext& ctx) = 0;
};

} // namespace converge::graph
