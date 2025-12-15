#pragma once

#if CONVERGE_USE_MODULES
import converge.graph.imodel;
#else

#include "converge/graph/context.hpp"

#include <string>

namespace converge::graph {

// Abstract model interface to allow mocking the ONNX model in tests.
class IModel {
public:
  virtual ~IModel() = default;

  // Predict the next node ID to run.
  // Router is the boss: called after *every* node execution.
  virtual std::string predict_next(const AgentContext& ctx,
                                   const std::string& last_node_id,
                                   bool last_success) = 0;
};

} // namespace converge::graph

#endif
